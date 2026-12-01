# hercplugin2 run 2026-11-30 (HercPlugin::consoleCallback, retail 0x4a5268-0x4a8eb0, 15,432 B)

Outcome: PARTIAL DRAFT, no swap. Draft `recon/program/code/hercPlugin_p3.cpp` (compiles; 4,994 B compiled against 15,432 B retail, 24.6% by port_file; frame
`add esp,-0x110` vs retail `-0x85c` because most cases are missing). `recon/include/hercPlugin_p.h` extended (return buffer). p1/p2/swaps untouched.

## Facts found (retail evidence)
- Calling convention: eax this, edx CMDConsole*, ecx id, argc then argv on the stack (retail [ebp+0xc] = argc, [ebp+8] = argv). The prologue: client manager
  = SimGame::getManager(2), server manager = getManager(1) (SimGame::SERVER = 1, CLIENT = 2); `findObject("MissionEditor")` on the client manager, and when found a
  dead dynamic_cast to MissionEditor (descriptor 0x4a8fb4, inside this file: RTTI MissionEditor 2512 B, base SimTreeView). Jump table 0x4a52ec (0x34 entries).
- Source (address) order of the cases, NOT id order: 0x19 0x18 0x17 0x10 0x11 8 0xa 9 0xe 0x14 0x16 0x12 0x13 0x15 0x2e 0x1c 0x1d 0x1a 0x1b 0x1e 0x1f 0x28 0x2b
  0x29/2a 0x2c/2d 0x30 0x20 0x21 0x22 0x23 0x24 0x25 0x26 0x27 0x32 0x31 0x33 0x34 0x36 0x35 0x37 0x3a 0x38 0x3b; 0xb 0xc 0xd 0xf 0x2f 0x39 = default (return 0 at 0x4a8e92).
  The brief's Ghidra puts 0x20 with 0x1c; the table says 0x20 -> 0x4a770b (setVehicleRadarVisible).
- Which console prints: cases 0x19-0x17 and 0x14-0x13 use this->console (+8, `console->printf`); 0x10, 0x11, 8, 0xa, 9, 0xe use the parameter (`ebp-4`);
  from 0x1c on (checked 0x1c-0x1b) the GLOBAL (`mov ecx,[0x6fb57c]`, `Console->printf`). Probably the cases of three authors/periods.
- The order cases (0x10, 0x11) call `HercPlugin::parseOrder` 0x4a9c2c (fastcall con, argc, argv, push 0) or `HercPlugin::parseTurretOrder` 0x446a84 when the object is a Turret.
  The "too few arguments" line is `con->printf(avar(text))` (avar of the text, then printf of the result).
- The return buffer is this+0x24 (0x80 B to the 0xa4 end): case 0x12 strcpy of the name tag (or "none"), 0x13 `sprintf(buf,"%f", def->massLimit5c - veh->mass414)`,
  0x1c/0x1d/0x1a/0x1b `sprintf(buf,"%d", ...)`.
- drop (case 9): the event is a VehicleCreateRequestEvent (type 0x44c, ctor inline), address.set(0x273), posted to this->manager; redrop (0xa) sets Vehicle +0x42c = -2 and calls 0x46cdc0.
- Case 8 toggles a bool at 0x6c7d70 (before this file's data at 0x6c7d80, so a byte of the previous file's data!) and evaluates "SimShape::toggleBoundingBox();".
- 0x17/0x18 (setTurretOwner/setHercOwner): argc>=3; slave = findObject(argv[1]) on the server manager, cast to SimSet and Vehicle (Turret for 0x17); owner =
  argv[2] unless stricmp(argv[2],"0")==0; mode add = (argc != 4); all four set/single combinations inline-iterate SimSet (vector at +0x4c count/+0x58 data) and call
  addIgnoredId/removeIgnoredId (0x18; 0x479edc/0x479ff0) or 0x446ee4/0x446ff8 (0x17). The 0x17 slave class is Turret (descriptor 0x4472f8).
- Cast descriptors in this function: SimSet 0x4024d0, Vehicle 0x40764c, Turret 0x4472f8, StaticShape 0x447380 (case 0x15 area), SimNetObject 0x40770c,
  PlayerManager 0x425458 (a cast at 0x4a8245), Persistent::Base 0x404030 (one at 0x4a874c), MissionEditor 0x4a8fb4.

