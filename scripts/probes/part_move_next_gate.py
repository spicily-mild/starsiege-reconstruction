#!/usr/bin/env python3
"""Gate of scripts/part_move.py (2026-12-06): defects 1-4 and the regression against scripts/part_move_old.py, all on scratch mirrors.
[2026-12-06, after the tools were adopted: NEW is scripts/X.py, OLD is scripts/X_old.py, which is not in the repository: `git show ddc9ffab:scripts/X.py > scripts/X_old.py` for X in part_move.]

usage (repo root):  python3 -I scripts/probes/part_move_next_gate.py [a b1 b2 b3 b4 c]        about 3 minutes; the last line is GATE PASSED / GATE FAILED (n)
  a   the old gate's four cases (probes/part_move_gate.py: orbit fly tank herc) run with part_move.py: block, draft and swaps 4 of 4 as before
  b1  --sig: recon snowfall.cpp 0x54b7c8 (no `// 0xADDR` line) into snowfall_p2a.cpp: the old tool REFUSES, the new one finds the block, writes the
      `// 0x54b7c8 Snowfall::processArguments` line itself, and prints the preflight's answer as it is (FAIL: data placement, a known problem)
  b2  --carry: the hostDelegate.cpp of recon 1aa5360 (still holds buildVehicleButtons 0x5319b0) into a NEW part: the first run (no --carry)
      fails and names the identifiers, the second (--carry NamedEntry --carry ActiveArrayAcc_hd) compiles; its _TEXT is compared byte for byte
      (fixup bytes masked) with the compile of the committed recon hostDelegate_x1f.cpp
  b3  a signature line with a trailing `//` comment (one ending in `;`, one on the `{` line, one on the `}`) on a draft: the old tool refuses
      "0 function blocks", the new one gives the same part text as without the comment (the comment lines aside)
  b4  the head's function list: `: a, b)` and ` (a, b)` forms get the moved name in address order, an unrecognised head keeps the printed line
  c   regression: five moves of the project, rebuilt from recon's git history (state before: the part of C^, the draft of C with its "moved to"
      line turned back into the part's block, the swaps list of the main commit before); old and new tool run on identical mirrors:
      PART text, DRAFT text, swaps list and the first output line must be equal
  The real recon/ and tools/swaps.txt are checked by git status at the end (d). Scratch: work/t191/part_move/gate (SS_PM_TEST = its test folder).
Result: see the docstring of scripts/part_move.py."""
import difflib, importlib.util, os, re, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); sys.path.insert(0, ROOT + '/scripts/probes')
G = ROOT + '/work/t191/part_move/gate'; TESTD = G + '/test'
OLD, NEW = 'scripts/part_move_old.py', 'scripts/part_move.py'
RC = ROOT + '/recon/program/code'
import part_move as pm
fails = []


def check(tag, ok, what):
    print('%-4s %-5s %s' % (tag, 'ok' if ok else 'FAIL', what))
    if not ok: fails.append(tag)


def show(repo, rev, path):
    p = subprocess.run(['git', '-C', repo, 'show', '%s:%s' % (rev, path)], capture_output=True)
    return p.stdout.decode('latin-1') if p.returncode == 0 else None


def wr(path, text):
    os.makedirs(os.path.dirname(path), exist_ok=True); open(path, 'w', encoding='latin-1', newline='').write(text)


def rd(path):
    return open(path, encoding='latin-1', newline='').read() if os.path.exists(path) else None


def mirror(name, draft, dtext, part, ptext, swaps_text):
    """-> (mirror dir, swaps path). The swaps list: the part's line (and a line of the draft) pointing at the mirror; headers beside the part."""
    d = '%s/%s' % (G, name)
    if os.path.exists(d): shutil.rmtree(d)
    wr(d + '/code/' + draft, dtext)
    if ptext is not None: wr(d + '/code/' + part, ptext)
    for h in os.listdir(RC):
        if h.endswith('.h'): shutil.copy2(RC + '/' + h, d + '/code/' + h)
    rel = os.path.relpath(d, ROOT); out = []
    for l in swaps_text.split('\n'):
        f = l.split('#')[0].split()
        if len(f) >= 2 and f[0] == 'recon/program/code/' + part:
            if ptext is None: continue
            l = l.replace(f[0], rel + '/code/' + part, 1)
        out.append(l)
    wr(d + '/swaps.txt', '\n'.join(out))
    return d, d + '/swaps.txt'


