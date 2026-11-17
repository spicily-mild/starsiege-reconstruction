# Vehicle definition fields in use at run time

Status 2026-11-16. This document maps where the game reads the vehicle-definition fields that the `dat*.cs` commands set (`definition_layouts.md`, `definition_fields.csv`). Names are reconstructions from behaviour, not original identifiers. Component mounting and the engine state are in `COMPONENTS.md`.

## Method
- A vehicle keeps its definition pointer at **vehicle+0x204**, set by `setVehicleType` (Vehicle slot 64).
- `scripts/defn_reads.py <ghidra_export> out` scans the Ghidra export for reads through that pointer. It catches direct reads, `param[0x81]` index reads, and reads through locals assigned from +0x204.
- It labels each offset with the Herc, Tank and Flyer field names from `definition_fields.csv`.
- **Result:** 111 functions and 216 (function, offset) reads, in `definition_reads.csv`. A few hits are false positives where an unrelated object also has a field at +0x204 (e.g. `MEObjectList`, `SimTed`).
- **Limit:** Ghidra loses some x87 float code, so the scan misses some reads. The movement formulas below were read from the disassembly instead.

## New definition fields identified
| offset | set by | meaning |
|---|---|---|
| +0x14 | `hercBase` / `droneBase` / `FlyerBase` (string copy) | a name string from the base command; the shape name is read at +0x19 by `setVehicleType` |
| +0x74 | `hercPos` / `dronePos` | an unlabelled position-movement value; the engine scales it like acceleration (`COMPONENTS.md`) |
| **+0x90, +0xB0, +0xD0, +0xF0** | **`hercAI` / `tankAI` / `FlyerAI`**, args 1–4 | the four AI net files in the order **fire, target part, maneuver, retreat**. The scripts use `hercAI("hercFire.ai","targetPart.ai","hercManeuver.ai","hercRetreat.ai")`, and `tankAI(...)` the same way with the tank files |
| +0x110 | `vehicleArtillery` | artillery flag (`AI_BAYES_NETS.md`) |
| **+0x118** (count), data at +0x124 | **`newMountPoint`** (DatPlugin case 0x31; at most 12) | the **mount-point** vector, 16-byte entries; read by `Vehicle::initHardpoints` (0x479A38) |
| **+0x128** (count), data at +0x134 | **`newHardPoint` / `newHardPointExt`** (cases 0x30 / 0x34) | the **hardpoint** (weapon) vector, 0x5C-byte entries; passed to the weapon array (0x499ED0) by `setVehicleType` |
| +0x180 | built at run time | a per-definition lookup table (shape detail × part), built on first use (0x46B908) and shared by every vehicle of that type |
| +0x19C, +0x1A0 | derived by `hercPos` | minPosVel ÷ maxForPosVel and minPosVel ÷ maxRevPosVel: throttle dead zones (below) |
| +0x8C | derived by `hercRot` / `TankRot` | **stored as maxRVFast − maxRVSlow**, in radians |

All rotation and angle values are converted from degrees to radians on load (× π/180, the double at 0x41AF6C).

### Mount point (16 bytes; `newMountPoint(id, size, node, type...)`)
| +0 | +4 | +8 | +0xC |
|---|---|---|---|
| id | size: S 0, M 1, L 2, anything else (X) 3 | shape node (looked up by name, 0x464F30) | bit mask of the allowed component types (args 4+, names from the table in `COMPONENTS.md`) |

Example: `newMountPoint(0, X, Pelvis, Engine)`.

### Hardpoint (0x5C bytes; `newHardPoint(id, size, side, node, x, y, z, a1, a2, a3, a4)`)
| offset | meaning |
|---|---|
| +0 | id |
| +4 | size: S 0, M 1, L 2, other (X) 3 |
| +8 | side: T 0, B 1, L 2, I 4, anything else (R) 3 |
| +0xC | shape node |
| +0x10 | damage value, default −1.0; set by `hardPointDamage` |
| +0x14 | byte flag, cleared |
| +0x34…+0x3C | mount offset x, y, z |
| +0x40 / +0x48 | args 8 and 10 in radians (two of the four aim limits) |
| +0x4C / +0x54 | args 9 and 11 in radians |
| +0x58 | special id, set by `hardPointSpecial` |

Example: `newHardPoint(0, X, R, RightPod, 2.5, -0.75, 3.70, -25.0, 60.0, -60.0, 40)`. The four angles look like pitch and yaw limits; which pair is which is not confirmed. `hardPointSpecial`/`hardPointDamage` act on the most recent hardpoint (plugin+0x10).

**Every shipped flyer data block calls `flyerAI("")`**, so flyers load no AI nets, and `flyermaneuver.ai` is shipped but never loaded by the stock data. Flyer AI movement goes through `Flyer::updateNavigation` (0x440154) instead (inferred from the scripts plus the loader; not tested in game).

