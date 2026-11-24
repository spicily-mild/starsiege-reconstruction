"""Toolchain calibration (M0): compile Tribes TUs with several bcc32 flag sets and diff each function
against retail 1.000 at the paired address, with relocations masked.  Prints one table.

usage: python3 -I scripts/calibrate.py [--tus Core/code/stringTable.cpp,...] [--sets base,O1,...]
                                       [--min-conf 50] [--max-funcs 400] [-j 4] [-v]

Method
  * Function list: tables/verified_matches.csv (status name_match) -> (1.004 addr, Tribes name, TU), translated to retail addr via tables/crossbuild_1004_1000.csv
    Retail extents come from work/out1000/functions.csv (analyze_binary.py on the retail exe; see
    scripts/carry_names_retail.py); without it only same-size pairs are used with the 1.004 size.
  * Each TU is compiled with `tools/bcc32 <flags> -c`; the OMF .obj is parsed here (PUBDEF/LEDATA/FIXUPP).
    FIXUPP locations (absolute addresses, rel32 call/jump targets) are masked on both sides.
  * Function extent in retail = = its size in work/out1000/functions.csv (retail analysis; fallback: the 1.004 size),
    minus trailing padding (0xCC/0x90/0x00).  A function is EXACT when length and all unmasked bytes agree;
  EXACT+calls also forgives the rel32 targets of calls/jumps resolved inside the TU (layout, not codegen).
  * Overloads/ctor variants: every public symbol with the right mangled prefix is tried; the best one counts.
Output: work/cal/<set>/ (objs), work/cal/results.csv (per function x set), table on stdout.
Everything here is a reconstruction experiment; a flag set is only a candidate until >=10 functions match.
Retail exe and Tribes source are read as data (paths are arguments / fixed repo paths)."""
import sys, os, csv, struct, subprocess, argparse, collections
from concurrent.futures import ThreadPoolExecutor

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE = ROOT + '/data/builds/Starsiege_1000_retail.exe'
BCC = ROOT + '/tools/bcc32'
TRIBES = ROOT + '/tribes'
WORK = ROOT + '/work/cal'

# Tribes makefile (darkstar/makes/BORLAND.MAK) CPPFLAGS, minus -v/-V/-P handled separately below.
# powf is missing from BC5.02's math.h (used by m_pow2 in Ml/Inc/m_base.h). A -D function-like macro had no effect (2026-11-17: 57 of 72
# TUs failed on it); the shim is now tools/shim_inc/math.h, first on the include path (glob_inc)
SHIM = ''
BASE = '-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32 ' + SHIM
SETS = collections.OrderedDict([
    ('base',      BASE),
    ('base+v',    BASE + ' -v'),            # makefile has -v (debug info); may change codegen
    ('O1',        BASE.replace('-O2', '-O1')),
    ('Od',        BASE.replace('-O2', '-Od')),
    ('4',         BASE.replace('-5 ', '-4 ')),
    ('6',         BASE.replace('-5 ', '-6 ')),
    ('a1',        BASE.replace('-a4', '-a1')),
    ('a8',        BASE.replace('-a4', '-a8')),
    ('no-pr',     BASE.replace('-pr ', '')),
    ('k',         BASE.replace('-k- ', '-k ')),
    ('x',         BASE.replace('-x- ', '-x ')),
    ('vi',        BASE + ' -vi'),
    ('O-i',      BASE + ' -O-i'),
    ('O2-Ob',     BASE + ' -O-b'),
    ('f',         BASE.replace('-f- -ff', '-f')),
    ('no-Jg',     BASE.replace('-Jg ', '')),
])

# ---------------------------------------------------------------- retail exe
def load_exe():
    d = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3c)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]
    opt = struct.unpack_from('<H', d, pe + 20)[0]
    ib = struct.unpack_from('<I', d, pe + 52)[0]
    secs = []
    for i in range(n):
        o = pe + 24 + opt + 40 * i
        vs, va, rs, rp = struct.unpack_from('<IIII', d, o + 8)
        secs.append((ib + va, min(vs, rs), rp))
    return d, secs

def retail_bytes(exe, addr, size):
    d, secs = exe
    for b, sz, rp in secs:
        if b <= addr < b + sz:
            return d[rp + addr - b: rp + addr - b + size]
    return b''