def run(tool, d, sl, draft, addr, part, args):
    env = dict(os.environ, SS_SWAPS=sl, SS_PM_TEST=TESTD)
    cmd = [sys.executable, '-I', tool, d + '/code/' + draft, '%#x' % addr, part] + args
    p = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, timeout=900)
    return (p.stdout + p.stderr).splitlines(), p.returncode


def norm(t, d):
    return t.replace(os.path.relpath(d, ROOT), 'MIRROR') if t else t


# ---- a: the old gate's cases with the new tool ---------------------------------------------------------------------------------
def case_a():
    import part_move_gate as g
    real = subprocess.run
    class Shim:
        def __getattr__(self, k): return getattr(subprocess, k)
        def run(self, cmd, *a, **k):
            return real([NEW if x == 'scripts/part_move.py' else x for x in cmd], *a, **k)
    g.subprocess = Shim(); g.OUT = G + '/a'
    import io, contextlib
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf): rc = g.main([])
    out = buf.getvalue().strip().splitlines()
    print('\n'.join('      ' + l[:200] for l in out if l.startswith('GATE') or ' PART_MOVE ' in l or l.split(' ')[0] in ('orbit', 'fly', 'tank', 'herc')))
    last = out[-1] if out else ''
    m = re.match(r'GATE: block (\d) of 4, draft (\d) of 4, swaps (\d) of 4 byte-identical; whole part (\d) of 4', last)
    check('a', bool(m) and m.groups() == ('4', '4', '4', '2'), 'old gate cases with the new tool: ' + (last[:110] or 'no result'))


# ---- b1: --sig -------------------------------------------------------------------------------------------------------------------
def case_b1():
    dtext = rd(RC + '/snowfall.cpp'); ptext = rd(RC + '/snowfall_p2a.cpp'); st = rd(ROOT + '/tools/swaps.txt')
    res = {}
    for tag, tool, args in (('old', OLD, ['-n']), ('new', NEW, ['-n', '--sig', 'Snowfall::processArguments'])):
        d, sl = mirror('b1' + tag, 'snowfall.cpp', dtext, 'snowfall_p2a.cpp', ptext, st)
        res[tag] = run(tool, d, sl, 'snowfall.cpp', 0x54b7c8, 'snowfall_p2a.cpp', args)[0]
        print('      %s: %s' % (tag, res[tag][0][:170]))
    tc = rd('%s/snowfall_p2a/code/snowfall_p2a.cpp' % TESTD) or ''
    check('b1', res['old'][0].startswith('PART_MOVE REFUSED: 0 function blocks') and not res['new'][0].startswith('PART_MOVE REFUSED')
          and '// 0x54b7c8 Snowfall::processArguments\nbool Snowfall::processArguments(' in tc.replace('\r', ''),
          'old refuses, new finds the block and writes the line; the preflight answer: ' + res['new'][0].split('  ')[0][:12] + ' ' +
          next((l.strip()[:90] for l in res['new'] if l.strip().startswith('reason')), 'PASS'))
    one = tc.count('processArguments(')
    check('b1', one == 1, 'the moved function is in the test copy once (%d)' % one)


# ---- b2: --carry -----------------------------------------------------------------------------------------------------------------
def text_bytes(src):
    import calibrate as c
    out = G + '/b2cmp/' + os.path.basename(src).rsplit('.', 1)[0]
    obj = c.compile_at(src, out, c.BASE)
    if not obj: return None
    pubs, segs, fix, names = c.parse_omf(obj)
    i = next(k for k, v in names.items() if v == '_TEXT')
    b = bytearray(segs[i])
    for o in fix.get(i, ()): b[o] = 0
    return bytes(b)


