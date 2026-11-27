"""Gate for funcdiff's type-descriptor check (2026-11-26): every function of every swapped file (tools/swaps.txt, objects in work/m4)
that references an `@$xt$` descriptor is run through funcdiff at its relink address (swaps address + offset in _TEXT); the relink
passes, so every XT-MISMATCH line is a false alarm. Prints one table line per object with references and the totals.
usage: .venv/bin/python -I scripts/probes/xt_sweep.py [MAX_OBJECTS]"""
import os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, obj_externs
lim = int(sys.argv[1]) if len(sys.argv) > 1 else 10 ** 9
tot = dict(objs=0, funcs=0, refs=0, bad=0, notrun=0)
for l in open(ROOT + '/tools/swaps.txt'):
    t = l.split()
    if not t or t[0].startswith('#') or len(t) < 2: continue
    obj = ROOT + '/work/m4/' + os.path.basename(t[0])[:-4] + '.obj'
    if not os.path.exists(obj): continue
    pubs, segs, fix, names = c.parse_omf(obj)
    ts = [si for si, sn in names.items() if sn == '_TEXT']
    if len(ts) != 1: continue
    si = ts[0]; base = int(t[1], 16)
    lst = sorted((o, n) for n, (s, o) in pubs.items() if s == si)
    xs = [o for sg, o, rel, kind, n, add in obj_externs.fixups(obj) if sg == '_TEXT' and n.startswith('@$xt$')]
    if not xs: continue
    tot['objs'] += 1
    if tot['objs'] > lim: break
    for k, (off, nm) in enumerate(lst):
        end = lst[k + 1][0] if k + 1 < len(lst) else len(segs[si])
        if not any(off <= x < end for x in xs): continue
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, nm, '%x' % (base + off), str(end - off)],
                           capture_output=True, text=True).stdout.splitlines()
        tot['funcs'] += 1
        for x in r:
            if x.startswith('XT-MISMATCH'): tot['bad'] += 1; print(os.path.basename(obj), nm, x)
            elif x.startswith('xt check: not run') or 'not paired' in x: tot['notrun'] += 1
            elif x.startswith('xt check:'): tot['refs'] += int(x.split()[2])
print('sweep: %(objs)d objects, %(funcs)d functions, %(refs)d descriptor references, %(bad)d XT-MISMATCH (false alarms), %(notrun)d not checked' % tot)
