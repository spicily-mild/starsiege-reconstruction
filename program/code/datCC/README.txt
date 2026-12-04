datCC: the case bodies of DatPlugin::consoleCallback (retail 1.000 0x41092c-0x4188d4, 32,680 B, ONE function). dc_skel, 2026-12-03.
Everything here is a reconstruction. Command names: the addCommand(id,"name") calls of DatPlugin::init (DatPlugin_p1.cpp); other names are GUESSES.

LAYOUT
  recon/program/code/DatPlugin_cc.cpp   head + `switch (id)` + 98 bodies as `#include "code/datCC/NNN_name.inc"` (NNN = SOURCE order = address order, CSV column
                                        source_order). Labels are the ids of the jump table 0x410950 (121 entries, ids 0 and 70 = default 0x418881, 119 labels):
                                        shared bodies carry several labels (TankBase 11+22, ..., mountInfo1 71,74,77,81,84,92,98,102). DO NOT edit the case list;
                                        regenerate only with recon/program/tools_dc_skel/gen_skel.py (never overwrites an .inc; rewrites DatPlugin_cc.cpp from tools_dc_skel/head.txt).
  recon/program/code/datCC/NNN_name.inc ONE case body each. A batch agent edits ONLY the .inc files of its cases (plus standins.h when a body needs a declaration; say so).
  recon/program/code/datCC/standins.h   local STAND-INS: DatPluginF (DatPlugin's layout with names; F(this)), HardPointF, ArmorF, VehicleF/HercF/TankF/FlyerF (views of the
                                        definition objects), HercDefinitionD, findVehicleDefinition, hercDefs, kDegToRad (retail 0x4188cc). Extend, never move a member.
  recon/notes/datplug_cases_2026-12-03.csv  retail start and size of each case (made by tools_dc_skel/cases_csv.py).
  A stub is `// stub: order NNN, retail START, N B` + `break;`. Written cases start `// written (dc_skel ...)`.
  Include path: the file includes "code/datCC/NNN.inc" (the compile runs from the folder above code/).

THE HEAD (retail 0x41092c-0x410950, then the table)
  this=eax -> esi; console=edx [ebp-4] (named `con`); id=ecx; stack: argv [ebp+8] -> ebx, argc [ebp+0xc]; frame 0x6a0 B; `cmp ecx,0x78; ja 0x418881; jmp [ecx*4+0x410950]`.
  No manager locals (unlike ESBasePlugin). Every exit is `jmp 0x418881` = `xor eax,eax` (return 0): the function ends `return 0;`.
  Console output: `con->printf(...)` (param, [ebp-4]) in all written cases.
  Integer arguments are `atoi(argv[i])` (call 0x6ae17c = atol), floats `atof(argv[i])` (0x6ae168). Degrees are `* kDegToRad` (double 0x4188cc).
  defaultWeapons / defaultMountables store [i - 1] (retail displacement 0x157 + i / 0x162 + 2i = arrays at 0x158 / 0x164, as newHerc's init loops show).
  The "current definition" pointers of DatPlugin: +0x0c weapon, +0x10 hard point, +0x18 herc, +0x1c tank (vehicleArtillery, Tank*), +0x20 flyer, +0x24 sensor, +0x28 turret,
  +0x2c reactor, +0x30 armor, +0x34 shield, +0x3c mountable, +0x40 vehicle (any kind), +0x44/+0x48/+0x4c/+0x50 its four Vectors.

HOW TO COMPILE AND SCORE (repo root; SS_WORK is your own folder; about 1 min per compile)
  export SS_WORK=work/<yourname>
  .venv/bin/python -I scripts/try_func.py recon/program/code/DatPlugin_cc.cpp consoleCallback 0x41092c     # compile check (whole-function verdict stays DIFF)
  recon/program/tools_dc_skel/score.sh                 # per-case table of the cases that are not MISSING (EXACT rows are in --all: add `--all`); `--case VALUE` prints the hunks of one case; `--real` scores the file unchanged
      (score.sh builds $SS_WORK/code/DatPlugin_cc.cpp = the real file + ONE scoring-only line before `switch (id)` that uses argv eight times, so argv lives in ebx like
       in retail; then runs scripts/switch_cases.py OBJ @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp)
  .venv/bin/python -I recon/program/tools_dc_skel/case.py ORDER...    # retail disassembly of a case, strings and callee names added (ORDER = source order)
  python3 -I recon/program/tools_dc_skel/batches.py                  # the stub batches
  The row key is the case VALUE (the id; for a shared body the first id). EXACT = same instructions with frame offsets and registers masked.
  The jump table pairs: "table at +0x57, 121 entries, bias 0" against retail's 121 entries, bias 0 (switch_cases --frame --regs prints it).
WHAT THE SCORE CAN AND CANNOT SAY
  - atoi spills: retail stores the argument of EVERY atoi call into a fresh frame slot (`mov [ebp-0x2a0],edx; mov ecx,[ebp-0x2a0]; push ecx`, slots rising through the
    function). Ours has no spill: cases with atoi read DIFF with "delete mov [ebp-F],R / mov R,[ebp-F]" as the only hunk (hercFootprint, weaponAmmo,
    weaponEnergy, defaultWeapons, tankSound, armorInfoSpecial, droneExplosion, salvage). Tried (6 spellings, none moves it): atol(), (int)atol(), strtol(,,10), atoi((char *)..),
    a `const char *s = argv[i]` local, an inline wrapper. Probably the macro/inline of the 1999 stdlib; do not chase per case.
  - hercRot/TankRot/FlyerRot: `pop ecx` after the atof call sits one instruction later in ours (SIZE= verdict): the same shape as the Fear rot cases; 2 spellings tried.
  - Our function is small until the bodies exist: bodies that are still `break;` stubs merge with the exit and read MISSING.
  - A case is DONE when it reads EXACT or when the only hunks are the atoi spills above (say which).
Header requests: DatPlugin_p.h: name curHardPoint (+0x10), curTank (+0x1c), curVehicle (+0x40) ... (DatPluginF in standins.h), a retBuf at +0x0e is NOT needed here (no case writes the buffer yet);
HercDefinition constructor (PlayerManager_p.h declares it empty); WeaponData is used as it is (Weapon.h).
