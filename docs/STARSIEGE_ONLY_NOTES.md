# Starsiege-only code — first reverse-engineering notes

Source of every fact here: the patched `Starsiege_1004.exe` (RTTI, vtables, string
references, console registrations) and the IDA function list. These are reconstructions of
structure and naming, **not recovered source**. "Starsiege-only" means *not declared in the
TribesRebirth tree at commit 1105fd0*. That tree also lacks Tribes' own gameplay classes
(Player, Turret, Projectile), so some of these classes may be shared Darkstar code that was
never published.

Machine-readable versions: `starsiege_only_classes.csv`, `rtti_classes.csv`,
`console_commands.csv`, `function_names_master.csv`.

## Class families (307 classes not in the Tribes tree)

| family | count | examples |
|---|---|---|
| GUI controls | 94 | `SimGui::GuiVehicleView`, `GuiVehIcon`, `GuiServerList`, IRC controls, `SmackerCtrl` |
| other game systems | 56 | `EarthSiegeGame`, `PlayerManager`, `ESBasePlugin`, `DatPlugin`, `Footprints`, `Snowfall`, `DustManager`, `SaveGame::Inventory` |
| network / sim events | 39 | `VehicleCreateRequestEvent`, `PlayerSelectVehicleEvent`, `WeaponArrayMountEvent`, `DamageChangedEvent`, `ScanEvent`, `DropPodParamEvent` |
| HUD | 36 | `HudMtrRadar`, `HudMtrShields`, `HudMtrAimReticle`, `HudMtrWeapDisplay`, `HudMtrDamage`, `HudMapView` |
| vehicles and combat | 29 | `Vehicle`, `Herc`, `Tank`, `Flyer`, `Weapon`, `WeaponArray`, `Reactor`, `Sensor`, `Damage`, `Projectile`, `Turret`, `DropPod`, `Navigation`, `ESBeam` |
| shell screens (delegates) | 25 | `VehLabDelegate`, `VehDepotDelegate`, `ScrambleDelegate`, `DebriefDelegate`, `TrainingDelegate` |
| component definitions | 20 | `ArmorDefinition`, `EngineDefinition`, `ShieldDefinition`, `ReactorDefinition`, `SensorDefinition`, `CloakDefinition` |
| cameras | 8 | `SimCameraOrbit`, `SimCameraEasy`, `SimCameraSpline`, `SimCameraWaypoint` |

## Vehicle hierarchy (from RTTI; sizes are `sizeof` in bytes)

```
SimObject (76) > SimNetObject (104) > SimContainer (148) > SimMovement (508)
  └─ Vehicle (2,864)          vtable 0x6E9C78, 77 slots
       ├─ Herc  (3,360)       vtable 0x6EB4C4, code ≈ 0x49E77C–0x4A85C0
       ├─ Tank  (3,312)       vtable 0x6DC864, code ≈ 0x43075C–0x439608
       └─ Flyer (3,920)       vtable 0x6DCBBC, code ≈ 0x439B40–0x445038
SimMovement > Projectile (1,160)
SimObject > Weapon (608);  SimSet > WeaponArray (268)
StaticShape > Turret (4,160)
SimNetObject > DropPod (308)
Vehicle::Order > OrderAttack / OrderRetreat / OrderFormation / OrderGuard
MountableDefinition (188) > Armor/Booster/Computer/Capacitor/ECM/ThermalDiffuser/
    RepairMod/Cloak/Engine/Shield/ShieldAmplifier/ShieldModulator/Battery/Reactor/Sensor Definition
VehicleDefinition (392) > HercDefinition (424) / TankDefinition (424) / FlyerDefinition (580)
```
`Vehicle` code spans roughly 0x4333E8–0x48511C (own vtable functions plus ctor/dtor). `Reactor`
(60) and `Sensor` (68) have RTTI but no vtable: they are plain members or helper structs of `Vehicle`.

### Vehicle vtable
- Slots 0–54 follow the Darkstar `SimMovement` layout. `Vehicle` overrides read (0), write (1),
  the destructor (7), processEvent (8), processQuery (9), inspectRead (11), inspectWrite (12)
  and onAdd (13). The list calls slot 13 `SimObject_assignToMissionCleanup`, a user name that
  fits what Vehicle's onAdd does.
- Slots 14–27 override SimMovement/SimContainer virtuals whose base names are not known yet.
- **Slots 55–76 are 22 virtuals introduced by Vehicle.** Herc, Tank and Flyer override most
  of them, so naming them once names all three subclasses. Several slots point to tiny stubs
  that IDA mislabelled as `___CRTL_DLL_Lock_*`/`Unlock_*`/`nullsub_*`. These are likely empty
  default implementations, not runtime-library code.

## Scripting API (console command registrations)