def case_b2():
    dtext = show(ROOT + '/recon', '1aa5360', 'program/code/hostDelegate.cpp'); st = rd(ROOT + '/tools/swaps.txt')
    d, sl = mirror('b2', 'hostDelegate.cpp', dtext, 'hostDelegate_x1f.cpp', None, st)
    base = ['--note', 'gate', '--date', '2026-12-06', '--include', '#include "guiActiveList.h"', '--include', 'int __cdecl compareNames(const void *pa, const void *pb);',
            '--data', '6e29d1']
    out1, rc1 = run(NEW, d, sl, 'hostDelegate.cpp', 0x5319b0, 'hostDelegate_x1f.cpp', base + ['-n'])
    miss = next((l for l in out1 if 'missing identifiers' in l), '')
    print('      first run: %s | %s' % (out1[0][:60], miss.strip()[:150]))
    check('b2', 'NamedEntry' in miss, 'without --carry the compile fails and the tool names the identifiers: ' + miss.strip()[40:140])
    out2, rc2 = run(NEW, d, sl, 'hostDelegate.cpp', 0x5319b0, 'hostDelegate_x1f.cpp', base + ['-n', '--carry', 'NamedEntry', '--carry', 'ActiveArrayAcc_hd'])
    print('      second run: ' + ' / '.join(l.strip()[:110] for l in out2[:3]))
    mine = TESTD + '/hostDelegate_x1f/code/hostDelegate_x1f.cpp'
    a = text_bytes(mine); b = text_bytes(RC + '/hostDelegate_x1f.cpp')
    check('b2', a is not None and a == b, 'the carried result compiles; _TEXT %s B vs the committed hand move %s B, fixup bytes masked: %s' % (
        len(a) if a else None, len(b) if b else None, 'IDENTICAL' if a is not None and a == b else 'DIFFERS'))
    ans = next((l.strip()[:120] for l in out2 if l.strip().startswith('reason')), out2[0][:60])
    check('b2', not any('compile failed' in l for l in out2), 'the second run compiles; the preflight answer as it is (the draft body still calls the stand-in setMode, the hand move changed that body): ' + ans)


# ---- history cases (c, and the seeds of b3, b4) ----------------------------------------------------------------------------------
def hist(C, M, addr, part):
    """Rebuild the state before one move of the project -> dict(draft, dtext, part, ptext, swaps, args, block) or None."""
    names = subprocess.run(['git', '-C', ROOT + '/recon', 'diff-tree', '--no-commit-id', '-r', '--name-only', C], capture_output=True, text=True).stdout.split()
    pt = show(ROOT + '/recon', C, 'program/code/' + part); pre = show(ROOT + '/recon', C + '^', 'program/code/' + part)
    if pt is None: return None
    pl = pt.replace('\r\n', '\n').split('\n'); b = [x for x in pm.blocks(pl) if x[0] == addr]
    if len(b) != 1: return None
    blk = pl[b[0][1]:b[0][2] + 1]
    for n in names:
        if not n.startswith('program/code/') or n.endswith('/' + part): continue
        t = show(ROOT + '/recon', C, n)
        if t is None: continue
        crlf = '\r\n' in t; dl = t.replace('\r\n', '\n').split('\n')
        mv = [i for i, l in enumerate(dl) if l.startswith('// %#x ' % addr) and ' moved to ' in l and part in l]
        if len(mv) != 1: continue
        m = re.search(r'exact since (\S+?)(?: \((.*)\))?, moved to', dl[mv[0]])
        date, note = (m.group(1), m.group(2) or '') if m else ('2026-12-06', '')
        bd = dl[:mv[0]] + blk + dl[mv[0] + 1:]
        args = ['--date', date] + (['--note', note] if note else [])
        if pre is not None:
            have = set(x.strip() for x in pre.split('\n'))
            for x in pl:
                if x.strip() and x.strip() not in have and (pm.INC_RE.match(x) or x.startswith('extern ')) and x not in blk: args += ['--include', x]
        s0 = show(ROOT, M + '^', 'tools/swaps.txt'); s1 = show(ROOT, M, 'tools/swaps.txt')
        f = lambda s: next((l.split('#')[0].split() for l in s.split('\n') if l.split('#')[0].split()[:1] == ['recon/program/code/' + part]), None) if s else None
        a0, a1 = f(s0), f(s1)
        if a1 and len(a1) > 2 and (not a0 or a1[2:3] != a0[2:3]) and re.fullmatch(r'[0-9a-f]{6,8}', a1[2]): args += ['--data', a1[2]]
        return dict(draft=os.path.basename(n), dtext=('\r\n'.join(bd) if crlf else '\n'.join(bd)), part=part, ptext=pre, swaps=s0, args=args, block=blk, name=part + '@' + C)
    return None


CASES = [('9398948', '8e92c426', 0x46eed0, 'vehicle_m3a.cpp'), ('500d40a', '3990e94b', 0x5000e4, 'fearGuiTextFormat_p2.cpp'),
         ('029df80', 'c4adc193', 0x49c2e0, 'herc_p1e.cpp'), ('0ef0044', 'b1a86e1a', 0x43080c, 'tank_p1e.cpp'), ('46eab7e', 'a52ec5a6', 0x49f33c, 'hercf_w10_p4.cpp')]


