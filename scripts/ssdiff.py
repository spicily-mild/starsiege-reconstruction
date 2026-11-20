"""ssdiff: per-function byte diff of a compiled source file against retail 1.000 (plan milestone M3).

usage (use tools/ssdiff):
  ssdiff diff --src <file.cpp> [--as <path below darkstar/>] [--flags base|<set>|raw:<flags>] [-v] [--update]
              [--model NAME] [--match REGEX] [--min-conf N]
  ssdiff status [--init]          # headline progress from tables/match_status.csv (--init rebuilds the skeleton)
  ssdiff status --from-relink [LOG]   # first mark every function inside a swapped-in file of a PASSING integration relink as matching

diff: compiles the file with bcc32 (flag set from scripts/calibrate.py, default `base` = the Tribes makefile flags), parses the
OMF object, and compares every function that the tables pair with a retail address against its retail bytes. Relocation
holes (OMF FIXUPP) are masked. Per function:
  EXACT        same length, all unmasked bytes equal
  EXACT+calls  equal except the rel32 targets of intra-file calls/jumps (layout, not codegen; shows when linked in order)
  DIFF n%      with the first differing instruction on both sides
  NOSYM        no compiled function matches the name   |   COMPILE-FAIL (reason class)
`--as` says which Tribes path the file stands for (default: its path below tribes/darkstar/); the functions to check are the
verified_matches.csv rows of that file, translated to retail addresses (calibrate.load_targets). A reconstruction in recon/
passes `--as darkstar/Core/code/stringTable.cpp` (or the matching program/... path).
--update writes the result into tables/match_status.csv (status matching only for EXACT; a call-target-only match stays `wip`
with calls_only=1, because a match counts only after integration, plan 4.3).  Only a 100% match counts; "almost right counts as zero"."""
import sys, os, re, csv, subprocess, argparse, collections, tempfile, bisect
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import calibrate as c

ROOT = c.ROOT
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
STATUS = ROOT + '/tables/match_status.csv'
FIELDS = ['addr', 'name', 'tu', 'size', 'status', 'byte_match', 'calls_only', 'last_fail_class', 'model', 'attempts']
OUT = ROOT + '/work/ssdiff'

# ------------------------------------------------------------------ compile
def compile_source(src, flags, tag):
    out = '%s/%s' % (OUT, tag); os.makedirs(out, exist_ok=True)
    base = os.path.splitext(os.path.basename(src))[0]
    obj = '%s/%s.obj' % (out, base)
    if os.path.exists(obj): os.remove(obj)
    incs = ([ROOT + '/recon/include'] if os.path.isdir(ROOT + '/recon/include') else []) + sorted(c.glob_inc())
    cmd = [c.BCC] + flags.split() + ['-I' + ';'.join(os.path.relpath(p, out) for p in incs), '-c', '-n.', os.path.relpath(src, out)]
    p = subprocess.run(cmd, cwd=out, capture_output=True, text=True, timeout=300)
    log = (p.stdout + p.stderr).replace('\r', '')
    open(obj[:-4] + '.log', 'w').write(log)
    return (obj if os.path.exists(obj) else None), log

def classify_failure(log):
    """Rough class of a compile failure (plan 4.4): include = header missing, blueprint-gap = a header lacks a member/type,
    syntax = something else.  Heuristic; the real auto-fixer is a later step."""
    if 'Unable to open include file' in log: return 'include'
    if re.search(r'is not a member|Undefined symbol|Type name expected|Call to undefined function|Cannot find default', log): return 'blueprint-gap'
    return 'syntax'

# ------------------------------------------------------------------ diff one function
def disasm(b):
    with tempfile.NamedTemporaryFile(suffix='.bin') as f:
        f.write(b); f.flush()
        o = subprocess.run(['objdump', '-D', '-b', 'binary', '-mi386', '-M', 'intel', f.name], capture_output=True, text=True).stdout
    ins = []
    for ln in o.splitlines():
        m = re.match(r'^\s*([0-9a-f]+):\t([0-9a-f ]+?)\s*\t(.*)$', ln)
        if m: ins.append((int(m.group(1), 16), m.group(3).strip()))
    return ins

def insn_at(ins, off):
    k = bisect.bisect_right([o for o, _ in ins], off) - 1
    return ins[k] if k >= 0 else (off, '?')

def first_diff(cb, mask, ret):
    m = min(len(cb), len(ret))
    cov = set()                                   # rel32 targets of E8/E9 present on both sides: layout, not codegen
    for i in range(m - 4):
        if cb[i] in (0xE8, 0xE9) and cb[i] == ret[i]: cov.update(range(i + 1, i + 5))
    d = next((i for i in range(m) if i not in mask and i not in cov and cb[i] != ret[i]), None)
    if d is None: return 'length: candidate %d B, retail %d B' % (len(cb), len(ret)) if len(cb) != len(ret) else ''
    z = lambda b: bytes(0 if i in mask else x for i, x in enumerate(b))
    a, r = insn_at(disasm(z(cb)), d), insn_at(disasm(z(ret)), d)
    return '+%#x  candidate: %s   |   retail: %s' % (d, a[1], r[1])

