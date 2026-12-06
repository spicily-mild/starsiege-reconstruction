#!/usr/bin/env python3
"""Probe (2026-12-06, test T2 of the f4d review, pass 2): is simVolumetric's dead 0x74-byte frame block the tail of a larger object whose first member is the BitSet16 that flagsGet() returns?

usage (repo root): .venv/bin/python -I scripts/probes/bitset_hole/struct_first_member.py
Builds six variants of recon/common/code/simVolumetric.cpp (with a changed copy of the Tribes simVolumetric.h in work/gen_inc/, removed
at the end) into work/t190/vol/<variant>/ and prints, for drawCube 0x65e618 and write 0x660cd0: the frame size (compiled | retail), the
slot of the BitSet16 (retail: drawCube ebp-0x76, write ebp-0x78) and funcdiff's strict and -s similarity.
  v1 flagsGet() returns `struct FlagsX : BitSet16 { char pad[0x74]; }`, drawCube's `faces` is a FlagsX
  v2 FlagsX holds the BitSet16 as its first member (not a base)          v3 as v1, and drawCube reads `faces = flagsGet()`
  v4 a named local `struct { BitSet16 f; char pad[0x74]; }` in the function body holds the copy (the review's literal form)
  v5 inside the inline: `struct { BitSet16 m0; char pad[0x74]; } o; BitSet16 &tmp = o.m0; tmp = flags; return tmp;`
  v6 as v4 with the pad first
RESULT (2026-12-06, one round, the stop rule of the test: "size right but hole misplaced in all variants" = refuted):
  drawCube: v1-v4 and v6 give retail's frame size exactly (add esp, 0xfffffe08), but the 0x76-byte object lies in the LOW part of the
  frame (ebp-0x17c; v6 ebp-0x108) where retail has it at the top (ebp-0x76, above every 4-byte slot); v5 keeps no block at all.
  write: frame 0x88 against retail 0x84, the object at ebp-0x88 (below `position`) where retail has it at ebp-0x78 (above `position`).
  So Borland allocates an aggregate of this size after the small locals and temporaries, and retail's dead block sits AMONG the small
  ones, directly before the flagsGet() result: it is not one large object in any form tried here. What is left to try is a run of
  small dead slots (C33: one named return = one dead 4-byte slot; 0x74 = 29 of them) from the 1999 inline's body.
Leaves out: inspectWrite, inspectRead, packUpdate (same cause; not printed), and every form that changes the instructions."""
import os, re, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))); os.chdir(ROOT); sys.path.insert(0, 'scripts')
import calibrate as c
h = open('tribes/darkstar/common/Sim/Inc/simVolumetric.h', encoding='latin-1').read()
src = open('recon/common/code/simVolumetric.cpp', encoding='latin-1').read()
G = """            BitSet16 flagsGet ( void )  \n                        {  return flags;                }"""
F = 'BitSet16        faces = flags;'
W = """      UInt16   toggles = image.flagsGet () & BoxRenderDmlImage::ALL;\n      sio.write ( sizeof(toggles), (void *) &toggles );"""
assert h.count(G) == 1 and src.count(F) == 1 and src.count(W) == 1
X1 = "            struct FlagsX : public BitSet16 { char pad[0x74]; FlagsX(const BitSet16 &b) : BitSet16(b) {} };\n            FlagsX flagsGet ( void )  \n                        {  return flags;                }"
X2 = "            struct FlagsX { BitSet16 b; char pad[0x74]; FlagsX(const BitSet16 &s) : b(s) {} operator unsigned int() const { return b; } UInt16 test(BitMask16 s) const { return b.test(s); } };\n            FlagsX flagsGet ( void )  \n                        {  return flags;                }"
X5 = "            BitSet16 flagsGet ( void )  \n                        {  struct { BitSet16 m0; char pad[0x74]; } o; BitSet16 &tmp = o.m0; tmp = flags; return tmp; }"
def body(first): return W.replace('image.flagsGet ()', '(wb.t = image.flagsGet (), wb.t)').replace('      UInt16', '      struct { %s } wb;\n      UInt16' % first, 1)
V = {'v1': (X1, 'FlagsX          faces = flags;', W), 'v2': (X2, 'FlagsX          faces = flags;', W), 'v3': (X1, 'FlagsX          faces = flagsGet();', W),
     'v4': (G, 'struct { BitSet16 f; char pad[0x74]; } fb; fb.f = flags;\n#define faces fb.f', body('BitSet16 t; char pad[0x74];')),
     'v5': (X5, 'BitSet16        faces = flagsGet();', W),
     'v6': (G, 'struct { char pad[0x74]; BitSet16 f; } fb; fb.f = flags;\n#define faces fb.f', body('char pad[0x74]; BitSet16 t;'))}
FUN = [('drawCube', '0x65e618', r'word ptr \[ebp - (0x[0-9a-f]+)\], cx'), ('@SimVolumetric@write$', '0x660cd0', r'word ptr \[ebp - (0x[0-9a-f]+)\], dx')]
def fd(obj, sym, addr, *fl): return subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, '-C', '0'] + list(fl), capture_output=True, text=True).stdout
print('variant  function   frame compiled|retail   BitSet16 slot compiled|retail   strict   -s')
for k, (hh, ff, ww) in V.items():
    inc = 'work/gen_inc/simVolumetric_x_%s.h' % k; open(inc, 'w', encoding='latin-1').write(h.replace(G, hh))
    d = 'work/t190/vol/%s/common/code' % k; os.makedirs(d, exist_ok=True)
    open(d + '/simVolumetric.cpp', 'w', encoding='latin-1').write(src.replace('#include "simVolumetric.h"', '#include "simVolumetric_x_%s.h"' % k).replace(F, ff).replace(W, ww))
    try: obj = c.compile_at(os.path.abspath(d + '/simVolumetric.cpp'), os.path.abspath('work/t190/vol/%s/out' % k), c.SETS['base'] if hasattr(c, 'SETS') else c.BASE)
    finally: os.remove(inc)
    if not obj: print('%s  COMPILE-ERROR (work/t190/vol/%s/out/simVolumetric.log)' % (k, k)); continue
    for sym, addr, pat in FUN:
        o, s = fd(obj, sym, addr), fd(obj, sym, addr, '-s'); sim = lambda t: (re.search(r'similarity ([\d.]+)%', t) or [0, '?'])[1]
        fr = re.search(r'add esp, (\S+)\s+\|\s+\S+\s+add esp, (\S+)', o); frame = ('%#x|%#x' % tuple((-int(x, 0)) & 0xffffffff if int(x, 0) > 0x7fffffff or int(x, 0) < 0 else int(x, 0) for x in fr.groups())) if fr else 'equal'
        sl = [m for l in o.splitlines() for m in [re.search(pat + r'\s+\|.*' + pat, l)] if m]
        print('%-8s %-10s %-23s %-30s %6s  %6s' % (k, sym.strip('@$').split('@')[-1], frame, '%s|%s' % sl[0].groups() if sl else '(not a paired store)', sim(o), sim(s)))