def func_starts():
    out = []
    for ln in open(ROOT + '/data/ghidra_export/index.tsv'):
        p = ln.split('\t')
        if p[0].startswith('0x'):
            out.append(int(p[0], 16))
    return sorted(set(out))

def strip_pad(b):
    while b and b[-1] in (0xCC, 0x90, 0x00):
        b = b[:-1]
    return b

# ---------------------------------------------------------------- OMF parser
def parse_omf(path):
    """-> (publics {name: (segidx, offset)}, segs {idx: bytearray}, fix {idx: set(byte offsets masked)}, segnames)"""
    return parse_omf_bytes(open(path, 'rb').read())

def parse_omf_bytes(d):
    pos = 0
    lnames = ['']
    segnames = {}
    segs, fix = {}, collections.defaultdict(set)
    pubs = {}
    segn = 0
    last = None  # (segidx, base offset) of last LEDATA, for FIXUPP
    ext = ['']
    while pos < len(d):
        t = d[pos]
        ln = struct.unpack_from('<H', d, pos + 1)[0]
        body = d[pos + 3: pos + 3 + ln - 1]
        pos += 3 + ln
        big = t & 1  # odd record types use 32-bit offsets
        tt = t & 0xFE
        if tt == 0x96:  # LNAMES
            i = 0
            while i < len(body):
                l = body[i]; lnames.append(body[i + 1:i + 1 + l].decode('latin1')); i += 1 + l
        elif tt == 0x98:  # SEGDEF
            attr = body[0]; i = 1
            if (attr >> 5) == 0: i += 3
            ln_ = struct.unpack_from('<I', body, i)[0] if big else struct.unpack_from('<H', body, i)[0]
            i += 4 if big else 2
            nm = lnames[body[i]]
            segn += 1; segnames[segn] = nm; segs[segn] = bytearray()
        elif tt == 0x8C:  # EXTDEF
            i = 0
            while i < len(body):
                l = body[i]; ext.append(body[i + 1:i + 1 + l].decode('latin1')); i += 1 + l + 1
        elif tt == 0x90:  # PUBDEF
            i = 0
            bg = body[i]; i += 1
            si = body[i]; i += 1
            if si == 0: i += 2
            while i < len(body):
                l = body[i]; nm = body[i + 1:i + 1 + l].decode('latin1'); i += 1 + l
                off = struct.unpack_from('<I' if big else '<H', body, i)[0]; i += 4 if big else 2
                i += 1  # type index
                pubs[nm] = (si, off)
        elif tt == 0xA0:  # LEDATA
            si = body[0]; i = 1
            off = struct.unpack_from('<I' if big else '<H', body, i)[0]; i += 4 if big else 2
            data = body[i:]
            s = segs.setdefault(si, bytearray())
            if len(s) < off + len(data): s.extend(b'\0' * (off + len(data) - len(s)))
            s[off:off + len(data)] = data
            last = (si, off)
        elif tt == 0x9C and last:  # FIXUPP
            i = 0
            while i < len(body):
                b0 = body[i]
                if not (b0 & 0x80):  # THREAD subrecord
                    i += 1
                    frame = (b0 >> 6) & 1; meth = (b0 >> 2) & 7
                    if (not frame) or meth < 3:  # target threads always carry an index; frame only methods 0-2
                        i += 2 if body[i] & 0x80 else 1
                    continue
                loc = (b0 << 8) | body[i + 1]; i += 2
                dofs = loc & 0x3ff; ltype = (loc >> 10) & 0xf
                fd = body[i]; i += 1
                if not (fd & 0x80) and ((fd >> 4) & 7) < 3:  # explicit frame datum
                    i += 2 if body[i] & 0x80 else 1
                if not (fd & 0x08):  # explicit target datum
                    i += 2 if body[i] & 0x80 else 1
                if not (fd & 0x04):  # displacement
                    i += 4 if big else 2
                w = {0: 1, 1: 2, 2: 2, 3: 4, 4: 2, 5: 2, 9: 4, 11: 6, 13: 4}.get(ltype, 4)
                for k in range(w): fix[last[0]].add(last[1] + dofs + k)
    return pubs, segs, fix, segnames