def diff_function(t, parsed, exe):
    pubs, segs, fix, names = parsed
    text = [i for i, n in names.items() if n == '_TEXT']
    ret = c.retail_bytes(exe, t['addr'], t['size'])
    best = None
    for si in text:
        lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
        for off, nm in lst:
            if not nm.startswith(t['pre']): continue
            end = next((o for o, _ in lst if o > off), len(segs[si]))
            cb = bytearray(segs[si][off:end]); mask = {x - off for x in fix[si] if off <= x < end}
            while cb and cb[-1] in (0xCC, 0x90, 0) and len(cb) - 1 not in mask: cb.pop()
            pct, ex, exc = c.compare(cb, mask, ret)
            if best is None or (ex, exc, pct) > (best['exact'], best['exact_calls'], best['pct']):
                best = dict(sym=nm, pct=pct, exact=ex, exact_calls=exc, cb=bytes(cb), mask=mask)
    if best is None: return dict(sym='', pct=0.0, exact=False, exact_calls=False, diff='', size=len(c.strip_pad(ret)))
    best['diff'] = '' if best['exact'] else first_diff(best['cb'], best['mask'], c.strip_pad(ret))
    best['size'] = len(c.strip_pad(ret))
    return best

# ------------------------------------------------------------------ status table
def load_status():
    if not os.path.exists(STATUS): return None
    return {r['addr']: r for r in csv.DictReader(open(STATUS))}

def init_status():
    """Skeleton: one row per retail function (13,376). Lib functions (split_map kind lib) get status `lib`."""
    sm = sorted((int(r['start'], 16), int(r['end'], 16), r['tu'], r['kind']) for r in csv.DictReader(open(ROOT + '/tables/split_map.csv')))
    starts = [s[0] for s in sm]
    old = load_status() or {}
    rows = []
    for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')):
        a = int(r['addr'], 16); k = bisect.bisect_right(starts, a) - 1
        tu, kind = (sm[k][2], sm[k][3]) if k >= 0 and a < sm[k][1] else ('', '')
        prev = old.get(r['addr'])
        row = dict(addr=r['addr'], name=r['best_name'], tu=tu, size=r['size'], status='lib' if kind == 'lib' else 'unstarted',
                   byte_match='', calls_only=0, last_fail_class='', model='', attempts=0)
        if prev and prev['status'] not in ('unstarted', 'lib'):    # keep recorded progress
            row.update({f: prev[f] for f in ('status', 'byte_match', 'calls_only', 'last_fail_class', 'model', 'attempts')})
        rows.append(row)
    write_status(rows)
    return {r['addr']: r for r in rows}

def write_status(rows):
    with open(STATUS, 'w', newline='') as fh:
        w = csv.DictWriter(fh, fieldnames=FIELDS, lineterminator='\n'); w.writeheader(); w.writerows(rows)

def headline(st):
    by = collections.Counter(); nb = collections.Counter()
    for r in st.values(): by[r['status']] += 1; nb[r['status']] += int(r['size'])
    work = sum(v for k, v in nb.items() if k != 'lib')
    co = sum(int(r['size']) for r in st.values() if r['status'] != 'matching' and str(r['calls_only']) == '1')
    print('functions: ' + ', '.join('%s %d' % (k, v) for k, v in sorted(by.items())))
    print('BYTES matching: %d of %d reconstructable (%.3f%%); libraries (linked from the original .lib) %d B excluded'
          % (nb['matching'], work, 100 * nb['matching'] / work, nb['lib']))
    print('  call-target-only matches not counted (status wip, calls_only=1): %d B (%.3f%%)' % (co, 100 * co / work))
    print('  function count matching: %d of %d' % (by['matching'], sum(v for k, v in by.items() if k != 'lib')))
    if by['functional']: print('  functional (behaviour-equal, not byte-matching, never counted above): %d functions, %d B' % (by['functional'], nb['functional']))
    sm = ROOT + '/tables/split_map.csv'
    if os.path.exists(sm):   # byte-identical modules (assembly sources assembled with TASM32): exact file ranges, not function-based
        ex = sum(int(r['end'], 16) - int(r['start'], 16) for r in csv.DictReader(open(sm)) if r['confidence'] == 'exact')
        print('  byte-identical whole modules (split map confidence=exact; the function-level count above misses functions that straddle them): %d B (%.3f%% of reconstructable)' % (ex, 100 * ex / work))