def case_c():
    same = 0; n = 0
    for C, M, addr, part in CASES:
        h = hist(C, M, addr, part); n += 1
        if not h or not h['swaps']: print('c     ?     %s %#x: state not rebuilt from history' % (part, addr)); continue
        r = {}
        for tag, tool in (('old', OLD), ('new', NEW)):
            d, sl = mirror('c_%s_%s' % (part[:-4], tag), h['draft'], h['dtext'], part, h['ptext'], h['swaps'])
            out, rc = run(tool, d, sl, h['draft'], addr, part, h['args'])
            r[tag] = (norm(out[0] if out else '', d), norm(rd(d + '/code/' + part), d), norm(rd(d + '/code/' + h['draft']), d), norm(rd(sl), d), rc)
        ok = r['old'] == r['new']
        verdict = r['new'][0][:34]
        same += ok
        check('c', ok and verdict.startswith('PART_MOVE PASS'), '%s %#x -> %s: old and new identical (first line, part, draft, swaps, status): %s; new says: %s' % (
            h['draft'], addr, part, ok, verdict))
        if not ok:
            for i, w in enumerate(('line', 'part', 'draft', 'swaps', 'rc')):
                if r['old'][i] != r['new'][i]:
                    print('      differs: ' + w)
                    if i in (1, 2, 3) and r['old'][i] and r['new'][i]:
                        for l in list(difflib.unified_diff(r['old'][i].split('\n'), r['new'][i].split('\n'), 'old', 'new', n=0, lineterm=''))[2:8]: print('        ' + l[:180])
    print('      regression: %d of %d identical' % (same, n))


# ---- b3: trailing comments --------------------------------------------------------------------------------------------------------
def case_b3():
    C, M, addr, part = CASES[0]
    h = hist(C, M, addr, part)
    dl = h['dtext'].split('\n'); i = next(k for k, l in enumerate(dl) if l.startswith('// %#x ' % addr)); j = i + 1
    while dl[j].startswith('//'): j += 1
    k = j
    while dl[k].rstrip() != '{': k += 1
    e = k
    while dl[e].rstrip() != '}': e += 1
    variants = {'signature ending in `;`': (j, ' // moved up by hand; see note;'), 'signature': (j, '   // comment'), '`{` line': (k, '   // open'), '`}` line': (e, ' // end')}
    ref = None; refused = 0
    for tag, (idx, cm) in [('plain', (None, ''))] + list(variants.items()):
        t = list(dl)
        if idx is not None: t[idx] = t[idx].rstrip() + cm
        res = {}
        for who, tool in (('old', OLD), ('new', NEW)):
            d, sl = mirror('b3_%s' % who, h['draft'], '\n'.join(t), part, h['ptext'], h['swaps'])
            out, rc = run(tool, d, sl, h['draft'], addr, part, h['args'] + ['-n'])
            res[who] = out[0][:90]
            if who == 'new': res['ptext'] = rd(TESTD + '/' + part[:-4] + '/code/' + part)
        if tag == 'plain': ref = res['ptext']; print('      plain: ' + res['new']); continue
        a = [x.replace(cm, "") for x in (res["ptext"] or "").split("\n")] if res["ptext"] else None
        same = a == [x for x in (ref or '').split('\n')]
        refused += res['old'].startswith('PART_MOVE REFUSED: 0 function blocks')
        check('b3', res['new'].startswith('PART_MOVE PASS') and same,
              '%s: old "%s", new "%s", part text equal to the plain one (comment aside): %s' % (tag, res['old'][:44], res['new'][:20], same))
    check('b3', refused >= 1, 'the old tool refused %d of 4 of the seeded drafts with "0 function blocks"' % refused)


