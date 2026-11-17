# Vehicle components at run time (1.004)

Status 2026-11-16 (Shield Modulator section added). This document covers how mounted components (engine, reactor, shield…) are attached to a vehicle and how the engine sets speed and turning. It is reconstructed from the Ghidra export plus disassembly; names are interpretations, not original identifiers.

## Component types
`componentTypeFromName` (0x41B8CC) looks names up in a 23-entry table at 0x6DA77C. This table is what `newMountPoint(..., Engine)` uses; each entry also carries two string-tag ids. The bit values below are the type ids used everywhere else.

| bit | name | state block in the vehicle | init function |
|---|---|---|---|
| 0x1 | armor | +0xAA8 | 0x40ED88 |
| 0x4 | engine | +0x374 | 0x411C20 `EngineState::init` |
| 0x8 | shield | +0xA04 | 0x469824 |
| 0x10 | reactor | +0x9C8 | 0x551DF0 |
| 0x20 | computer | +0xAF8 | 0x40F7B0 |
| 0x40 | cloak | +0x3AC | 0x411788 |
| 0x80 | ECM | +0x3E4 | 0x4102FC |
| 0x100 | thermalDiffuser | +0x3FC | 0x410988 |
| 0x200 | sensors | +0xA64 | 0x552DC8 |
| 0x800 | laserTargeting | damage part only, +0xB0C | — |
| 0x1000 | nanoRepair | +0xAE4 (linked to the reactor block) | 0x410D68 |
| 0x2000 | shieldModulator | +0xA08 | 0x46994C |
| 0x4000 | battery | +0x9C8 (shares the reactor block) | 0x5518F8 |
| 0x8000 | capacitor | +0xAB0 | 0x40FCA4 |
| 0x10000 | turbineBoost | +0xAD0 | 0x40F150 `BoosterState::init` |
| 0x20000 | fieldStabilizer | damage part only, +0xB10 | — |
| 0x40000 | rocketBooster | +0xAD0 (same booster block) | 0x40F150 |
| 0x80000 | shieldAmplifier | +0xA14 | 0x469AA4 |
| 0x100000 | shieldCapacitor | +0xAC0 | 0x40FCA4 (capacitor code) |
| 0x200000 | lifeSupport | damage part only, +0xB14 | — |
| 0x400000 | aGravGenerator | (no case) | — |
| 0x800000 | electroHull | damage part only, +0xB08 | — |
| 0x1000000 | ammoPack | damage part only, +0x3A4 | — |

**Mounting** (`Vehicle::mountComponent`, 0x479EA0):
1. Look up the component (0x41B948).
2. Check it against the mount point. The mount table is at vehicle+0x724, 8 bytes per point. The component's type bit must be in the point's allowed mask, and its size must fit.
3. Store it in the table.
4. Rebuild the installed-type mask at **vehicle+0x714** (`updateComponentMask`, 0x479DCC).
5. Register the component as a damageable part (0x4661E8). This happens only on the server or for the locally controlled vehicle.
6. Call `initComponentState` (0x479ABC) with the component and its damage part, then `recalcMass` (0x46AEB0). `recalcMass` totals the mass into +0x414 and passes it to the engine.

The mask at +0x714 is how other code asks "does this vehicle have X". The "damage part only" components are used this way: the code tests the mask bit and checks that the part is not destroyed. Two examples are in `Vehicle::onSimDamageEvent` (`DEFINITION_USAGE.md`, "Weapon-specific damage effects"):
- **field stabilizer** (0x20000, part +0xB10) softens the stun from **Disrupter** hits (projectile 43);
- **life support** (0x200000, part +0xB14) blocks the extra crew damage from the Cybrid **Radiation Gun** (projectile 42); confirmed by the owner.

## The other "damage part only" components
The owner described these from play experience, and the code agrees. Each effect scales with the component's health, h = part health / max health.

- **electroHull** (0x800000, part +0xB08). It is only mountable on the Disruptor tank (owner) and adds ramming damage. In the vehicle-vs-vehicle collision code (0x4783E8):
  - damage the **rammer** deals is × (2.5·h + (1 − h)): 2.5× with an intact hull, falling to 1×;
  - damage a vehicle **receives** in a collision is × (0.5·h + (1 − h)) when it has an electroHull itself: halved with an intact hull.
