#!/usr/bin/env python3
"""Revert-each-hunk minimiser (2026-12-06): which text differences between two versions of one source file change NO BYTE of the object?
usage (repo root): .venv/bin/python -I scripts/hunk_minimiser.py BASE CHANGED [--func TEXT] [--out DIR]
  BASE     the older / sister text (a file before a permuter winner, or the Tribes file a back-port started from)
  CHANGED  the file whose object is the truth (must compile); it is placed as <its lib folder>/code/<its name> in a scratch folder, so
           its includes resolve (as cpp_permuter does); BASE's text is compiled under CHANGED's name
  --func TEXT  only hunks inside the definition that starts with TEXT (cpp_permuter.find_body) are tried; the rest are counted
  --out DIR    scratch folder and where the minimal file goes (default $SS_WORK, else work/hunk_min); never the source's folder
Hunks = line hunks of a difflib diff (BASE -> CHANGED, autojunk off). For each one, CHANGED with that hunk put back to BASE's text is
compiled and its object compared with CHANGED's: every record of the object except THEADR/COMENT (segment bytes, publics, fixups with
names), so "no byte changed" means the whole object is equal. Verdicts: `no byte changed`, `changed` (segment, function, bytes), `does not
compile`. Then ALL "no byte changed" hunks are reverted together and compiled once: still equal -> `minimal file` written to
DIR/<name>.min.cpp; else hunks are added one at a time and kept only while the object stays equal (a maximal set, said in the line).
Comment-only and whitespace-only hunks (comments stripped over the whole file, so block comments count) are counted apart, not compiled and
not reverted. A hunk whose CHANGED text has `// retail 1.000:` is tried like the others and marked `[recorded]`: recorded and no byte
changed is a finding. Last line: counts, hunks left out by reason, where the file went. Compile timeouts are retried once, then counted.
Leaves out: a hunk is whole lines (two edits on one line are one hunk; a moved block is a delete and an insert, two hunks that may
only hold together); a comment-only hunk is never reverted; an include or macro edit in a header is not seen (one file only).
Gate: scripts/probes/hunk_minimiser_gate.py (see its docstring for the figures and the command)."""
import os, re, sys, difflib, shutil, subprocess
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
import omf
JOBS = 3

def strip_lines(lines):
    """Each line with comments removed (string/char literals respected, block-comment state carried), whitespace kept."""
    out = []; blk = False
    for ln in lines:
        s = ''; i = 0; q = None
        while i < len(ln):
            ch = ln[i]
            if blk:
                if ln.startswith('*/', i): blk = False; i += 2; s += ' '
                else: i += 1
            elif q:
                s += ch
                if ch == '\\' and i + 1 < len(ln): s += ln[i + 1]; i += 1
                elif ch == q: q = None
                i += 1
            elif ln.startswith('//', i): break
            elif ln.startswith('/*', i): blk = True; i += 2
            else:
                if ch in '"\'': q = ch
                s += ch; i += 1
        out.append(s)
    return out

def squash(lines): return re.sub(r'\s+', '', ''.join(lines))

def signature(obj):
    d = open(obj, 'rb').read()
    return [(t, b) for t, b, _ in omf.records(d) if t not in (0x80, 0x88)]