## Functions (cases) status
| case | retail start | status |
|---|---|---|
| prologue | 0x4a5268 | written; dead MissionEditor cast uses a stub class (header request) |
| 0x19 setPilotId | 0x4a53bc | written, not matched (SimSetIterator `*itr` now taken into a local first, as retail does; not yet confirmed) |
| 0x18 setHercOwner | 0x4a554e | written, not matched |
| 0x17 setTurretOwner | 0x4a5aeb | written (copy of 0x18 with Turret); Turret is a STUB in the draft |
| 0x10 order, 0x11 orderSquadMate | 0x4a61df, 0x4a6299 | written |
| 8 CollisionDetail, 0xa redrop, 9 drop, 0xe fov | 0x4a6353.. | written (0xe: compare constant 0x4a8ea0 assumed 0.0f, not checked; 0xe's call 0x47170c arg is a raw +0x58 read) |
| 0x14, 0x16, 0x12, 0x13 | 0x4a6643.. | written |
| 0x1c 0x1d 0x1a 0x1b | 0x4a6cf8.. | written from Ghidra (0x1b/0x1d: Ghidra shows a third argument to the callee, not used here) |
| NOT WORKED | | 0x15, 0x2e, 0x1e, 0x1f, 0x28, 0x2b, 0x29/2a, 0x2c/2d, 0x30, 0x20-0x27 (camera/radar commands), 0x32, 0x31, 0x33, 0x34, 0x36, 0x35, 0x37, 0x3a, 0x38, 0x3b |
No function reached EXACT; no per-case first-difference could be read because the frame (stack layout) differs until every case exists (funcdiff aligns on the whole function).

## Blockers for the whole function / header requests
1. `vehicle_p.h` and `turret_p.h`/`Weapon.h`/`PlayerManager.h` cannot be included together (Weapon, Vehicle, WeaponGroup... declared twice). consoleCallback needs the real
   Vehicle, Turret, StaticShape (case 0x15 reads +0x362, `queryOk2` of staticShape_p.h) and VehicleCreateRequestEvent. The draft uses stub Turret / MissionEditor
   / a local VehicleCreateRequestEvent copy. A shared Vehicle declaration is needed for the whole-file merge.
2. Names called by address, declared in the draft as free functions (UNRESOLVED-AFTER-SWAP risk once a swap exists): parseOrder 0x4a9c2c, parseTurretOrder 0x446a84, sub_46cdc0,
   sub_47170c, Turret::addOwnerId 0x446ee4 / removeOwnerId 0x446ff8 (retail names unknown). parseOrder lies after this file (0x4a9c2c), so HercPlugin::parseOrder is another TU.
3. 0x6c7d70 (case 8's flag) is before this file's literals: a one-byte static of the preceding file (`g_boundingBoxOn` in the draft, in .bss/.data of p3 until placed).
4. The jump table at 0x4a52ec is read as data inside _TEXT (a 52-entry switch table): the compile must place it identically (it is in the function in retail).

## Lab proposals
none

## Next step for a fresh agent
Finish the cases in the order above (Ghidra text lines 1299-2316 of work/briefs/HercPlugin.md; printf strings and which console each uses: `retdis` of the case, see the list in
this report's facts), then compare the whole function. Expect register-allocation differences from the very large frame (retail keeps every local on the stack: ebx/esi/edi
only for `this`, argv and a counter); read `funcdiff --slots` first.

```records
class_run
  file: hercPlugin
  retail_range: 0x4a5268-0x4a8eb0
  runs: 2
  written: 3
  exact_swapped: 3
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 0
  report: recon/notes/reports/hercplugin2_2026-11-30.md
workaround
  kind: stand-in
  files: recon/program/code/hercPlugin_p3.cpp
  what: stub classes Turret and MissionEditor and a local VehicleCreateRequestEvent copy, because vehicle_p.h cannot be included together with Weapon.h/turret_p.h/PlayerManager.h
  what_it_may_mean: the shared Vehicle/Weapon declarations are two incompatible versions; the real 1999 file included one set
  evidence: Multiple declaration errors for Weapon, WeaponData, Vehicle, WeaponList (compile log work/hercplugin2/hercPlugin_p3.log)
  resolution: one shared Vehicle/Weapon header (headers owner)
log
  session: hercplugin2
  text: consoleCallback draft 16 of 47 cases, compiles, not matched; case order and console variants found; report hercplugin2_2026-11-30.md
```
