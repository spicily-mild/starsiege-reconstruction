#!/usr/bin/env python3
"""Probe (2026-11-27): externals of swapped objects that reach library code under a name the passing relink does not hold there.

Why: SaveGameRest_p1.cpp called mkdir("savedGames"). Retail's call (0x555cf2) goes to 0x6ac3d0, the CW32MT.LIB module MKDIR.C,
public `__mkdir` (C name _mkdir). `mkdir` is the public `_mkdir`, a separate 8-byte stub module that retail does not hold. Every
per-function tool said EXACT (a call's target is a fixup), the placement check said "0 swaps fail", and the relink then pulled the
stub from the library: the library tail from 0x6ac838 lay 8 B late and eight other files "differed". Cost: three gate runs of an
agent, one test of the lead, and a wrong lead ("mid-dword data") in STATUS and blockers.csv. The library is the one place where
the linker resolves a swapped object's external by NAME and not by the address the delinker gives it.

Rule: an external of a swapped object whose fixups imply ONE retail address inside the linked library's code (startup below
0x401108, RTL code 0x6a6684-0x6b301c; the bounds of scripts/delink_retail.py) must be a public
at that address in the map of the last passing relink (work/retail_relink/x.map). If it is not, the name is another library
symbol (it pulls another module) or no library symbol at all.
A C++ name is compared without its arguments (the map prints names demangled), so a wrong overload passes.
Left out, and printed: the import thunks (0x6b301c-0x6b376a: the map lists no public there), library DATA and BSS (delink_retail.py computes their bounds; not read here), externals whose fixups
imply several addresses (obj_externs.py reports those), and objects that are missing.

usage (repo root): .venv/bin/python -I scripts/probes/lib_extern_check.py [ALL.SWAPS ...] [--map X.MAP] [--obj OBJ SEG=HEX [SEG=HEX ...]]
   default ALL.SWAPS: work/m4/all.swaps (written by tools/check_state); an agent passes work/NAME/all.swaps or one object:
   .venv/bin/python -I scripts/probes/lib_extern_check.py --obj work/NAME/File_p1.obj _TEXT=555634 _DATA=6e8691
exit status 1 when something is flagged.

Gate (2026-11-27; the swapped files of the passing relink are the known truth: none may be flagged, and the failing object must be).
Round 1: 908 of 804 objects' externals flagged (about 700 import names: the map lists no public at a thunk; the rest C++ names,
which the map prints demangled). Round 2 (imports left out, C++ names compared without arguments): 46 flagged, all the one name
`@typeinfo@name$xqv` (the const-member form `$xq` was not cut); with that form cut, still round 2:
SCORE: 804 passing objects (work/m4/all.swaps), 919 externals into library code: 0 flagged. The failing SaveGameRest_p1.obj kept in
work/savegame: 1 flagged, `_mkdir` at 0x6ac3d0 where the relink holds `__mkdir`. Gate met in round 2 of 2. One known case only:
a hint before a relink, not a proof that a relink passes.
"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts')
import obj_externs, delink

TEXT_BASE = 0x401000
REGIONS = (('startup', 0x401000, 0x401108), ('RTL code', 0x6a6684, 0x6b301c))   # import thunks 0x6b301c-0x6b376a: no publics in the map (round 1: 700 false flags)


def map_publics(path):
    """{address: set(names)} of section 1 from a Borland map's "Publics by Name" list."""
    at = {}
    on = False
    for line in open(path, errors='replace'):
        if 'Publics by Name' in line: on = True; continue
        if 'Publics by Value' in line: break
        if not on: continue
        m = re.match(r'\s*0001:([0-9A-Fa-f]{8})\s+(.+?)\s*$', line)
        if m: at.setdefault(TEXT_BASE + int(m.group(1), 16), set()).add(m.group(2))
    return at


def base_of_extern(n):
    """`@strstr$qpcpxc` -> `strstr`, `@Cls@f$qv` -> `Cls::f`, `@$bnew$quipv` -> `operator`; a C public (`__mkdir`) stays as it is."""
    if not n.startswith('@'): return n
    b = n[1:]
    m = re.search(r'\$[xw]*q', b[1:])                # `$q` starts the arguments; `$xq` a const member, `$wq` a volatile one
    if m: b = b[:1 + m.start()]
    if b.startswith('$b') or '@$b' in b: return 'operator'
    return b.replace('@', '::')


def base_of_public(n):
    b = n.split('(')[0].strip()
    b = b.split(' ')[-1] if ' ' in b and 'operator' not in b else b
    return 'operator' if 'operator' in b else b


def region(a):
    for name, lo, hi in REGIONS:
        if lo <= a < hi: return name
    return None


def main(argv):
    mp = ROOT + '/work/retail_relink/x.map'
    lists, objs = [], []
    k = 0
    while k < len(argv):
        if argv[k] == '--map': mp = argv[k + 1]; k += 2
        elif argv[k] == '--obj':
            pl = {}; k2 = k + 2
            while k2 < len(argv) and '=' in argv[k2]:
                s, v = argv[k2].split('=', 1); pl[s] = int(v, 16); k2 += 1
            objs.append((argv[k + 1], pl)); k = k2
        else: lists.append(argv[k]); k += 1
    if not lists and not objs: lists = [ROOT + '/work/m4/all.swaps']
    for lp in lists:
        for line in open(lp):
            f = line.split()
            if not f or f[0].startswith('#'): continue
            pl = {}
            for x in f[1:]:
                if '=' in x:
                    s, v = x.split('=', 1); pl[s] = int(v, 16)
            objs.append((f[0], pl))
    at = map_publics(mp)
    pe = delink.PE(ROOT + '/data/builds/Starsiege_1000_retail.exe')
    flagged = checked = missing = several = libnames = 0
    for obj, pl in objs:
        p = obj if os.path.isabs(obj) else os.path.join(ROOT, obj)
        if not os.path.isfile(p):
            missing += 1; print('MISSING OBJECT (not checked):', obj); continue
        checked += 1
        found, _bad = obj_externs.resolve(p, pl, pe)
        for name, addrs in sorted(found.items()):
            lib = [a for a in addrs if region(a)]
            if not lib: continue
            if len(addrs) > 1:
                several += 1; continue
            a = lib[0]; libnames += 1
            if name in at.get(a, ()) or base_of_extern(name) in {base_of_public(n) for n in at.get(a, ())}: continue
            flagged += 1
            print('FLAG %s: external `%s` reaches %s 0x%x, where the passing relink holds %s' % (
                os.path.basename(obj), name, region(a), a, ', '.join('`%s`' % n for n in sorted(at.get(a, []))) or 'no public'))
    print('lib_extern_check: %d objects checked, %d externals into library code, %d flagged; left out: %d missing objects, '
          '%d externals with several addresses, import thunks and library DATA/BSS (not checked); map %s' % (
              checked, libnames, flagged, missing, several, os.path.relpath(mp, ROOT)))
    return 1 if flagged else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
