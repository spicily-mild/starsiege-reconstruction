#!/usr/bin/env python3
"""Does bcc32's output depend on WHERE a source is compiled? Every scratch compile (try_func.py, swap_preflight.py, part_move.py, the agents' work folders) assumes it does not; this probe measures it.

usage (repo root): python3 -I scripts/probes/path_independence.py [N=10]     N swapped files, spread evenly over tools/swaps.txt
Each source is copied (with the headers of its own folder) to two scratch trees of different depth and name length under
$SS_WORK/pi/ (default work/pi/): short `a/<lib>/code/` and long `a_much_longer_directory_name/level2/level3/<lib>/code/`, compiled
with calibrate.compile_at (the project's flags; the include path and the output folder are relative to the compile folder, so their
text differs between the two), and compared with the object of the real location recon/<lib>/code/: public names and offsets, the
bytes of every segment, every fixup (calibrate.parse_omf). Comment records (dependency lists with paths and times) are not compared.
Last line: files compared, equal, different (named with the first difference), left out by reason.
Result (2026-12-06, N=10 and the three assert-heavy files simTerrain, simPlanet, ts_shadow): 13 files compared at 3 locations: 13 equal,
0 different; the control (one function appended) reads DIFFERENT. Not covered: a header copy beside the source (bcc32 takes the
include-path copy first: a known trap, HANDOFF_MATCHING section 8), another drive or a path with spaces.
"""
import os, sys, shutil, glob
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c
def lines():
    out = []
    for l in open(ROOT + '/tools/swaps.txt', encoding='utf-8'):
        l = l.strip()
        if l and not l.startswith('#') and l.split()[0].endswith('.cpp'): out.append(l.split()[0])
    return out
def build(src, tree, work):
    lib = src.split('/')[1]; d = '%s/%s/%s/code' % (work, tree, lib); os.makedirs(d, exist_ok=True)
    for h in glob.glob(os.path.dirname(ROOT + '/' + src) + '/*.h'): shutil.copy(h, d)
    dst = d + '/' + os.path.basename(src); shutil.copy(ROOT + '/' + src, dst)
    for attempt in (1, 2):
        try: return c.compile_at(dst, '%s/%s/obj' % (work, tree), c.BASE)
        except Exception: pass
    return None
def sig(obj):
    pubs, segs, fix, names = c.parse_omf(obj)
    return {'publics': sorted(map(repr, pubs.items() if isinstance(pubs, dict) else pubs)),
            'segments': sorted((repr(k), bytes(v) if isinstance(v, (bytes, bytearray)) else repr(v)) for k, v in (segs.items() if isinstance(segs, dict) else enumerate(segs))),
            'fixups': sorted(map(repr, fix.items() if isinstance(fix, dict) else fix))}
def main(a):
    n = int(a[0]) if a else 10
    work = os.path.abspath(os.environ.get('SS_WORK', ROOT + '/work')) + '/pi'
    L = lines(); pick = [L[i] for i in range(len(L) // (2 * n), len(L), max(1, len(L) // n))][:n]
    for extra in ('recon/sim/code/simTerrain.cpp', 'recon/simobjects/code/simPlanet.cpp', 'recon/ts3/code/ts_shadow.cpp'):
        if extra in L and extra not in pick: pick.append(extra)
    eq = 0; diff = []; left = {}
    for src in pick:
        here = None
        try: here = c.compile_at(ROOT + '/' + src, work + '/real/obj', c.BASE)
        except Exception: pass
        objs = [here, build(src, 'a', work), build(src, 'a_much_longer_directory_name/level2/level3', work)]
        if not all(objs): left['compile failed or timed out'] = left.get('compile failed or timed out', 0) + 1; print('LEFT OUT  %s (%s)' % (src, ['ok' if o else 'none' for o in objs])); continue
        s = [sig(o) for o in objs]
        bad = [k for k in s[0] if s[0][k] != s[1][k] or s[0][k] != s[2][k]]
        if bad: diff.append(src); print('DIFFERENT %s: %s' % (src, ', '.join(bad)))
        else: eq += 1; print('equal     %s (%d publics, %d segments, %d fixup groups; whole contents compared)' % (src, len(s[0]['publics']), len(s[0]['segments']), len(s[0]['fixups'])))
    # negative control: the same compare must see a real difference (one function appended to the short-tree copy of the first file)
    src = pick[0]; lib = src.split('/')[1]; dst = '%s/ctl/%s/code/%s' % (work, lib, os.path.basename(src)); build(src, 'ctl', work)
    open(dst, 'a').write('\nint pi_control_fn(int x) { return x + 7; }\n')
    o = c.compile_at(dst, work + '/ctl/obj', c.BASE); r = c.compile_at(ROOT + '/' + src, work + '/real/obj', c.BASE)
    print('control (one function appended to %s): %s' % (os.path.basename(src), 'not compiled' if not (o and r) else 'DIFFERENT, as it must be' if sig(o) != sig(r) else 'EQUAL: THE COMPARE IS BLIND'))
    print('%d files compared at 3 locations: %d equal, %d different%s; left out: %s' % (eq + len(diff), eq, len(diff), ' (' + ', '.join(diff) + ')' if diff else '', left or 'nothing'))
if __name__ == '__main__': main(sys.argv[1:])