## Herc movement formulas (from the disassembly)
**Turn rate** (`Herc::updateTurnRate`, 0x4A0BE8; `Tank::updateTurnRate` 0x43610C is the same):
```
limit  = (maxRVSlow + |speed| / maxForPosVel * (maxRVFast - maxRVSlow)) * turn_factor
limit  = min(limit, 1.7453 rad/s)                      # hard cap of 100 deg/s
input  = steering input in [-1, 1]                     # 0x49FEB0 on the control at +0x5B0
         + 0.25 * (R - L) while moving                 # L/R = left/right leg condition
turn   = input * (R if input > 0 else L) * limit * stun
if |turn| < minRotVel and speed == 0: turn = 0
```
- The rate runs linearly from `maxRVSlow` at a standstill to `maxRVFast` at full forward speed.
- **turn_factor** (+0x388) is the engine's Accel_Rating ÷ (100 × vehicle mass), computed by `EngineState::recalc` (`COMPONENTS.md`). A stronger engine or a lighter load turns faster, up to the 100°/s cap.
- **L and R are the left and right leg condition** (+0x9AC/+0x9B0). 0x47728C refreshes them each tick from the damage query 0x464F8C on parts 0x41 and 0x42 (confidence 70).
- Because the steering bias is 0.25·(R − L), **a Herc with unequal leg damage drifts to one side while moving**, even with no steering input. Which way it drifts depends on the sign convention of the steering input, which is not checked yet.
- **stun (+0x3A8)** is a multiplier, normally 1.0.
  - `Vehicle::onSimDamageEvent` (0x4749BC) knocks it down when a hit from **projectile 43 (0x2B), the Disrupter's `DIS` energy bolt**, exceeds 25: it multiplies it by 0.2 + 0.3·r (r random in [0, 1)). The damage event's +0x2C field is the projectile id. In `datweapon.cs` the Disrupter (weapon 3) is `weaponEnergy(43, …)`, and `datprojectile.cs` defines `NewEnergy(DIS, 43, …)`. The Disrupter id came from the owner; the code and data confirm it.
  - With a working **field stabilizer** (installed-type mask +0x714 bit 0x20000, and its damage part at +0xB10 not destroyed) the factor is milder: 0.7 + 0.1·r.
  - It recovers at +0.08 per second, or +1.08 per second with a working field stabilizer (0x46C8F0), and is capped at 1.0.
  - It scales turning and speed, so **a Disrupter hit briefly stuns the target vehicle**; a working field stabilizer is the counter.
- AI-driven Hercs take the steering input from the pilot (+4), with the same rate limit.
- Ghost copies on other machines integrate the networked value instead (dead zone ±0.01).

**Speed** (`Herc::updateVelocity`, 0x4A100C):
```
throttle = control input * scale        (1.0 while a booster is engaged: +0xAD8 and +0xAD4)
cmd      = throttle * min(1, (L + R) / 2) * stun
top      = engine top speed * 0.5 * (1 + engine health / engine max health)
top     *= booster factor (0x40F0A8 on +0xAD0) while a booster is engaged
if shut down (+0x9D0)                    -> target 0
elif minPosVel/maxRevPosVel < cmd < minPosVel/maxForPosVel  -> target 0
elif cmd > 0  -> target = max(top * cmd, minPosVel)
else          -> target = clamp(-maxRevPosVel * cmd, -top, -minPosVel)
```
Then the speed approaches the target; it snaps to it when the gap is < 0.1 during the matching gait.

- **The top forward speed comes from the engine.** Engine top speed = min(maxForPosVel, maxForPosVel × Vel_Rating ÷ (100 × mass)) (`COMPONENTS.md`). So `maxForPosVel` is the chassis ceiling, and the engine and load decide how close the Herc gets to it.
- **A destroyed engine halves the top speed**; it does not stop the Herc.
- **Leg damage slows the Herc:** `cmd` is scaled by the average leg condition (capped at 1).
- **Dead zone:** a throttle below minPosVel/maxForPosVel (forward) or minPosVel/maxRevPosVel (reverse) means stop.

## Weapon-specific damage effects (`Vehicle::onSimDamageEvent`, 0x4749BC)
The handler checks the projectile id of the hit (event +0x2C) for two special cases:

| projectile | weapon | effect | counter |
|---|---|---|---|
| 43 (0x2B) `DIS` energy | Disrupter (weapon 3) | if the hit is over 25: stun multiplier × (0.2 + 0.3·r), recovering at 0.08/s | **field stabilizer** (mask 0x20000, part +0xB10): × (0.7 + 0.1·r), recovery 1.08/s |
| 42 (0x2A) `RAD` beam | Radiation Gun (weapon 142, Cybrid; `weaponEnergy(42, …)`) | if the hit lands on the vehicle's first hit-location part (+0x660), damage part 0x43 (kept at +0xB04) by (0.05 + 0.05·r) × hit damage + (0.5 + 0.5·r) × the damage that part took. Then raise flag 4, call 0x470360(7), and for the local player play radio message 0x1E | **life support** (mask 0x200000, part +0xB14) intact: no effect |

Part 0x43 is the **pilot/crew**. The code suggested it: it sits next to the leg parts 0x41/0x42 and only life support protects it. The owner confirmed that the Radiation Gun damages the crew unless life support works. Which part the first hit location is (probably the cockpit/torso) is not confirmed.

