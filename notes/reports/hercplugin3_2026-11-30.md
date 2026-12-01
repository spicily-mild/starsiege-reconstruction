# hercplugin3 run 2026-11-30 (HercPlugin::consoleCallback, retail 0x4a5268-0x4a8eb0, 15,432 B)

Outcome: ALL 31 REMAINING CASES WRITTEN, function compiles (13,400 B against 15,432 B retail; funcdiff similarity 56.0%), NOT matched, no swap.
Draft: `recon/program/code/hercPlugin_p3.cpp` (the only recon file edited; hercPlugin_p.h, p1, p2, swaps untouched). Helper scripts under
`recon/program/tools_hercplugin3/`: `strs.py LO HI` (strings and call targets of a retail range, newlines allowed: 0x6c8dea etc), `printfalign.py`
(n-th call of a callee, compiled vs retail; objdis.py prints only the first 58 lines of this function, so it printed nothing useful), `ghidra.txt`, `full.dis`
(retdis of the whole function), `strs.txt`.

## Cases written (retail address order; strings read from the disassembly, not the Ghidra text, which drops every printf argument)
| case | name (retail text) | notes |
|---|---|---|
| 0x15 | setShapeVisibility id t/f | +0x362 byte, setMaskBits(0x80); needs a polymorphic StaticShape: vehicle_p.h has only a non-polymorphic view, so `StaticShapeCast` stand-in (desc. unmapped) |
| 0x2e | orbitPlayer(dist, az, inc) | restoreTarget 0x404cc0 (simCameraOrbit.h), tmatHeading; retail has NO break: runs on into 0x1c (shown by `mov eax,[ebp+0xc]` right after the evaluate) |
| 0x1e / 0x1f | componentIsInPlanetInventory / weaponIsInPlanetInventory | Inventory.b[] (+0x410) and a[] (+0x10) of SaveGame.h; 0x1f reuses the componentIsInPlanetInventory usage and bad-id texts (retail bug, strings checked) |
| 0x28 | FreeLookCamera (startMode1) | server -> "only on client" |
| 0x2b | clear mode; NO break, falls into 0x29/0x2a (Ghidra shows it; written so) | |
| 0x29 / 0x2a | TargetPrimaryCamera (startMode2/3) | |
| 0x2c / 0x2d | FlybyCamera (startMode4/5) | |
| 0x30 | forceScope(%%object, [%timeoutTime]) | object 0x289 addSquadMember 0x40c798, cast SimNetObject (retail descriptor 0x40770c) |
| 0x20 | setVehicleRadarVisible | cast SimNetObject; flags +0x48 & 0x200, +0x5d4 bit 2 |
| 0x21-0x27 | setCombatCamera, setDominantCamera, setFlybyCamera, setTowerCamera, setPlayerCamera, setOrbitCamera, cameraLockFocus | SimCameraEasyEvent modes 1,2,4,5,6 posted by `postCameraEasyEvent` (0x4a8eb0, hercPlugin_p2.cpp); 0x26 builds a SimCameraOrbitEvent inline; 0x27 posts an event of type 0x475 (vtable 0x6bb210) to every PlayerManager client (+0x468 vector) |
| 0x32 | dumpDamage(%%vehicle) | Damage::dump 0x463648 on obj+0x234 |
| 0x31 | getTargetId(%%vehicle) | |
| 0x33 | getTerrainHeight(x, y) | SimTerrain::getSurfaceInfo, info.position.z; sprintf "-999" first |
| 0x34 | (no text) | findGhostPlayer(client manager), SimActionEvent action 0x7a18e, Vehicle::baseActionEvent 0x46b6f8 |
| 0x36 | cloneVehicle(%%id) | fileStore / fileLoad of "temp\\temp.veh", cast Persistent::Base -> Vehicle (descriptor 0x404030 source), WeaponList copy + setSelection, addObject |
| 0x35 | dataDump([fileName]) | FileWStream; three global vectors 0x71f860, 0x7208c0, 0x71e064 written as "v.%d\t%s\t%d\r\n", "w..", "c.."; "%s: %d lines" |
| 0x37 | localNavIgnoreObject | 0x42d880 |
| 0x3a | getVehicleTechBase | +0x204 -> +8: 1 C, 2 H, 4 M, 7 A, else O |
| 0x38 | localNavIgnoreEverything | two findObject calls (retail), +0x2f4 byte at +8 |
| 0x3b | violate(%vehicle) | server check inverted vs Ghidra (je = server: continue); retail calls `Vehicle::clearAmmo` with `this` only |
Case ids to names (the texts above) are retail strings = verified names; the c++ names are mine (guesses 0.2-0.4).

## Facts
- Server-check shape in 0x21-0x27, 0x3b: `je` when getManager(1)==manager continues, the printf is the ELSE ("... only on server"). 0x28-0x2d are the opposite ("only on client").
- Console: cases 0x1c and later print through the global `Console` (mov ecx,[0x6fb57c]); 0x15 and 0x2e through this->console (+8).
- 0x31's flags test: `mov [ebp-0x2f0],eax / test dh,2` (one temp: a flags read), 0x32 the same.
- Retail 0x3b/0x38: two findObject calls (an uncast object kept, then the cast temp), first one passed on (clearAmmo this / 0x42d880).
- The retail frame `-0x85c`: the `fmul qword; fstp qword [ebp-0x85c]` temp of 0x2e (double * constant stored then added) is the bottom of the frame.
- Constants: 0x4a8ea0 float 0.0, 0x4a8ea4 double pi/180 (0.017453292519943295), 0x4a8eac float 0.25 (read from the bytes).

