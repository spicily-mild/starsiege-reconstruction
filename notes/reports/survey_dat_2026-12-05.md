# Survey DatPlugin and vehicle definition classes, 0x41092c-0x4191fc (174th session)

Measured: DatPlugin_cc.cpp strict try_func DIFF 74.6%, -S DIFF 98.1% (compiled 32788 B vs retail 32680 B). score.sh --all (run once): 98 cases, EXACT 66, open 32 (11079 of 32077 B in exact cases, 34.5%).

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x41092c | 32680 | DatPlugin::consoleCallback | draft_diff | 74.6 | 98.1 | program/code/DatPlugin_cc.cpp (+datCC/*.inc) | all 98 cases written, 66 exact in context, 32 open; whole-function only; frame 0x6c4 vs retail 0x6a0 |
| 0x418c7c | 8 | (data/pad after DatPlugin_p2) | unwritten | | | | communal piece, blocker row in blockers.csv |
| 0x418c84 | 112 | type descriptor VehicleDefinition | not_code | | | | RTTI communal (datplugin2 report) |
| 0x418cf4 | 176 | type descriptors Herc + Tank | not_code | | | | RTTI, retail pushes 0x418cf4 from the Herc inline ctor |
| 0x418da4 | 88 | type descriptor FlyerDefinition | not_code | | | | RTTI |
| 0x418dfc | 48 | Vector<HardPointDefinition> dtor | unwritten | | | | communal, emitted only by code outside the part |
| 0x418e2c | 28 | Vector<HardPointDefinition> ctor | unwritten | | | | the text scan hit 017_newTurret.inc: wrong, no body |
| 0x418e48 | 156 | Vector<HardPointDefinition> setSize | unwritten | | | | communal |
| 0x418ee4 | 48 | Vector<MountPointDefinition> dtor | unwritten | | | | communal |
| 0x418f14 | 28 | Vector<MountPointDefinition> ctor | unwritten | | | | communal |
| 0x418f30 | 152 | Vector<MountPointDefinition> setSize | unwritten | | | | communal |
| 0x418fc8 | 40 | FlyerDefinition derived dtor | unwritten | | | | compiler-generated, no vptr store |
| 0x418ff0 | 40 | TankDefinition derived dtor | unwritten | | | | same |
| 0x419018 | 484 | HercDefinition derived dtor | unwritten | | | | listed 484 B by the status table; likely includes the start/endFrame inline up to 0x41922c |

Hole 0x4188d4-0x418c7c is swapped (DatPlugin_p2, 936 B), not counted.

Open cases of consoleCallback (score.sh, 32): newHerc 85.6, hercRot SIZE=, hercAnim SIZE=, newTank 87.0, TankRot SIZE=, newDrone 93.6, newFlyer 93.9, FlyerPos 96.0, FlyerRot SIZE=, newTurret SIZE=, turretBase 98.8, newHardPoint SIZE=, newMountPoint 67.2, newHardPointExt SIZE=, newConfiguration 86.6, newWeapon 80.7, weaponMuzzle 96.7, weaponGeneral 85.2, weaponShot 97.1, newMissile 91.9, newBullet 95.1, newEnergy SIZE=, newBeam 95.7, newMine 94.6, newBomb 89.0, sensorMode 93.1, newReactor SIZE=, newFormation 94.1, inventoryVehicleAdjust 95.9, allowVehicle 84.1, allowComponent SIZE= (42.6 equal instr, jump-table data), allowWeapon SIZE= (40.0).
What they share: (a) the four vehicle cases (newHerc/Tank/Drone/Flyer): retail inline VehicleDefinition ctor stores the base vtable, four Vector(5), flag bytes, then the derived vtable; ours orders the stores differently (+12..36 B each). (b) SIZE= cases (same size, registers or literals differ): register ranking (C25/C135 style) and spill slots. (c) frame +36 B: spill slots of newFormation (block temporaries) and allowVehicle (3 evaluations, inline operator[] arg spill). (d) allowComponent/allowWeapon differ only in the equal-instruction ratio, remaining hunks are jump-table data.
UNMAPPED xt warning: $xt$15HercDefinitionD vs retail 0x418cf4 (the stand-in class HercDefinitionD has no mapped type descriptor name).

## Next units
1. consoleCallback model of the inline VehicleDefinition ctor and spill-slot order (newHerc/Tank/Drone/Flyer, newFormation, allowVehicle), 32680 B, model_first: the whole function counts only when every case and the frame match; the shared cause (a) fixes four cases plus feeds the frame.
2. consoleCallback remaining SIZE= cases by register-ranking spelling rounds, kind spelling_round, bytes of those cases 6568 B (hercRot, hercAnim, TankRot, FlyerRot, newTurret, newHardPoint, newHardPointExt, newEnergy, newReactor, allow*).
3. Communals 0x418c7c-0x4191fc (1408 B), kind whole_only: Vector<T> instances, TDs and derived dtors are emitted only when consoleCallback and the ctor are in the same TU; not writable alone (blockers.csv row 77).

## Stale records
- tables/class_runs.csv row 318 (66 of 98 EXACT, 32 DIFF): confirmed by this run; row says "frame +16 shift", datcc_2026-12-04 says frame 0x6c4 vs 0x6a0 (+36 B): the later report is current.
- tables/blockers.csv row 77: still valid (communals); the text scan in open_functions.py assigns 0x418e2c to 017_newTurret.inc and 0x418da4/0x418dfc to standins/headers: no body, wrong.
- docs/STATUS cheap item "DatPlugin switch_cases.py --frame --regs": already done, score.sh runs it (datCC/README).

## Not covered
The 0x419018 size of 484 B is the status table figure; the boundary with the inline start/endFrame up to 0x41922c was not checked. No other function was left unchecked.