# ---- b4: the head's function list ---------------------------------------------------------------------------------------------------
def case_b4():
    C, M, addr, part = CASES[3]          # tank_p1e 0x43080c, appended
    h = hist(C, M, addr, part)
    pl = h['ptext'].split('\n'); bl = pm.blocks(pl); nm = [(pm.func_name(pl[b[1]:b[2] + 1]), b[0]) for b in bl]
    print('      part holds: ' + ', '.join('%s %#x' % x for x in nm[:6]))
    hi = next(k for k, l in enumerate(pl) if pm.RANGE_RE.search(l))
    r = pm.RANGE_RE.search(pl[hi]); rng = r.group(0).split(' 0x')[0]
    lo = [x for x in nm if x[1] < addr]; hi_ = [x for x in nm if x[1] > addr]
    for tag, names, form in (('colon form, new function last', [x[0] for x in lo], ': %s)'), ('paren form, new function last', [x[0] for x in lo], ' (%s)')):
        t = list(pl); t[hi] = pl[hi][:r.end()] + form % ', '.join(names) + '. head list seeded by the gate'
        d, sl = mirror('b4', h['draft'], h['dtext'], part, '\n'.join(t), h['swaps'])
        out, rc = run(NEW, d, sl, h['draft'], addr, part, h['args'])
        line = next((l for l in (rd(d + '/code/' + part) or '').split('\n') if 'head list seeded' in l), '')
        print('      %s: %s' % (tag, line[line.index(rng):][:150] if rng in line else line[:150]))
        check('b4', ('%s since' % pm.func_name(h['block'])) in line and out[0].startswith('PART_MOVE PASS'), '%s: the moved name is in the head list (%s)' % (tag, out[0][:40]))
    # the new function comes BEFORE a listed one: processQuery (0x430674, the part's first block) is cut out of the part and moved back (the swaps start 430674 -> 430730)
    first = bl[0]; fb = pl[first[1]:first[2] + 1]; fn = nm[0][0]; second = nm[1][0]
    t = pl[:first[1]] + pl[first[2] + 1:]
    while t[first[1]] == '': del t[first[1]]
    hj = next(k for k, l in enumerate(t) if pm.RANGE_RE.search(l)); rr = pm.RANGE_RE.search(t[hj])
    t[hj] = t[hj][:rr.start()] + 'retail 1.000 %#x-0x%s' % (nm[1][1], rr.group(3)) + ': %s)' % ', '.join(x[0] for x in nm[1:]) + '. head list seeded by the gate'
    sw = h['swaps'].replace('tank_p1e.cpp %x' % nm[0][1], 'tank_p1e.cpp %x' % nm[1][1])
    assert sw != h['swaps'], 'swaps line of the part not found'
    dt = h['dtext'] if any(b[0] == nm[0][1] for b in pm.blocks(h['dtext'].split('\n'))) else h['dtext'].rstrip('\n') + '\n\n' + '\n'.join(fb) + '\n'
    d, sl = mirror('b4', h['draft'], dt, part, '\n'.join(t), sw)
    out, rc = run(NEW, d, sl, h['draft'], nm[0][1], part, [x for x in h['args'] if not x.startswith('#')][:0] + ['--date', '2026-12-06'])
    line = next((l for l in (rd(d + '/code/' + part) or '').split('\n') if 'head list seeded' in l), '')
    print('      new function first: ' + line[line.index('retail'):][:150] + '  | ' + out[0][:60])
    check('b4', ('%s since 2026-12-06, %s' % (fn, second)) in line and out[0].startswith('PART_MOVE PASS'), 'the moved name goes in front of the listed one it precedes (address order)')
    # an unrecognised head keeps the printed reminder
    t = list(pl); t[hi] = pl[hi][:r.end()] + ': slot 1 write, slot 64 setVehicleType). seeded free text'
    d, sl = mirror('b4', h['draft'], h['dtext'], part, '\n'.join(t), h['swaps'])
    out, rc = run(NEW, d, sl, h['draft'], addr, part, h['args'])
    check('b4', any('add %s by hand' % pm.func_name(h['block']) in l for l in out), 'an unrecognised head: the printed line "add NAME by hand" stays')


def main(argv):
    which = argv or ['a', 'b1', 'b2', 'b3', 'b4', 'c']
    snap = lambda: (subprocess.run(['git', 'status', '--short', '--', 'tools/swaps.txt'], cwd=ROOT, capture_output=True, text=True).stdout.strip(),
                    '\n'.join(l for l in subprocess.run(['git', '-C', ROOT + '/recon', 'status', '--short'], capture_output=True, text=True).stdout.splitlines() if 'notes/reports/' not in l))
    before = snap()
    for w in which: print('---', w); globals()['case_' + w]()
    after = snap(); st, rs = after
    print('--- d: git status of tools/swaps.txt and of recon/ after the gate: %s / %s (before: %s / %s; other builders write their own report files into recon/notes/reports)' % (
        st or 'clean', rs or 'clean', before[0] or 'clean', before[1] or 'clean'))
    check('d', after == before, 'real recon/ and tools/swaps.txt unchanged')
    print('GATE PASSED' if not fails else 'GATE FAILED (%d)' % len(fails))
    return 1 if fails else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
