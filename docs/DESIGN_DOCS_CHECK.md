# Dynamix's Aug 1998 documents checked against the code and data

Status 2026-11-16. Sources: the documents shipped with the Players Council Aug 26 1998 build (Alpha Technology Release 2, `RELEASE_BUILDS.md`): "Herc Systems and Tactics", "Vehicles And Weapons", "Shell" (the menu guide), "Release" notes, "Known Issues", "Skins", `Input.txt` and the readmes for the five game modes. They were converted with LibreOffice and are not stored here; this records what they say that bears on the reverse engineering, summarised. The same build's `scripts.vol` was also decoded for comparison. It is LZH-compressed, and `extract_vol.py` now handles compression type 3.

These are player-facing manuals for a public test, not internal design specifications, so they describe intended behaviour, not code.

## Statements checked
| document says | check | result |
|---|---|---|
| Hercs turn faster at low speed than at high speed | all 33 retail Herc/tank rotation lines (`hercRot`/`TankRot`) | **agrees**: maxRVSlow > maxRVFast in every one, and the turn formula interpolates from slow to fast with speed (`DEFINITION_USAGE.md`) |
| The engine sets top speed (up to the chassis limit) and acceleration | `EngineState::recalc` 0x411B1C | **agrees**: top speed = min(chassis maxForPosVel, engine-scaled value) (`COMPONENTS.md`) |
| Missiles need about two seconds to lock | Sparrow `Lock_time` in the Aug 1998 data | **agrees for Aug 1998** (2.0 s, reload 1.0 s). Retail raised both: lock 3.0 s, reload 2.0 s, a later balance change |
| Weapon table: recycle times, ammo, sizes, masses (Laser, Blaster, Autocannon, Sparrow 6/10, Blast Cannon, EMP) | Aug 1998 `datWeapon.cs` | recycle times agree for all six; ammo agrees except the EMP (the document lists 8 rounds, the data makes it an energy weapon with no ammo). Sizes and masses differ for the Autocannon (doc Small/1, data Medium/3), Blast Cannon (mass 10 vs 15) and EMP (Medium/5 vs Small/2). The document was evidently written against slightly earlier tuning |
| Energy weapons can fire below full charge for reduced damage | `WeaponMount::tryFire` 0x49BF1C | **agrees** (owner confirms). Firing needs at least 0.25 charge and spends it all; the point where charge scales damage is not found yet |
| Weapons, shields, cloak and the HUD share one energy pool from the reactor; draining it can shut systems down | `ReactorState` 0x551790–0x551DF0, vehicle +0x9C8 | **agrees** (owner confirms; decoded in `COMPONENTS.md`): one pool, per-tick generation scaled by reactor health, consumers rationed proportionally with a "fully supplied" flag when short |
| Active sensors reach further but reveal you; passive sensors use emissions, heat and motion; a cloak cuts both | sensor definition fields | consistent with the sensor data columns (active/passive ranges); **implemented** (owner confirms); detection code not yet traced |
| Shields: front/rear balance, rotation, and auto-tracking of the target | shield action handlers 0x468E18/0x468EE8 | **agrees, and needs a Shield Modulator** (owner's information, confirmed in code): every shield action except on/off is ignored unless a modulator is mounted (`COMPONENTS.md`) |
| You must power down (Shift-S) on a pad to repair or rearm | power bit +0x5D4 0x40, `setPowered` (Vehicle slot 57) | **implemented** (owner confirms); the pad code is not yet traced |
| Mission rotation uses `$MissionCycling::Stage0`, `Stage1`, … in `autoserver.cs` | `PlayerManager::cycleToNextMission` 0x4205BC | **agrees** (README §28) |
| Host menu: connection types TCP/IP, IPX, modem, serial cable; "Allow the following teams" | removed TAPI/null-modem transports (`PRERELEASE_FINDINGS.md`); `$server::AllowTeamRed/Yellow/…` read in `ESCSDelegate::onAdd` 0x461090 | **agrees**. Modem and serial existed then and were cut before retail |
| Vehicle lab: changing components updates mass, speed, combat value and energy | component `Mass`/`Combat_Value` fields; the engine formula | consistent |

## New findings from the Aug 1998 data and scripts
- **Server limits on loadouts.** `$server::TechLevelLimit`, `CombatValueLimit`, `MassLimit`, `TeamCombatValueLimit`, `TeamMassLimit` and `AllowMixedTech` exist from Aug 1998 through 1.004. `ESCSDelegate::onAdd` (0x461090) reads them into globals 0x6DADEC–0x6DADFC and 0x6DAE02. The unnamed function at **0x4F3390**, between the methods of `SimGui::GuiVehCustController` (the vehicle-customisation screen), removes components and weapons whose tech level is above the limit. No server-side check was found. That fits the earlier finding that `setPlayerVehicle` validates nothing (README §24), so these limits appear to be enforced only by the client's vehicle lab (confidence 50). This is where the component `techLevel`/`combatValue` fields are used in retail.
- **Single player in Aug 1998** was a hidden one-player local server: `singlePlayEarth.cs`/`singlePlayVenus.cs` create a server on port 28013 with a fixed password and connect to 127.0.0.1. The mission is `E3M_Earth_SP` (the "E3M" prefix suggests the E3 1998 trade-show mission; inference).
- **Developer console switch:** the Aug 1998 `console.cs` enables the Windows console and hides the Dynamix logo when a file named `starsiege.ilc` exists. It is an internal studio flag; the string is in no exe, only in that script.
- **CPU-based default settings:** `Prefs133.cs` … `Prefs333.cs` pick graphics defaults by processor speed in MHz. The release notes describe this auto-configuration and its `defaultPrefsCfg.cs` output.
- **Seven player weapons in Aug 1998:** Laser, EMP, Blaster, Autocannon, Blast Cannon and the two Sparrow packs, matching the document's table. Retail has many more.
- **Game modes in the test:** DM, TDM, CTF, King of the Hill and Swarm, each with its scoring rules in the readmes. KOTH turrets switch to the "King's" side, and the King is dethroned beyond about 300 m. In Swarm, "IT" may heal on pads without powering down, and points scale with the player count. KOTH and Swarm don't appear in retail's multiplayer list (`Multiplayer\*.mis` has DM, CTF, TDM, WAR and football only).

## Useful for later work
- The decoded Aug 1998 scripts (`datWeapon.cs`, `datHerc_*.cs`, `datEngine.cs`, …) are a second, earlier set of balance data. Diffing them against retail shows how the game was tuned between August and February. Rebuild with `python3 -I scripts/extract_vol.py <atr2>/scripts.vol <dir>`.
- Checks still to make in code, which these documents set out:
  - where charge scales energy-weapon damage;
  - the active/passive sensor ranges and cloak reduction;
  - the pad repair/rearm requirement to be powered down.