## Comparison (little, as briefed)
`funcdiff --slots`: frame `add esp,-0x6c4` (compiled) against `-0x85c`; this in esi (retail ebx); the two manager locals spill to the stack in retail ([ebp-0xc]/[ebp-0x10]).
funcdiff aligns only the first ~0x400 bytes: from compiled offset 0x409 against retail 0x92e the alignment drifts (the earlier run's cases 0x18/0x17 are ~1.3 KB
shorter than retail: that is where most of the 2,032 B deficit sits; mine are about 0.5-0.8 KB short, spread over the camera cases whose float arguments retail
moves through stack temps). XT checks: `Vehicle` where retail has `Turret` at +0x3e3 (the earlier run's 0x17: its stub Turret is only used in some casts), and
one at +0x13af (alignment drift, retail side is a string). XT-MISMATCH for 0x30 was fixed (SimNetObject). New XT names unmapped: StaticShapeCast, PlayerManager (local), CameraLockEvent.
Next step: write the remaining 0x18/0x17 body differences from `full.dis` (rows 140-1200), then compare case by case using the callee/printf sequence.

## Stand-ins and header requests (shared headers untouched)
1. vehicle_p.h `StaticShape` is a non-polymorphic view; a polymorphic StaticShape (staticShape_p.h) cannot be included with vehicle_p.h: local `StaticShapeCast` (0x362 visible byte).
2. `Damage` view in vehicle_p.h lacks `dump(CMDConsole *, SimManager *)` (0x463648, esDamage.h): local `DamageDump` (wrong mangled name until the header has it).
3. `Vehicle::clearAmmo(int,int)` in vehicle_p.h: retail calls it with `this` only; the draft passes (0,0) and so emits two extra register loads (UNRESOLVED-AFTER-SWAP risk: none, same name).
4. Local PlayerManager (+0x468 clients vector), PlayerRep, CameraLockEvent (type 0x475, vtable 0x6bb210, bool +0x20; the same event is built at 0x45b3d5 in the action coordinator), Object289, DumpRowA/B/C (+ 3 `extern Vector<...*>` of retail 0x71f860/0x7208c0/0x71e064): all GUESS 0.1-0.3, to be replaced when the real classes can be included together.
5. UNRESOLVED-AFTER-SWAP callers: none (no swap); names by address as in the previous report (parseOrder, parseTurretOrder, sub_46cdc0, sub_47170c, sub_42d880 are free functions here).

## Not reached / open
All 31 cases are written. Open: the earlier run's 0x19/0x18/0x17 (~1.3 KB short), prologue register allocation, the per-case float temporaries in 0x21-0x24 and 0x2c, 0x35's temporaries (retail copies the loop index into three locals: inline `Vector::operator[](int)` by value; the draft uses the real Vector, which may differ), 0x36's argument details (0x46b6f8 / 0x47a090 / 0x496284 arguments checked only against Ghidra).

## Lab proposals
none

```records
class_run
  file: hercPlugin
  retail_range: 0x4a5268-0x4a8eb0
  runs: 3
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 0
  report: recon/notes/reports/hercplugin3_2026-11-30.md
workaround
  kind: stand-in
  files: recon/program/code/hercPlugin_p3.cpp
  what: local StaticShapeCast, DamageDump, PlayerManager/PlayerRep, CameraLockEvent, Object289 and DumpRowA/B/C stand-ins, because vehicle_p.h cannot be included with the real classes
  what_it_may_mean: the shared Vehicle header views are non-polymorphic; the 1999 file included the real class headers
  evidence: Multiple declaration StaticShape (vehicle_p.h line 615); Damage view without dump; funcdiff XT names unmapped
  resolution: header owner: polymorphic StaticShape, Damage::dump in the Damage view, PlayerManager and a camera-lock event in one shared place
log
  session: hercplugin3
  text: consoleCallback all 47 cases written (31 new), compiles 13,400 of 15,432 B, 56% funcdiff, not matched; report hercplugin3_2026-11-30.md
```

## Round 3 (lead, 131st session, 2026-11-30): cases 0x17 setTurretOwner / 0x18 setHercOwner
Retail form read from 0x4a5aeb (0x17) and 0x4a554e (0x18): (a) an inline two-word set iterator {set, ptr} whose `*i` re-tests the end
(`ptr == set->end() ? 0 : *ptr`) at every use; written as `struct SetIter` (GUESS 0.3, no such class in recon/Tribes/forks/debug build);
(b) the flag is `argc == 4` (sete, 0x4a55db/0x4a5b9c), every test positive-first (slaveSet, ownerSet, owner, flag). Case 0x18: flag ->
removeIgnoredId. Case 0x17: flag -> 0x446ee4 (our `addOwnerId`), else 0x446ff8 (`removeOwnerId`), no owner -> 0x446ee4(0): the two Turret
names (GUESS 0.3) look swapped; calls kept by address, names left for the Turret run.
Result (try_func strict, whole function): 25.7% -> 49.8%; switch_cases --frame --regs: case 23 21.0% -> 81.5% (1621 of 1780 B), case 24
21.0% -> 79.8% (1229 of 1437 B); EXACT cases 3 -> 4 of 44. Remaining first hunk of case 24 (`switch_cases.py ... --case 24`): a zeroed
local (`xor; mov [ebp-F]`) placed before rather than after the first dynamic_cast pair, then the outer loop's end test retail keeps
in a stack temp (`&set->objectList` stored) where ours does not. Stop rule: this was round 3; one more round on these hunks at most.