- **ammoPack** (0x1000000, part +0x3A4). `Vehicle::getAmmoMultiplier` (0x479DA0) returns **2** when an ammo pack is installed and not destroyed, otherwise 1. `updateComponentMask` and `mountComponent` pass that to the weapon array (0x49ADD8), so **every weapon's ammo capacity doubles** (owner: "boosts each weapon's ammo capacity").
- **laserTargeting / LTADS** (0x800, part +0xB0C). This is the campaign's scripted artillery spotting (owner). In `Vehicle::onSimActionEvent` (0x46E784), action `IDACTION_SPOT` (0x7A140) works only with LTADS fitted:
  - with no target it shows `IDSTR_LTADS_REQUIRES_TARGET`;
  - otherwise it sets or clears the "designating" bit 0x10000 in vehicle+0x5D0.

  Each tick (0x46C8F0) the designation is dropped when the target is beyond **1500 × h** metres (the code compares the squared distance with 2,250,000·h²). A spotting marker object is created and removed after 5 seconds. How the artillery AI and the mission scripts read the designation (`vehicle::onSpot`, the artillery messages in `Vehicle::onSimMessageEvent`) is not traced yet.

## Engine state (vehicle+0x374, `EngineState`)
| offset in block (vehicle offset) | meaning |
|---|---|
| +0x00 (+0x374) | engine definition (`newEngine`: Vel_Rating +0xBC, Accel_Rating +0xC0, AccelMax_V +0xC4) |
| +0x04 (+0x378) | top speed |
| +0x08 (+0x37C) | 1 / top speed |
| +0x0C (+0x380) | acceleration |
| +0x10 (+0x384) | second acceleration value (from definition +0x74) |
| +0x14 (+0x388) | **turn factor** (the "+0x388" multiplier in the turn formula) |
| +0x18 (+0x38C) | byte: mass set |
| +0x1C (+0x390) | total vehicle mass (vehicle+0x414) |
| +0x20 (+0x394) | vehicle definition |
| +0x24 (+0x398) | the engine's damage part |
| +0x28 (+0x39C) | 1 / that part's maximum health |

`EngineState::recalc` (0x411B1C), with m = 1 / (100 × mass):
```
top_speed   = min(maxForPosVel, maxForPosVel * Vel_Rating   * m)
accel       = min(maxPosAcc,    maxPosAcc    * Accel_Rating * m)
accel2      = min(def[+0x74],   def[+0x74]   * Accel_Rating * m)
turn_factor = Accel_Rating * m                  (not clamped)
```
So an engine's **Vel_Rating** must be about 100 × the vehicle's mass to reach the chassis's `maxForPosVel`, and a lighter load lets the same engine reach it more easily. The chassis value is a hard ceiling. **Accel_Rating** sets both acceleration and turning: the turn factor multiplies the turn limit, which is then capped at 100°/s.

During movement (`Herc::updateVelocity`), the effective top speed is:
```
top = top_speed * 0.5 * (1 + engine_health / engine_max_health)
```
So **a destroyed engine halves the top speed**; it does not stop the vehicle. On a machine that doesn't simulate the vehicle (no damage part bound) the engine contributes 0.

## Boosters (vehicle+0xAD0)
`turbineBoost` and `rocketBooster` share one state block, linked to the reactor block (+0x9C8). While a booster is engaged (+0xAD8 set and the byte at +0xAD4 set), `Herc::updateVelocity` forces the throttle to 1.0 and multiplies top speed by the booster's factor (0x40F0A8).

## Tanks
`Tank::updateTurnRate` (0x43610C) uses the same formula as the Herc: slow-to-fast interpolation × turn factor, the 100°/s cap and the 0.25·(R − L) side bias. For tanks the two side factors are presumably the treads; the parts are not checked.

## Energy: the reactor pool (vehicle+0x9C8)
The owner confirms the manual's description: weapons, shields and other systems draw on one reactor pool, and running it dry shuts systems down. The pool is implemented in the `ReactorState` functions at 0x551790–0x551DF0 (names in `code_analysis_names.csv`, confidence 45–65).

**Capacity.** Capacity is the reactor's Battery value (definition +0xC0) plus the Capacity of a mounted battery component (+0xBC). The block stores the energy level as a fraction 0–1 (+4).

**Each tick** (`ReactorState::update`, 0x551974), with h = reactor health / max health:
```
supply = level*capacity + (powered ? Output * dt * 0.5*(1 + h) : 0)
```
So a destroyed reactor still generates half its Output, the same pattern as the engine. A shut-down vehicle generates nothing. Supply is then shared among the **consumers**. Each one registered with `addConsumer` (0x551BA8) as {limit, rate, level pointer, "fully supplied" flag}:
- limit 0: a continuous drain of rate·dt;
- otherwise the consumer charges its level toward the limit at rate·dt.