# ---------------------------------------------------------------- selection
def mangle_prefix(name):
    parts = name.split('::')
    if any(not p or '<' in p or p.startswith('operator') for p in parts): return None
    last = parts[-1]
    if last.startswith('~'): last = '$bdtr'
    elif len(parts) > 1 and last == parts[-2]: last = '$bctr'
    return '@' + '@'.join(parts[:-1] + [last]) + '$' if len(parts) > 1 else '@' + last + '$'

def load_pairs():
    """1.004 addr -> (retail addr, size_known).  size_known: pair method says the sizes are equal."""
    import re
    m = {}
    for r in csv.DictReader(open(ROOT + '/tables/crossbuild_1004_1000.csv')):
        meth = r['method']
        sz = re.search(r'size (\d+)/(\d+)', meth)
        same = 'same-size' in meth or bool(sz and sz.group(1) == sz.group(2))
        m[int(r['addr_A'], 16)] = (int(r['addr_B'], 16), same)
    return m

_RSZ = []
def retail_sizes():
    """retail addr -> size. Since 2026-11-22: the status table tables/match_status.csv (split by check_state from every known function
    start) wins; the early analyze_binary.py extents (work/out1000/functions.csv) fill the rest, each clipped at the next known start.
    Before, only the early extents were used, and they did not know later starts: funcdiff compared Tank::aimStep 0x42f278 (664 B)
    against 1,545 B of retail running into processEvent, and the permuter scored that exact function 57.8 (gate 2026-11-22)."""
    if _RSZ: return _RSZ[0]
    import bisect
    out = {}
    fn = ROOT + '/work/out1000/functions.csv'
    if os.path.exists(fn): out = {int(r['start'], 16): int(r['size']) for r in csv.DictReader(open(fn))}
    st = ROOT + '/tables/match_status.csv'
    if os.path.exists(st):
        for r in csv.DictReader(open(st)):
            if r['addr'].startswith('0x') and (r['size'] or '0') != '0': out[int(r['addr'], 16)] = int(r['size'])
    if not out: return None
    ks = sorted(out)
    for i, a in enumerate(ks[:-1]):
        if a + out[a] > ks[i + 1]: out[a] = ks[i + 1] - a
    _RSZ.append(out); return out

def load_targets(tus, min_conf, max_funcs, same_size_only=False):
    starts = func_starts()      # 1.004 function starts (Ghidra export); verified_matches.csv is in 1.004 addresses
    pairs = load_pairs()
    rsz = retail_sizes()        # retail extents; if missing, fall back to the 1.004 size (same-size pairs only)
    if rsz is None: same_size_only = True
    rows = []
    for r in csv.DictReader(open(ROOT + '/tables/verified_matches.csv')):
        if r['status'] != 'name_match' or not r['source_loc']: continue
        if int(r['confidence'] or 0) < min_conf: continue
        f = r['source_loc'].rsplit(':', 1)[0]
        if tus and not any(f.endswith(t) for t in tus): continue
        pre = mangle_prefix(r['source_name'])
        if not pre: continue
        a = int(r['addr'], 16)
        if a not in pairs or (same_size_only and not pairs[a][1]): continue
        nxt = next((s for s in starts if s > a), a + 0x400)
        size = rsz[pairs[a][0]] if rsz and pairs[a][0] in rsz else nxt - a
        rows.append(dict(addr=pairs[a][0], addr1004=a, name=r['source_name'], file=f, pre=pre, size=size))
    return rows[:max_funcs]

# ---------------------------------------------------------------- compile + compare
def compile_at(src, out, flags):
    """Compile SRC (absolute) into OUT/<name>.obj the way Dynamix did: from the library folder (the parent of the source's folder) with the
    path `code\\<name>.cpp`, because __FILE__ (asserts) is stored in _DATA: retail's 6 such strings are all `code\\<file>.cpp`
    (found 2026-11-17 on filwstrm.cpp). Wine paths are case-insensitive, so a `Code` folder is named `code` here too. -> obj path or None."""
    os.makedirs(out, exist_ok=True)
    obj = '%s/%s.obj' % (out, os.path.basename(src).rsplit('.', 1)[0])
    if os.path.exists(obj): os.remove(obj)
    cwd = os.path.dirname(os.path.dirname(src)); sub = os.path.basename(os.path.dirname(src))
    arg = ('code' if sub.lower() == 'code' else sub) + '\\' + os.path.basename(src)
    inc = ';'.join(os.path.relpath(p, cwd) for p in glob_inc())
    cmd = [BCC] + flags.split() + ['-I' + inc, '-c', '-n' + os.path.relpath(out, cwd).replace('/', '\\'), arg]
    p = subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, timeout=300)
    open(obj[:-4] + '.log', 'w').write((p.stdout + p.stderr).replace('\r', ''))
    return obj if os.path.exists(obj) else None