# ------------------------------------------------------------------ commands
def cmd_diff(a):
    src = os.path.abspath(a.src)
    tu = a.as_
    if not tu:
        rel = os.path.relpath(src, ROOT + '/tribes/darkstar')
        if rel.startswith('..'): sys.exit('%s is outside tribes/darkstar; pass --as <path below darkstar/>' % a.src)
        tu = rel
    tu = re.sub(r'^darkstar/', '', tu)
    flags = c.SETS.get(a.flags) or (a.flags[4:] if a.flags.startswith('raw:') else sys.exit('unknown flag set %s' % a.flags))
    targets = c.load_targets([tu], a.min_conf, 10 ** 9)
    if a.match: targets = [t for t in targets if re.search(a.match, t['name'])]
    if not targets: sys.exit('no verified functions pair with %s (check --as)' % tu)
    obj, log = compile_source(src, flags, a.flags.replace('+', 'p').replace(':', '_')[:40])
    exe = c.load_exe(); rows = []
    if obj is None:
        cls = classify_failure(log)
        print('COMPILE-FAIL (%s): %s' % (cls, next((l for l in log.splitlines() if 'Error' in l), log[:200].strip())))
        for t in targets: rows.append((t, dict(sym='', pct=0.0, exact=False, exact_calls=False, diff='', size=t['size']), 'compile-error:' + cls))
    else:
        parsed = c.parse_omf(obj)
        for t in targets: rows.append((t, diff_function(t, parsed, exe), ''))
        if a.v: print('compiler log:\n  ' + '\n  '.join(l for l in log.splitlines() if l.strip())[:600])
    nE = nC = nD = nN = bE = bT = 0
    for t, r, fail in rows:
        v = 'COMPILE-FAIL' if fail else 'NOSYM' if not r['sym'] else 'EXACT' if r['exact'] else 'EXACT+calls' if r['exact_calls'] else 'DIFF %.1f%%' % r['pct']
        nE += r['exact']; nC += (not r['exact']) and r['exact_calls']; nN += (not r['sym'] and not fail); nD += bool(r['sym']) and not (r['exact'] or r['exact_calls'])
        bE += t['size'] if r['exact'] else 0; bT += t['size']
        if a.v or not r['exact']:
            print('%#x  %-44s %5d B  %s' % (t['addr'], t['name'][:44], t['size'], v))
            if r['diff'] and not r['exact_calls']: print('          first difference: ' + r['diff'])
    print('%s: %d functions | EXACT %d | EXACT+calls %d | DIFF %d | NOSYM %d | bytes exact %d/%d (%.1f%%)'
          % (os.path.basename(src), len(rows), nE, nC, nD, nN, bE, bT, 100 * bE / max(bT, 1)))
    if a.update:
        st = load_status() or init_status()
        for t, r, fail in rows:
            row = st.get(hex(t['addr']))
            if not row: continue
            row['attempts'] = int(row['attempts'] or 0) + 1; row['model'] = a.model or row['model']
            if fail: row.update(status='wip', byte_match='0.0', calls_only=0, last_fail_class=fail)
            elif r['exact']: row.update(status='matching', byte_match='100.0', calls_only=0, last_fail_class='')
            else:
                fc = 'no-symbol' if not r['sym'] else ('length' if r['diff'].startswith('length') else 'codegen')
                row.update(status='wip', byte_match='%.1f' % r['pct'], calls_only=int(bool(r['exact_calls'])), last_fail_class='calls-only' if r['exact_calls'] else fc)
        write_status(list(st.values()))
        print('updated %s' % os.path.relpath(STATUS, ROOT))