def describe(ref, obj):
    """Where the object differs from the reference: segment bytes by function, publics, fixups, records only."""
    p0, s0, f0, n0 = c.parse_omf(ref); p1, s1, f1, n1 = c.parse_omf(obj); parts = []
    for si in sorted(set(s0) | set(s1)):
        a, b = bytes(s0.get(si, b'')), bytes(s1.get(si, b''))
        if a == b: continue
        pubs = sorted((o, n) for n, (sg, o) in p0.items() if sg == si)
        def fn(pos):
            r = [n for o, n in pubs if o <= pos]; return r[-1] if r else '?'
        diff = [k for k in range(max(len(a), len(b))) if (a[k:k + 1] != b[k:k + 1])]
        by = {}
        for k in diff: by[fn(k)] = by.get(fn(k), 0) + 1
        parts.append('%s %dB in %s%s' % (n0.get(si, si), len(diff), ', '.join('%s(%d)' % (k[:40], v) for k, v in list(by.items())[:3]),
                                         ' size %d->%d' % (len(a), len(b)) if len(a) != len(b) else ''))
    if p0 != p1: parts.append('publics differ (%d)' % len(set(p0.items()) ^ set(p1.items())))
    try:
        import obj_externs
        fa, fb = obj_externs.fixups(ref), obj_externs.fixups(obj)
        if fa != fb: parts.append('fixups differ (%d)' % len(set(fa) ^ set(fb)))
    except Exception as e: parts.append('fixups unread (%s)' % type(e).__name__)
    return '; '.join(parts) or 'records only'

class Job:
    def __init__(self, path, out):
        self.path = os.path.abspath(path); self.out = os.path.abspath(out)
        self.lib = os.path.basename(os.path.dirname(os.path.dirname(self.path))); self.name = os.path.basename(self.path)
        self.timeouts = 0
    def compile(self, text, tag):
        d = os.path.join(self.out, 's_' + tag, self.lib, 'code'); os.makedirs(d, exist_ok=True)
        vp = os.path.join(d, self.name); open(vp, 'w', encoding='latin-1', newline='').write(text)
        inc = os.path.relpath(os.path.dirname(self.path), os.path.dirname(d))
        for attempt in (0, 1):
            try: return c.compile_at(vp, os.path.join(self.out, 's_' + tag, 'out'), c.BASE + ' -I' + inc)
            except subprocess.TimeoutExpired: self.timeouts += 1
        return 'TIMEOUT'

def hunks_of(a, b):
    sm = difflib.SequenceMatcher(None, a, b, autojunk=False)
    return sm.get_opcodes()

def build(ops, a, b, reverted):
    out = []; pos = 0
    for k, (i1, i2, j1, j2) in enumerate(ops):
        out += b[pos:j1]; out += a[i1:i2] if k in reverted else b[j1:j2]; pos = j2
    return out + b[pos:]

def cut(ls): return ' '.join(x.strip() for x in ls)[:100]