def compile_tu(setname, flags, tu):
    out = '%s/%s' % (WORK, setname.replace('+', 'p'))
    src = '%s/darkstar/%s' % (TRIBES, tu)
    if not os.path.exists(src) and os.path.exists('%s/%s' % (TRIBES, tu)): src = '%s/%s' % (TRIBES, tu)   # program/... lies beside darkstar/
    return compile_at(src, out, flags)

def glob_inc():
    """Header dirs: every darkstar/**/inc (any case) except tools/exporters/obsolete, plus program/inc."""
    out = []
    for dp, dn, fn in os.walk(TRIBES + '/darkstar'):
        rel = os.path.relpath(dp, TRIBES + '/darkstar').split(os.sep)
        if rel[0] in ('Tools', '3DMax') or 'obs' in rel or 'Unused' in rel:
            dn[:] = []; continue
        if os.path.basename(dp).lower() == 'inc': out.append(dp)
    out.append(TRIBES + '/program/inc')
    out.append(TRIBES + '/darkstar/Dgfx/glide')      # the 3dfx Glide SDK headers of the Tribes tree (no `inc` folder name; found 2026-11-23: glidein, glidesfc, gOGLTx need glide.h; none of its 8 names exists elsewhere on the path)
    rec = [ROOT + '/recon/include'] if os.path.isdir(ROOT + '/recon/include') else []   # 1999-version headers (private) before the Tribes ones
    return [ROOT + '/tools/shim_inc'] + rec + [ROOT + '/work/gen_inc'] + sorted(out)        # gen_inc: scripts/gen_strings_h.py

def compare(cand_bytes, mask, ret):
    """-> (pct, exact, exact_calls).  exact_calls: equal except rel32 targets of E8/E9 calls/jumps that
    the compiler resolved inside the TU (no fixup, so the distance depends on layout, not codegen)."""
    ret = strip_pad(ret)
    cb = bytes(cand_bytes)
    # strip candidate trailing padding without cutting masked bytes
    while cb and cb[-1] in (0xCC, 0x90, 0x00) and (len(cb) - 1) not in mask: cb = cb[:-1]
    n = max(len(cb), len(ret))
    if n == 0: return 0.0, False, False
    m = min(len(cb), len(ret))
    diff = [i for i in range(m) if i not in mask and cb[i] != ret[i]]
    same = m - len(diff) + 0
    ex = len(cb) == len(ret) and not diff
    cov = set()
    for i in range(m - 4):
        if cb[i] in (0xE8, 0xE9) and cb[i] == ret[i]: cov.update(range(i + 1, i + 5))
    exc = len(cb) == len(ret) and all(d in cov for d in diff)
    return 100.0 * same / n, ex, exc