If total demand exceeds supply, every consumer gets the same fraction (supply/demand) and its "fully supplied" flag is cleared. Systems that check that flag are the ones that drop out when energy runs short. Whatever is left becomes the new level (leftover/capacity, clamped).

**Consumers found so far:**
- energy weapons: each registers its charge (+0x1A8) with limit Charge_limit and rate Charge_rate (`WeaponMount::attachToReactor` 0x49BDFC);
- toggled systems at vehicle+0x3E4 (ECM) and +0x3FC (thermal diffuser): a continuous drain at definition +0xC4 while on, registered with a limit of 1e11 that is never reached (0x410034, 0x4106C0).

Shields, cloak and the HUD are presumably consumers too; their registration sites are not traced yet.

**Other details.**
- Low-energy warning: below 25% a blink pattern runs (0x551884).
- Network: the level is sent as 7 bits. Clients smooth it as 0.7·old + 0.3·new (0x551CC0/0x551D1C).

## Energy weapons: charge
Energy weapons charge from the pool as above. `WeaponMount::tryFire` (0x49BF1C) requires the reload time to have passed and a charge of at least 0.25, then spends the whole charge. Ammo weapons instead spend `roundsPerVolley` rounds. The Aug 1998 data comment says the charge rate is "1/2 charge limit over reload time", so a full charge takes two reload periods. The owner confirms that damage scales with charge. The place where the fired charge reaches the projectile's damage is not found yet; it is likely in the projectile-creation path called after `tryFire`.

## Shield Modulator: shield balance, rotation and tracking
The owner identified this from play: the **Shield Modulator** (SMOD, type 0x2000) is what enables shield balance and tracking. The code agrees.
- **The shield block** is at vehicle+0xA04. Word 0 is the shield; word 1 (vehicle+0xA08) is the modulator's state, filled by `initComponentState` when a modulator is mounted.
- **The action handler.** `Vehicle::onSimActionEvent` (0x46E784) passes the six shield actions (`IDACTION_SHIELD` … `IDACTION_SHIELD_ROTATION_SET`, 0x7A148–0x7A14D) to `ShieldState::onAction` (0x468E18). That routes them to the server handler (0x468EE8), or to a client-side prediction (0x468E28) when this machine is not the server.
- **The gate.** Both handlers check the shield first. Then they accept **on/off** (0x7A148) unconditionally, but **every other shield action requires word 1, the modulator, to be non-null**. Without a Shield Modulator, these do nothing:
  - tracking (0x7A149, which also needs a current target);
  - focus adjust/set (front/rear balance, 0x7A14A/B);
  - rotation adjust/set (0x7A14C/D).
- **Block fields** used by the handlers (offsets from vehicle+0xA04; meanings inferred):

  | offset | meaning |
  |---|---|
  | +0x30 | shield on |
  | +0x31 | tracking on |
  | +0x34 | track target |
  | +0x3F / +0x40 | client copies of on / tracking |
  | +0x41 / +0x42 | focus / rotation changed |
  | +0x44 / +0x48 | focus value / delta |
  | +0x4C / +0x50 | rotation value / delta |

- **Server handlers:** 0x468500 adjust focus, 0x4684C8 set focus, 0x4681F8 adjust rotation, 0x4681B0 set rotation. Names are in `code_analysis_names.csv`, confidence 50–65.
- **Default keys** (the Aug 1998 manual, `DESIGN_DOCS_CHECK.md`): Enter shield on/off, Shift+Enter tracking, apostrophe and slash for forward/rear focus, `[` and `]` to rotate.

## Open
- The second acceleration value (definition +0x74, an unlabelled `hercPos` column) and AccelMax_V (+0xC4): where they are used.
- The booster factor function 0x40F0A8.
- Where shields, cloak and the HUD register as reactor consumers and react to the "fully supplied" flag; where charge scales projectile damage.
- Active/passive sensors with cloak, and the requirement to power down on repair/rearm pads. The owner confirms both are implemented; not traced yet.
- `aGravGenerator` (0x400000) has no case in `initComponentState`, so it seems to do nothing on mount (it may be checked through the mask elsewhere).
- How a laser designation reaches the artillery AI and the scripts (`onSpot`, ArtilleryInRange/OutOfRange messages).