Registration pattern: `mov edx, <id>; mov ecx, "<name>"; call 0x5E6DB8` inside each plugin's
`init` (vtable slot 3). That gives 652 commands. The Starsiege-specific plugins:

- **ESBasePlugin::init** (`sub_4B2A9C`, 171 commands): server and game control. Examples:
  `initializeServer`, `damageObject`, `damageArea`, `healObject`, `reloadObject`, `dropPod`,
  `setTeam`, `setHostile`, `objectsWithinRadius`, `addSquadOrder`, `setNavMarker`,
  `missionEndConditionMet`, `forceToDebrief`, `playerManager::*`, cdAudio and preLoad commands.
- **DatPlugin::init** (`sub_412054`, 117 commands): the vehicle and component **definition
  language** used by the game's .dat scripts. `newHerc`/`hercBase`/`hercPos`/`hercAnim`/
  `hercFootprint`/`hercAI`, `newTank`…, `newFlyer`/`FlyerExhaust`…, `newDrone`…, `newTurret`,
  `newHardPoint`/`newMountPoint`, `newWeapon`/`weaponInfo1`/`weaponShot`/`weaponAmmo`,
  projectile types (`newBullet`, `newMissile`, `newEnergy`, `newBeam`, `newMine`, `newBomb`),
  and one constructor per component definition class (`newEngine`, `newSensor`/`sensorMode`,
  `newReactor`, `newShield`, `newCloak`, `newArmor`, `newECM`, `newThermal`, `newBattery`, …),
  plus campaign inventory and salvage (`inventory*Set/Adjust`, `addComponentToPlanetSalvage`,
  `allowVehicle`).
- **HercPlugin::init** (`sub_4A8858`, 47 commands): per-vehicle control and cameras. Examples:
  `drop`, `redrop`, `order`, `orderSquadMate`, `cloneVehicle`, `addVehicleMass`,
  `getVehicleMass`, `getWeaponCount`/`getWeaponId`, `getComponentCount`/`getComponentId`,
  `setHercOwner`, `setTurretOwner`, `setPilotId`, camera modes, `dumpDamage`,
  `getVehicleTechBase`, `violate`. The dispatcher is `sub_4A8E04` (string evidence).
- Also: `ChatPlugin` (say, say3D, …), `DatabasePlugin` (dataStore/dataRetrieve/dataRelease),
  `ESFPlugin` (activateObject/deactivateObject), `InputConfig::Plugin` (ic*), `ShellOpenPlugin` (HTMLOpen).

Possible community-patch additions (unconfirmed until diffed against an unpatched exe):
`setWidescreen`, `GoFullWhenBoth640x480`, `FPU_showCW`/`FPU_setCW`, `roundingErrorTest`,
`checkDirectXVersion`, `appendSearchPath`, `isEqualIP`, `ignorePlayer`, `createSSMutex`.

## Definition objects (added after `scripts.vol` was provided)
`DatPlugin` holds the object currently being defined at fixed slots: Herc `[esi+0x18]`,
Tank `[esi+0x1C]`, Flyer `[esi+0x20]`, weapon `[esi+0x0C]`, mountable component `[esi+0x3C]`.
Field offsets, with labels from the game's own script column comments, are in
`definition_layouts.md`. For example, HercDefinition: Identity_Tag `+0x10`, cockpit offset
`+0x3C..0x44`, collision sphere `+0x48..0x54`, Mass `+0x58`, MaxMass `+0x5C`,
Combat_Value `+0x60`, Tech_Level `+0x64`, RCS `+0x68`, speeds `+0x70..0x80`, turn rates
(converted from deg/s) `+0x84..0x8C`, animation thresholds `+0x188..0x194`.
**Drones are TankDefinitions**: the `drone*` commands write the same pointer and offsets as `Tank*`.
All `*Info1`/`*Info2` component commands share one MountableDefinition handler path.

## Game entry
`EarthSiegeGame` (492 bytes, base `SimGame` > `CMDConsole` > `CMDCallback`) sits at the start
of `.text` (0x401968–0x403764). Its strings: `STARSIEGE_LOCK`, the search path
`.;temp;keymaps;vehicles;recordings;multiplayer;savedGames;training`, and `Scripts.vol`.
This is the game's main object (the counterpart of Tribes' FearGame).

## Suggested next steps for this area
1. Decode `HercPlugin`, `ESBasePlugin` and `DatPlugin` consoleCallback switches (id → case
   address). Each case is a named command handler.
2. Use `DatPlugin` handlers to recover the field layout of each `*Definition` class (the
   handler writes parsed arguments into fixed offsets).
3. Name Vehicle slots 55–76 from what Herc/Tank/Flyer overrides do (movement, damage, weapon
   mounting, AI orders), then propagate.
