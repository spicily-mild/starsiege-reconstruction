#!/usr/bin/env python3
"""Gate for the five permuter passes of 2026-11-22: plant the opposite form of a known exact function, run cpp_permuter.py one round,
expect EXACT again; the file is restored from a copy and compared byte for byte after every case. Run from the repo root:
  .venv/bin/python -I recon/notes/permuter/gate_2026-11-22/gate.py [CASE...]      (private: holds pieces of recon/ sources)"""
import os, sys, shutil, subprocess, filecmp
ROOT = os.getcwd(); OUT = 'recon/notes/permuter/gate_2026-11-22'
CASES = {
 'if_switch': ('recon/program/code/tank_p3c.cpp', 'Tank::read(', '@Tank@read$', '0x4369f0',
   [("""   switch (v)   // an empty switch on the version byte gives retail's `dec al` (an `if` gives `cmp al,1`; herc2 2026-11-21, C40)
   {
   case 1:
      break;
   }""", """   if (v == 1)
   {
   }""")]),
 'name_cond': ('recon/program/code/staticShape_p3a.cpp', 'StaticShape::packUpdate(', '@StaticShape@packUpdate$', '0x454b74',
   [("   bool animFlag = (mask & 0x10) != 0;\n", ""), ("writeFlag(animFlag)", "writeFlag((mask & 0x10) != 0)")]),
 'split_init': ('recon/program/code/tank_p2g.cpp', 'Tank::getEyeTransform(', '@Tank@getEyeTransform$', '0x430df4',
   [("   TMat3F node;\n   node = obj594->xformAt(nodeIndex);", "   TMat3F node = obj594->xformAt(nodeIndex);")]),
 'ref_local': ('recon/program/code/vehicle_p2hb.cpp', 'Vehicle::aiUpdateAim(', '@Vehicle@aiUpdateAim$', '0x47bd10',
   [("TMat3F node = obj594->xformAt(nodeIndex);", "const TMat3F &node = obj594->xformAt(nodeIndex);")]),
 'ctor_fields': ('recon/program/code/tank_p1a.cpp', 'Tank::aimStep(', '@Tank@aimStep$', '0x42f278',
   [("   EulerF e(0, 0, unkC88);", "   EulerF e;\n   e.x = 0;\n   e.y = 0;\n   e.z = unkC88;")]),
}
for name in (sys.argv[1:] or CASES):
    f, func, sym, addr, edits = CASES[name]
    bak = os.path.join(OUT, os.path.basename(f) + '.orig'); shutil.copyfile(f, bak)
    try:
        s = open(f, encoding='latin-1').read()
        for a, b in edits:
            assert s.count(a) == 1, (name, a[:40], s.count(a)); s = s.replace(a, b)
        open(f, 'w', encoding='latin-1').write(s)
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', 'scripts/cpp_permuter.py', f, func, sym, addr, '--depth', '1',
                            '--out', os.path.join(OUT, name)], capture_output=True, text=True)
        last = [l for l in r.stdout.splitlines() if l.startswith(('best:', 'EXACT'))]
        print('%-11s %s' % (name, ' | '.join(last) or r.stdout[-300:] + r.stderr[-300:]), flush=True)
    finally:
        shutil.copyfile(bak, f); assert filecmp.cmp(bak, f, shallow=False), 'RESTORE FAILED ' + f; os.remove(bak)
print('gate done; all files restored')