def run_one(args):
    setname, flags, tu, funcs, exe = args
    obj = compile_tu(setname, flags, tu)
    res = []
    if not obj:
        return [(setname, f, 'COMPILE-FAIL', 0.0, False, False) for f in funcs]
    pubs, segs, fix, segnames = parse_omf(obj)
    text = [i for i, n in segnames.items() if n in ('_TEXT', '.text')]
    by_seg = collections.defaultdict(list)
    for nm, (si, off) in pubs.items():
        if si in text: by_seg[si].append((off, nm))
    for si in by_seg: by_seg[si].sort()
    for f in funcs:
        best, bn = -1.0, 'NOSYM'
        ex = exc = False
        for si, lst in by_seg.items():
            for k, (off, nm) in enumerate(lst):
                if not nm.startswith(f['pre']): continue
                end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
                end = next((o for o, _ in lst if o > off), len(segs[si]))
                cb = segs[si][off:end]
                mask = {x - off for x in fix[si] if off <= x < end}
                pct, e, ec = compare(cb, mask, retail_bytes(exe, f['addr'], f['size']))
                if (pct, e) > (best, ex): best, bn, ex, exc = pct, nm, e, ec
        res.append((setname, f, bn, max(best, 0.0), ex, exc))
    return res

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--tus', default='', help='comma list of TU paths below darkstar/ (default: --auto best)')
    ap.add_argument('--auto', type=int, default=12, help='default TU count: those with most usable functions')
    ap.add_argument('--sets', default='')
    ap.add_argument('--min-conf', type=int, default=50)
    ap.add_argument('--max-funcs', type=int, default=600)
    ap.add_argument('--same-size-only', action='store_true', help='old behaviour: only pairs flagged same-size, 1.004 size as extent')
    ap.add_argument('-j', type=int, default=4)
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    tus = [t for t in a.tus.split(',') if t] or None
    sets = [s for s in a.sets.split(',') if s] or list(SETS)
    for s in sets:
        if s not in SETS: sys.exit('unknown set %s; known: %s' % (s, ','.join(SETS)))
    if tus is None:  # default: the --auto N TUs with the most usable verified functions
        allt = load_targets([], a.min_conf, 10**9, a.same_size_only)
        cnt = collections.Counter(t['file'].split('darkstar/', 1)[-1] for t in allt)
        cand = [f for f, _ in cnt.most_common(a.auto * 6)]
        with ThreadPoolExecutor(a.j) as ex:  # probe: keep TUs that compile with the base flag set
            ok = list(ex.map(lambda tu: compile_tu('probe', SETS['base'], tu) is not None, cand))
        tus = [f for f, g in zip(cand, ok) if g][:a.auto]
        print('probe: %d of %d candidate TUs compile; using %d' % (sum(ok), len(cand), len(tus)), file=sys.stderr)
    targets = load_targets(tus, a.min_conf, a.max_funcs, a.same_size_only)
    if not targets: sys.exit('no target functions selected')
    exe = load_exe()
    bytu = collections.defaultdict(list)
    for t in targets: bytu[t['file'].split('darkstar/', 1)[-1]].append(t)
    jobs = [(s, SETS[s], tu, fs, exe) for s in sets for tu, fs in bytu.items()]
    print('%d functions in %d TUs x %d flag sets = %d compiles' % (len(targets), len(bytu), len(sets), len(jobs)),
          file=sys.stderr)
    os.makedirs(WORK, exist_ok=True)
    with ThreadPoolExecutor(a.j) as ex:
        results = [r for rs in ex.map(run_one, jobs) for r in rs]
    with open(WORK + '/results.csv', 'w', newline='') as fh:
        w = csv.writer(fh); w.writerow(['set', 'addr', 'name', 'sym', 'pct', 'exact', 'exact_calls'])
        for s, f, sym, pct, e, ec in results: w.writerow([s, hex(f['addr']), f['name'], sym, '%.1f' % pct, int(e), int(e or ec)])
    agg = collections.OrderedDict((s, [0, 0, 0.0, 0, 0]) for s in sets)  # n, exact, sum pct, compile-fail, exact+calls
    for s, f, sym, pct, e, ec in results:
        g = agg[s]; g[0] += 1; g[1] += e; g[2] += pct; g[3] += sym == 'COMPILE-FAIL'; g[4] += bool(e or ec)
    print('%-8s %6s %6s %12s %7s %9s  %s' % ('set', 'funcs', 'exact', 'exact+calls', 'mean%', 'cc-fail', 'flags'))
    for s, (n, e, sp, cf, ec) in sorted(agg.items(), key=lambda kv: (-kv[1][4], -kv[1][1], -kv[1][2])):
        print('%-8s %6d %6d %12d %7.1f %9d  %s' % (s, n, e, ec, sp / max(n, 1), cf, SETS[s] if a.v else ''))
    if a.v:
        for s, f, sym, pct, e, ec in results:
            if s == sets[0]: print('  %-8s %s %-40s %5.1f%% %s' % (s, hex(f['addr']), f['name'], pct, 'EXACT' if e else ('EXACT+calls' if ec else sym)))

if __name__ == '__main__':
    main()