## Who reads what
**Herc**
| function | reads | role |
|---|---|---|
| 0x49FF9C `Herc::updateMovement` | minRotVel (+0x84) | per-tick movement; AI pilots steer via `Navigator::update` (0x42C68C); a turn rate below minRotVel is zeroed when not moving |
| 0x4A0BE8 `Herc::updateTurnRate` | maxForPosVel, minRotVel, maxRVSlow, maxRVFast | formula above |
| 0x4A100C `Herc::updateVelocity` | minPosVel, maxRevPosVel, +0x19C, +0x1A0 | formula above |
| 0x4A3CB0 `Herc::initGaitSpeeds` | toRunVel, toFastRunVel | plays each gait once to measure stride, then sets the gait thresholds |
| 0x4A31C0 `Herc::chooseGaitState` | (thresholds from above) | 2 stand, 0 walk, 1 run, 7 fast run |
| 0x4A32A0 / 0x4A48B0 | toStandVel | gait transitions |
| 0x4A40E0 `Herc::updateFootsteps` | hercFootprint Special | footstep sounds and footprint decals |
| 0x49F814 `Herc::getCollisionSphere` | hercColl sphere | answers collision queries |
| 0x4A6378 `Herc::initFromDefinition` | +0x4/+0x8/+0xC, Identity_Tag, sphere, Mass | setup in `initialize` |

The Herc gait is a **state machine**. The table at 0x6EB3A4 has 10 states, each a 24-byte record with handlers for local and remote control; state 6 is empty. Its index is vehicle+0xC54.

**Tank** (drones use the same code and fields)
| function | reads | role |
|---|---|---|
| 0x43551C `Tank::updateMovement` | — | calls the three below |
| 0x43610C `Tank::updateTurnRate` | maxForPosVel, minRotVel, maxRVSlow, maxRVFast | same formula as the Herc |
| 0x4365E0 `Tank::updateVelocity` | minPosVel, maxRevPosVel, +0x194, +0x198 | |
| 0x437954 `Tank::updateTreadAnimation` | TreadAnim_Rot_Coeff, Tread_Anim_Pos_Coeff | |
| 0x4336F0, 0x431AB0 | maxRVTurret (+0x188) | turret turn rate; 0x431AB0 also reads the artillery flag |
| 0x432B74 `Tank::getCollisionSphere`, 0x434FD4 `Tank::initFromDefinition` | as for Herc | |

**Flyer**
| function | reads | role |
|---|---|---|
| 0x43F024 `Flyer::updateFlightPhysics` | maxLiftVel, maxFallVel, maxFlyVel, fastLean, thrustMultiple | |
| 0x440154 `Flyer::updateNavigation` | maxFlyVel, taxiRange, shortRange, mediumRange | |
| 0x440DEC / 0x441270 | maxFlyVel, fastLean, maxLean, maxBank | lean and bank angles |
| 0x441478 | maxLean, taxiRange | taxi behaviour |
| 0x442198 | maxLiftVel, maxFallVel | vertical-speed clamp |
| 0x43A294 `Flyer::initSounds`, 0x443580 `Flyer::unpackUpdate` | FlyerSound tags | |
| 0x43B81C `onPreLoad`, 0x444A24, 0x43AF34, 0x43DA9C, 0x439D50 | FlyerExhaust (+0x1A8, +0x1C8) | exhaust effect |

**Shared / other**
- **AI:** `Vehicle::loadAIData` (AI names); every AI routine reads the artillery flag.
- **Network:** `Vehicle::packUpdate` (Tech_Level, maxRVFast), `Vehicle::readPacketControlled` (maxRVSlow).
- **Hardpoints and damage:** `Vehicle::initHardpoints`, and the damage lookup at +0x180.
- **Identity and stats:**
  - `Vehicle::onSimMessageEvent` (Identity_Tag: the 1.004 "cheater kicked" check compares the definition id);
  - 0x46FC48 (RCS, from `Vehicle::processQuery`: radar cross-section for detection);
  - the vehicle lab's `calculateVehicleStats` (maxPosAcc, maxForPosVel).
- **Engine:** `EngineState::recalc` (0x411B1C) reads maxForPosVel, maxPosAcc and +0x74 (`COMPONENTS.md`).
- **AI navigator:** 0x4294DC / 0x4298F0 read the driven vehicle's speed and turn limits.

## Caveats
- The Flyer labels for +0x58…+0x68 in `definition_fields.csv` look shifted by one column against Herc/Tank (e.g. +0x58 = "MaxMass" for Flyer but "Mass" for the others). A Flyer function next to `Flyer::onImpact` (0x43D3F8) reads +0x58 the way the Herc/Tank code reads Mass, so treat those Flyer labels as possibly off by one (confidence 50).
- Names in the tables above carry confidence 40–70 (`code_analysis_names.csv`). The formulas are read directly from the instructions; the projectile ids come from the shipped data scripts.

## Next
- Check the steering sign (which way leg damage pulls).
- Decode `Tank::updateVelocity` (0x4365E0) and the Flyer flight physics the same way.
- Name the 10 Herc gait states (table 0x6EB3A4).
