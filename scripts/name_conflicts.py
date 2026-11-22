#!/usr/bin/env python3
"""One name per retail address (cheap-list multiplier, 2026-11-22; idea from rea's verify-ghidra-prototype-conflicts): find the
callers that reach one retail function or global under different mangled names, before a relink fails on them.

usage (repo root): .venv/bin/python -I scripts/name_conflicts.py [--objs DIR] [--list SWAPS] [--new OBJ ADDR [DATA]] [--all]
  default     every active line of tools/swaps.txt, objects from work/m4/ (the last check_state --full)
  --objs DIR  take the objects from DIR instead (e.g. an agent's work/<name>; searched recursively by file stem)
  --list F    a swaps list other than tools/swaps.txt (e.g. work/<name>/swaps.txt)
  --new OBJ ADDR [DATA]  also take OBJ as if it were swapped at ADDR (its publics count as definitions): the check before a swap
  --all       print every address that more than one name reaches, not only the conflicts
How: obj_externs.resolve() gives, per swapped object, the retail address each external name's fixups land on (from the retail bytes
at the fixup sites); each swapped object's code publics are definitions at swaps address + offset. Reported:
  UNRESOLVED-AFTER-SWAP  a name an object calls lands on an address that a swapped object defines under ANOTHER name: ILINK32
                         reports the caller's name as an unresolved external (the four failures of 2026-11-21 were this kind once
                         the callee was swapped)
  TWO-NAMES              two or more names land on one address that no swapped object defines yet: the relink breaks on the day it
                         is swapped; give every caller the definition's name and signature (C46/C47)
Communal names (inline functions, vtables, type descriptors in virtual segments) are left out: one copy is kept by name, and the
delinker's outside-communal rule handles their addresses.
GATE (2026-11-22, the four relink failures of 2026-11-21, 4 of 4 found): work/veh9 (TWO-NAMES 0x46cd58: sub_46cd58() / sub_46cd58(SimQuery*);
also 0x468e78), work/veh10 (TWO-NAMES 0x468e78: sub_468e78 / vehicleGhostStep), work/veh4 + --new vehicle_p1d.obj 47868c
(UNRESOLVED-AFTER-SWAP: executeVehicleScript, two signatures), tank_p2g rebuilt with the old declaration (UNRESOLVED-AFTER-SWAP
0x61ffec: AimObj::sub_61ffec against TS::ShapeInstance::setDetailLevel). Current tree on 2026-11-22: 0 unresolved, 20 TWO-NAMES
(listed in docs/PROGRESS_LOG.md). Cost: about 1 s for 485 objects."""
import os, sys, glob, collections
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); os.chdir(ROOT); sys.path.insert(0, ROOT + '/scripts')
import obj_externs, calibrate as c, delink

def opt(a, k, n=1):
    if k not in a: return None
    i = a.index(k); return a[i + 1:i + 1 + n] if n > 1 else a[i + 1]

def main():
    a = sys.argv[1:]
    objdir = opt(a, '--objs') or 'work/m4'; lst = opt(a, '--list') or 'tools/swaps.txt'; ALL = '--all' in a
    new = None
    if '--new' in a:
        i = a.index('--new'); new = [a[i + 1], int(a[i + 2], 16)] + ([int(a[i + 3], 16)] if len(a) > i + 3 and not a[i + 3].startswith('--') else [])
    pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    work = []
    for l in open(lst):
        if not l.strip() or l.lstrip().startswith('#'): continue
        f = l.split(); stem = os.path.basename(f[0]).rsplit('.', 1)[0]
        objs = glob.glob('%s/**/%s.obj' % (objdir, stem), recursive=True) or glob.glob('work/m4/%s.obj' % stem)
        if not objs: continue
        work.append((stem, max(objs, key=os.path.getmtime), int(f[1], 16), int(f[2], 16) if len(f) > 2 and all(ch in '0123456789abcdefABCDEF' for ch in f[2]) else None))
    if new: work.append((os.path.basename(new[0]).rsplit('.', 1)[0] + ' (new)', new[0], new[1], new[2] if len(new) > 2 else None))
    defs = {}                                   # address -> (name, stem) of swapped code publics
    calls = collections.defaultdict(lambda: collections.defaultdict(set))      # address -> name -> {stems}
    comm = set()
    for stem, obj, ta, da in work:
        pubs, segs, fix, segn = c.parse_omf(obj)
        text = {k for k, v in segn.items() if v == '_TEXT'}
        for nm, (si, off) in pubs.items():
            if si in text: defs.setdefault(ta + off, (nm, stem))
        placement = {'_TEXT': ta}
        if da is not None: placement['_DATA'] = da
        d0 = open(obj, 'rb').read()
        for r in obj_externs.omf.records(d0):                         # names this object defines as communals (virtual segments)
            if r[0] == 0xB0: comm.update(nm for nm, dt, L in obj_externs._comdefs(r[1]))
        try: found, bad = obj_externs.resolve(obj, placement, pe)
        except Exception as e: print('SKIP %s: %s' % (stem, e)); continue
        for nm, addrs in found.items():
            if nm in segn.values() or nm.startswith(('_TEXT', '_DATA', '_BSS')): continue      # segment targets, not names
            for ad in addrs: calls[ad][nm].add(stem)
    nconf = ntwo = 0
    for ad in sorted(calls):
        names = {n: st for n, st in calls[ad].items() if n not in comm}      # communals: one copy by name, never unresolved
        d = defs.get(ad)
        other = {n: s for n, s in names.items() if not (d and n == d[0])}
        if d and other:
            for n, s in other.items():
                nconf += 1
                print('UNRESOLVED-AFTER-SWAP %#x: defined as %s (%s); called as %s by %s' % (ad, d[0], d[1], n, ', '.join(sorted(s))))
        elif not d and len(names) > 1:
            ntwo += 1
            print('TWO-NAMES %#x: %s' % (ad, '; '.join('%s (%s)' % (n, ', '.join(sorted(s))) for n, s in sorted(names.items()))))
        elif ALL and len(names) > 1:
            print('several   %#x: %s' % (ad, '; '.join(sorted(names))))
    print('name_conflicts: %d objects, %d addresses reached by name; %d UNRESOLVED-AFTER-SWAP, %d TWO-NAMES' % (len(work), len(calls), nconf, ntwo))

if __name__ == '__main__': main()
