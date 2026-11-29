# datplugin class run, 2026-11-29 (matcher, stopped at its request budget)

## Bounds and evidence
- The DatPlugin file is retail 0x40fe24-0x41922c, not 0x419a88. Evidence: (a) 0x419840-0x419934 is a 10-function header helper set
  (helperSet_419840.cpp) and 0x419934-0x4199e4 the chat-dispatcher helpers (chatHelpers_419970.cpp): the helper sets open a file
  (skill starsiege-only), so 0x419840 starts the next file (PlayerPacketStreamClient ctor 0x4199e4, 0x419a58 setNotifyObject twin are
  that file's); (b) _DATA: DatPlugin's vtable 0x6b7028 (6 slots, ends 0x6b7040) is followed by the 23-entry component-type table
  0x6b7040-0x6b71b0 (count 0x17 at 0x6b71b0), then a second ".dtb .dtf .sae" header literal run (0x6b71b4) and the type names: a second
  header chain means a second file begins at the table. Its code is 0x41922c componentTypeFromName (the first user of the table),
  0x419278, 0x4192a8 findItem, 0x4192dc find-or-create, the static pair 0x4193b0/0x4193c0 of componentDefs (Vector at BSS 0x71e064),
  0x4193d0-0x41977c team/hostility helpers (PlayerManager.h:469 already calls 0x419694/0x4196bc "the file before this one").
  So 0x41922c-0x419840 is ONE OTHER FILE (a "ComponentDefinition + hostility" file, name unknown), not part of DatPlugin.
- DatPlugin file code: ctor 0x40fe24, echo 0x40fe7c, init 0x40ff00, 0x4108a0, consoleCallback 0x41092c, ~DatPlugin 0x4188d4,
  ~VehicleDefinition 0x418b7c, TD blocks (data in _TEXT) 0x418c84/0x418cf4/0x418da4, Vector<T> instances 0x418dfc-0x418f30 (two element
  types: dtor/ctor/setSize each), Flyer/Tank/HercDefinition dtors 0x418fc8/0x418ff0/0x419018, TD block 0x419154-0x4191fc (incl. the DatPlugin
  TD 0x4191a8), startFrame 0x4191fc (4 B), endFrame 0x419200 (44 B; both inline from SimConsolePlugin, emitted with the vtable).
- Data: 0x6b5940 singleton pointer (ctor), ".dtb .dtf .sae" 0x6b5944, echo formats 0x6b5953, init names 0x6b597a-0x6b5f21,
  consoleCallback literals after that, vtables 0x6b7000-0x6b7040.
- 0x4108a0 is a projectile-definition find-or-create (list 0x71e58c = projDefs, lookup 0x4487dc = Projectile::findDef): not a vehicle function.

## Functions
| addr | name (guess) | size | verdict |
|---|---|---|---|
| 0x40fe24 | DatPlugin::DatPlugin | 88 | NOT WORKED (emits the vtable, C30; esMain_p.h's stand-in must agree: RTTI size 0x54) |
| 0x40fe7c | DatPlugin::echoCall (0.3, twin CSDispatch::echoCall) | 132 | EXACT (DatPlugin_p1.cpp) |
| 0x40ff00 | DatPlugin::init | 2464 | EXACT (117 addCommand calls, ids = case numbers) |
| 0x4108a0 | findOrNewProjDef (0.3) | 138 | EXACT with a header change (below); DatPlugin_p1b.cpp, kept out of the swap |
| 0x41092c | consoleCallback | 32680 | left out as ordered |
| 0x4188d4 | ~DatPlugin | 680 | NOT WORKED: needs the global lists, which other files define `static` (see blockers) |
| 0x418b7c.. 0x419200 | VehicleDefinition/Flyer/Tank/Herc dtors, TD blocks, Vector<T> instances, startFrame/endFrame | | NOT WORKED |

## Blockers
1. **RESOLVED by the lead 2026-11-29 (delinker: keep references a part has no room for go to the next delinked part; DatPlugin_p1 swapped, ALL CHECKS PASSED).** Was: **Swapping DatPlugin_p1 (line `recon/program/code/DatPlugin_p1.cpp 40fe7c 6b5944`) fails the gate**: `M4+: ILINK32 DROPPED 2 listed
   object(s): s42.obj (hs40fab0::HsProbe154::value()), s44.obj (hs40fd30::HsProbe154::value())`, text shift -268 at 0x40fe24 (relink_triage:
   span 0x40eec8-0x40fe24). Trap 17 (unreferenced object left out): the part starts after the constructor, so the delinked fragment
   0x40fe24-0x40fe7c (the 88 B ctor, nothing references it from swapped code) and/or the chain reference that kept the two helper-set objects
   no longer works. Baseline (tools/swaps.txt copy) passes ALL CHECKS in the same folder, so the line is the cause. Needs the toolchain
   (delink_retail.py chain reference for a ctor-only fragment) or the constructor in the part. The code of p1 is EXACT: echo and init.
2. **Header change (headers teammate was not reachable)**: recon/include/projectile_p.h `class ProjDef` must be 0x164 B (now ends 0x144: add
   `char pad144[0x164-0x144]`), have ints `i50, i54, i58` at +0x50/+0x54/+0x58 (split pad04[0x5c-4]) and a constructor `ProjDef() {}` (retail
   tests operator new's result before the memset: a class with a constructor; with the header change DatPlugin_p1b.cpp's findOrNewProjDef is
   100% / identical after normalisation, measured with a scratch copy of the header). Then DatPlugin_p1b.cpp goes into the swap as part
   `recon/program/code/DatPlugin_p1b.cpp 4108a0` (data none; check the end of p1's mid-dword data first).
3. ~DatPlugin 0x4188d4 clears about 18 global lists (0x71f860 vehicle defs, 0x7208c0 weapons, 0x71e58c projDefs, 0x71e4c4 turrets, 0x71e064
   componentDefs, 0x71f434/44/54 shield, 0x71d410, 0x71e034, 0x71d3f0, 0x74bc4c, 0x74b830, 0x74b840, 0x71e054, 0x71e044, 0x71d81c, 0x71dc28,
   0x71d3e0): several are `static VectorPtr<...>` in other recon files (vehsys40da9c, vehsys40e1bc, filec40eec8b, engine_p1, cloak_p2, ecm_p2,
   thermalDiffuser_p2, shieldState_p11): an extern from this file cannot link to a static. They need to be made external (headers/lead).

## Compiler notes
- `new T` for a class with a constructor (even `T() {}`) tests the result before the this-fix (`test eax; je; mov edx,ebx; jmp; mov edx,ebx;
  mov ebx,edx`) and a following `memset(p,0,sizeof)` comes after it; without a constructor the test is absent and the size is whatever the
  header says (0x144 vs 0x164 was the only other difference).
- Console printf through the global `Console` (0x6fb57c) matches the twin's shape in a DatPlugin member.

## New function starts: none. Files written
recon/include/DatPlugin_p.h (class DatPlugin, layout from the ctor: +0x0c curWeapon .. +0x48; names guesses 0.3 from the first writes in consoleCallback),
recon/program/code/DatPlugin_p1.cpp (echo, init), DatPlugin_p1b.cpp (0x4108a0, waits for the header change), work/datplugin/swaps_a.txt (baseline + the failing p1 line).
`work/datplugin/swaps.txt` = baseline (no passing new line).

## Lab proposals
none

```records
class_run
  file: DatPlugin
  retail_range: 0x40fe24-0x41922c
  runs: 1
  written: 3
  exact_swapped: 2
  exact_waiting: 1
  functional: 0
  diff: 0
  left: 52
  report: recon/notes/reports/datplugin_2026-11-29.md
blocker
  file: recon/program/code/DatPlugin_p1b.cpp
  exact_bytes_waiting: 140
  blocker_addr: 0x4108a0
  blocker: header change for the headers owner: recon/include/projectile_p.h ProjDef to 0x164 B with ints i50/i54/i58 at +0x50/+0x54/+0x58 and a constructor ProjDef() {}
  what_differs: allocation size 0x144 vs 0x164 and the missing test of operator new's result (no ctor); exact with a scratch copy of the header
  rounds_spent: 1 (measured with the header change)
  source: recon/notes/reports/datplugin_2026-11-29.md
blocker
  file: recon/program/code/DatPlugin_p2.cpp (not written)
  exact_bytes_waiting: 0
  blocker_addr: 0x4188d4
  blocker: ~DatPlugin clears about 18 global lists, several declared static VectorPtr in swapped recon files (vehsys40da9c, vehsys40e1bc, filec40eec8b, engine_p1, cloak_p2, ecm_p2, thermalDiffuser_p2, shieldState_p11): they must become external (headers/lead) before it can link
  what_differs: not written
  rounds_spent: 0
  source: recon/notes/reports/datplugin_2026-11-29.md
log
  session: datplugin 2026-11-29
  text: file bounds 0x40fe24-0x41922c (0x41922c-0x419840 is a different file: component-type table, hostility helpers); echo, init, 0x4108a0 exact
```