def analyse(abase, achanged, outd, func=None):
    """-> dict(hunks=[{k,i1,i2,j1,j2,verdict,recorded,text}], left, counts, free, kept, note, ok, dest, timeouts) or a string (why not)."""
    atext = open(abase, encoding='latin-1', newline='').read(); btext = open(achanged, encoding='latin-1', newline='').read()
    a = atext.splitlines(True); b = btext.splitlines(True)
    job = Job(achanged, outd)
    ref = job.compile(btext, 'ref')
    if not ref or ref == 'TIMEOUT': return 'CHANGED does not compile%s: log %s/s_ref/out/' % (' (timeout)' if ref else '', outd)
    refsig = signature(ref)
    ops = [tuple(o[1:]) for o in hunks_of(a, b) if o[0] != 'equal']
    sa, sb = strip_lines(a), strip_lines(b)
    rng = None
    if func:
        b0, b1 = __import__('cpp_permuter').find_body(btext, func)
        rng = (btext.count('\n', 0, b0), btext.count('\n', 0, b1))
    left = {'comment-only': 0, 'whitespace-only': 0, 'outside --func': 0, 'compile timeout': 0}
    todo = []; H = []
    for k, (i1, i2, j1, j2) in enumerate(ops):
        h = dict(k=k, i1=i1, i2=i2, j1=j1, j2=j2, recorded='// retail 1.000:' in ''.join(b[j1:j2]),
                 text='| base: %s | changed: %s' % (cut(a[i1:i2]), cut(b[j1:j2])), verdict=None)
        H.append(h)
        if squash(a[i1:i2]) == squash(b[j1:j2]): left['whitespace-only'] += 1; h['verdict'] = 'whitespace-only (not compiled)'; continue
        if squash(sa[i1:i2]) == squash(sb[j1:j2]): left['comment-only'] += 1; h['verdict'] = 'comment-only (not compiled)'; continue
        if rng and not (j1 <= rng[1] and max(j2, j1 + 1) > rng[0]): left['outside --func'] += 1; h['verdict'] = 'outside --func (not compiled)'; continue
        todo.append(k)
    def try_one(k):
        o = job.compile(''.join(build(ops, a, b, {k})), 'h%d' % k)
        if o == 'TIMEOUT': return k, 'compile timeout'
        if not o: return k, 'does not compile'
        if signature(o) == refsig: return k, 'no byte changed'
        return k, 'changed: ' + describe(ref, o)
    with ThreadPoolExecutor(JOBS) as ex:
        for k, v in ex.map(try_one, todo): H[k]['verdict'] = v
    free = []; cnt = {'no byte changed': 0, 'changed': 0, 'does not compile': 0, 'recorded and no byte changed': 0}
    for k in todo:
        h = H[k]; v = h['verdict']
        if v == 'compile timeout': left['compile timeout'] += 1
        elif v == 'no byte changed': free.append(k); cnt['no byte changed'] += 1; cnt['recorded and no byte changed'] += h['recorded']
        else: cnt['changed' if v.startswith('changed') else 'does not compile'] += 1
    kept = list(free); note = ''
    if free:
        o = job.compile(''.join(build(ops, a, b, set(free))), 'all')
        if not o or o == 'TIMEOUT' or signature(o) != refsig:
            kept = []
            for k in free:
                o = job.compile(''.join(build(ops, a, b, set(kept + [k]))), 'g%d' % k)
                if o and o != 'TIMEOUT' and signature(o) == refsig: kept.append(k)
            note = ' (reverted together the object changed: hunks interact; a maximal set of %d of %d kept)' % (len(kept), len(free))
    final = ''.join(build(ops, a, b, set(kept)))
    chk = job.compile(final, 'final') if kept else ref
    ok = bool(chk) and chk != 'TIMEOUT' and signature(chk) == refsig
    dest = os.path.join(outd, job.name.rsplit('.', 1)[0] + '.min.cpp'); open(dest, 'w', encoding='latin-1', newline='').write(final)
    return dict(hunks=H, left=left, counts=cnt, free=free, kept=kept, note=note, ok=ok, dest=dest, timeouts=job.timeouts, n=len(ops))

def main():
    args = sys.argv[1:]
    def opt(k, d):
        if k in args: i = args.index(k); v = args[i + 1]; del args[i:i + 2]; return v
        return d
    func = opt('--func', None); outd = opt('--out', None)
    if len(args) != 2: sys.exit(__doc__)
    outd = outd or os.path.join(ROOT, os.environ['SS_WORK'].rstrip('/') if os.environ.get('SS_WORK') else 'work/hunk_min')
    outd = os.path.abspath(outd); os.makedirs(outd, exist_ok=True)
    if os.path.dirname(os.path.abspath(args[1])) == outd: sys.exit('--out must not be the source folder')
    r = analyse(args[0], args[1], outd, func)
    if isinstance(r, str): sys.exit(r)
    for h in r['hunks']:
        if h['verdict'] is None or h['verdict'].startswith('outside'): continue
        print('base %d-%d  changed %d-%d  %s%s %s' % (h['i1'] + 1, h['i2'], h['j1'] + 1, h['j2'], h['verdict'], ' [recorded]' if h['recorded'] else '', h['text']))
    print('hunks %d: %s; reverted together %d%s, object equal: %s; left out: %s; minimal file %s' % (
        r['n'], ', '.join('%s %d' % kv for kv in r['counts'].items()), len(r['kept']), r['note'], 'yes' if r['ok'] else 'NO',
        ', '.join('%s %d' % kv for kv in r['left'].items()), r['dest']))
    if r['timeouts']: print('compile timeouts retried: %d' % r['timeouts'])
    sys.exit(0 if r['ok'] else 1)

if __name__ == '__main__': main()