def sync_relink(st, log):
    """Set status from the integration relink (tools/check_state): every retail function that lies whole inside the text range of a
    swapped-in file is `matching` (model `integration-relink`), but only when the relink was identical outside .reloc. Rows that an
    earlier sync marked and that are no longer inside a swapped file go back to `unstarted`. This is the plan's rule that a match
    counts only after integration; the per-function `diff --update` results are kept as they are."""
    txt = open(log, errors='replace').read()
    if ', 0 of them outside .reloc' not in txt:
        print('status not synced: %s has no passing VERDICT (", 0 of them outside .reloc")' % os.path.relpath(log, ROOT)); return False
    rng = sorted((int(m.group(2), 16), (int(m.group(3), 16) + 3) & ~3, m.group(1))   # end rounded up to the dword the linker pads to (a partial file, F1, can end 1-3 B short of it)
           for m in re.finditer(r'SWAP (\S+): text \[0x([0-9a-f]+), 0x([0-9a-f]+)\)', txt))
    # merge touching ranges: a row that straddles two adjacent swapped files is covered whole (thirteenth session: 44 rows, about
    # 28.9 KB, overlapped swapped code without lying inside one file; the merged test credits those covered whole)
    nfiles = len(rng); merged = []
    for lo, hi, nm in rng:
        if merged and lo <= merged[-1][1]: merged[-1] = (merged[-1][0], max(merged[-1][1], hi), merged[-1][2] + '+' + nm)
        else: merged.append((lo, hi, nm))
    rng = merged
    # T1 (fifteenth session): a row that crosses the start or end of a swapped range cannot be one function (no function spans two
    # modules); split it at that boundary so the part inside is credited and the rest stays as it was (rn_persp: 0x63d90e, 13,993 B,
    # ran on into p_rastdc). The pieces keep the row's tu; their names are empty.
    bounds = sorted({x for lo, hi, _ in rng for x in (lo, hi)}); nsplit = 0
    # Missing function starts (tables/function_starts_extra.csv, scripts/function_starts.py): split rows that hold more than one function.
    xp = ROOT + '/tables/function_starts_extra.csv'
    extra = sorted(int(x['addr'], 16) for x in csv.DictReader(open(xp))) if os.path.exists(xp) else []
    bounds = sorted(set(bounds) | set(extra))
    for key in list(st):
        r = st[key]
        if r['status'] == 'lib': continue
        a0 = int(r['addr'], 16); e0 = a0 + int(r['size'])
        cuts = [x for x in bounds[bisect.bisect_right(bounds, a0):bisect.bisect_left(bounds, e0)]]
        if not cuts: continue
        pts = [a0] + cuts + [e0]; r['size'] = str(pts[1] - pts[0]); nsplit += 1
        for lo, hi in zip(pts[1:], pts[2:]):
            k = '%#x' % lo
            if k in st: continue
            st[k] = {f: '' for f in r}; st[k].update(addr=k, tu=r['tu'], size=str(hi - lo), status='unstarted', calls_only=0, attempts=0)
    if nsplit: print('split %d rows at the edges of swapped ranges and at %d extra function starts' % (nsplit, len(extra)))
    starts = [r[0] for r in rng]; n = b = back = 0
    for r in st.values():
        if r['status'] == 'lib': continue
        a = int(r['addr'], 16); k = bisect.bisect_right(starts, a) - 1
        inside = k >= 0 and a + int(r['size']) <= rng[k][1]
        if inside:
            r.update(status='matching', byte_match='100.0', calls_only=0, last_fail_class='', model='integration-relink'); n += 1; b += int(r['size'])
        elif r['model'] == 'integration-relink':
            r.update(status='unstarted', byte_match='', model=''); back += 1
    # `functional` (WORK_PACKAGES G1): rows listed in tables/functional.csv that are not matching; never counted as matching.
    fpath = ROOT + '/tables/functional.csv'
    fun = {int(x['addr'], 16) for x in csv.DictReader(open(fpath))} if os.path.exists(fpath) else set()
    nf = 0
    for r in st.values():
        a = int(r['addr'], 16)
        if r['status'] == 'matching' or r['status'] == 'lib': continue
        if a in fun: r.update(status='functional', model='functional.csv'); nf += 1
        elif r['status'] == 'functional': r.update(status='unstarted', model='')
    write_status(sorted(st.values(), key=lambda r: int(r['addr'], 16)))
    tb = sum(r[1] - r[0] for r in rng)
    print('synced from %s: %d swapped files (%d contiguous ranges), %d functions (%d B) inside them; file ranges total %d B (padding, communals and merged short functions included)%s'
          % (os.path.relpath(log, ROOT), nfiles, len(rng), n, b, tb, '; %d rows reset' % back if back else '') + ('; %d functional' % nf if nf else ''))
    return True

def cmd_status(a):
    st = init_status() if (a.init or not os.path.exists(STATUS)) else load_status()
    if a.from_relink: sync_relink(st, os.path.abspath(a.from_relink))
    if a.init: print('initialised %s (%d functions)' % (os.path.relpath(STATUS, ROOT), len(st)))
    headline(st)

def main():
    ap = argparse.ArgumentParser(prog='ssdiff'); sp = ap.add_subparsers(dest='cmd', required=True)
    d = sp.add_parser('diff'); d.add_argument('--src', required=True); d.add_argument('--as', dest='as_', default='')
    d.add_argument('--flags', default='base'); d.add_argument('-v', action='store_true'); d.add_argument('--update', action='store_true')
    d.add_argument('--model', default=''); d.add_argument('--match', default=''); d.add_argument('--min-conf', type=int, default=50)
    s = sp.add_parser('status'); s.add_argument('--init', action='store_true')
    s.add_argument('--from-relink', nargs='?', const=M4 + '/all.log', default='', metavar='LOG')
    a = ap.parse_args()
    cmd_diff(a) if a.cmd == 'diff' else cmd_status(a)

if __name__ == '__main__':
    main()
