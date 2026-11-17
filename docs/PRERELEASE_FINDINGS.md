# What the pre-release builds add (developer names, removed features, class timeline)

Status 2026-11-16. Sources: the eight Dynamix test builds from Aug 1998 to Jan 1999 (`RELEASE_BUILDS.md`), compared against retail 1.000, the Mar 1999 demo, 1.003 and the project's 1.004. Method: printable strings and Borland RTTI class names from each exe, minus everything that also occurs in a later build. Tables: `prerelease_only_strings.csv` (655 strings, filtered and categorised) and `class_first_build.csv` (every 1.004 class with the first build that has it). Strings are quoted as short identifiers or messages from the binaries; no game data or source is reproduced.

## No debug builds
None of the test builds was compiled in debug mode. They have no source-file paths, `__FILE__` strings or assert messages, just like retail. The only path is `code\console.cpp` in the Dec 1998 build, and the Borland runtime's own `xx.cpp`/`xxtype.cpp` appear in the last two. So the original source file names can't be recovered this way, and the developers' function names were never in any shipped binary.

## Developer names that confirm or correct ours
- **Component definitions.** The Aug 1998 build's usage string for `mountableInfo2` lists the fields as **techLevel, combatValue, mass, maxDamage, size**. Our labels from the data-file comments (Tech_Level, Combat_Value, Mass, Damage) agree, and the damage field (component +0x14) is the developers' **maxDamage**. Retail's `*Info2` commands take more arguments than this five-field form, so the field set grew after August.
- **Explosions.** The `Boom` usage string (Aug–Oct 1998) gives the explosion-command parameters as **mass, outwardImpulse, typeMask, spawn-timeout, dist, radius**.
- **Component display names.** These first appear in Oct 1998 and are gone from retail's strings. Retail takes the names from the game's tag tables instead. The list: Angel Life Support, Anti-gravity Generator, Extra Battery, Field Stabilizer, Laser Targeting Module, Nano Repair Module, Reactor Capacitor, Rocket Booster, Shield Amplifier, Shield Capacitor, Shield Modulator, Thermal Diffuser, Turbine Boost. They match the component type bits in `COMPONENTS.md`; Aug 1998 spells one `fieldStablilizer`.
- **Script commands with their argument lists**, e.g. `SetHercOwner(%slaveId,%ownerId)`, `dropPod(marker,vehicle)`, `forceScope(%object, [%timeoutTime])`, `setVehicleRadarVisible(%object, true | false)`, `setChannel(channel, maxPlaying[1-4], maxWaiting[1-8])`, `Order(primaryObject, order, targetObject)`, `isSafe(objectId, radius)`, `export(varString, [fileName], [append])`. These are the developers' own parameter names.

## Features removed before release
Reconstructed from strings and classes present in test builds and absent from retail. What each feature did is inferred from the text, not traced in code.
- **Modem and serial-cable multiplayer.** The classes `DNet::TAPITransport`/`TAPIVC` (telephone dialling through Windows TAPI) and `DNet::NULLTransport`/`NULLVC` (direct serial "null-modem" link), with about 180 dialling and COM-port messages. Present Aug–Dec 1998, gone in the Jan 1999 beta. Several messages mention "TapiComm sample", so the code was adapted from Microsoft's TAPI sample. **IPX** was also an option until Dec 1998 (`$server::ConnectViaIPX`).
- **Campaign progression: reputation and tech levels** (Sep 1998 only). "Your reputation is now: %s" and "You are now qualified to operate level %d technology items". A debrief listed ENEMIES DESTROYED, FRIENDLIES LOST, CASUALTIES / LOST EQUIPMENT and NEW TECHNOLOGY. Retail keeps a `techLevel` field on every component, but this unlock message is gone. Planet-based inventory commands from this build (`inventoryComponentSet: not stash or a valid planet`) show the inventory was kept per planet.
- **Targeting alerts:** "You have been targeted by %s", "%s has missile lock!", "%s has dropped you as a target" (Aug–Oct 1998).
- **Server options** for allowing Hercs, Tanks, Flyers (`$server::AllowHercs/AllowTanks/AllowFlyers`, until the Jan 1999 beta) and, in the beta only, `$server::AllowAlienTech`.
- **A particle system** (`ParticleSystem`, `ParticleSystem::ParticleRenderImage`, Dec 1998–Jan 1999), gone in retail, where a `DustManager` class first appears (possibly its replacement; not checked in code).
- **Graphics detail preferences** for terrain, buildings, sky, stars, debris, explosions, lights, shadows and projectile trails (`$pref::terrainDetail` … `$pref::projectileTrailDetail`, Aug–Dec 1998). Also a **widescreen** GUI flag (`$Gui::Widescreen`, until Nov 1998) and lens flare (`$pref::renderLensFlare`).
- **AI debugging output:** `ManeuverEvaluation %s:%i, maneuver %s` (Dec 1998) and `****Ordered Target Score %f` (Oct 1998). The AI maneuver evaluation (`AI_BAYES_NETS.md`) was being tuned then. Sep–Oct builds also had the evidence names **Target Damage, Target Distance, Target Weapon Count**.
- **Event classes** later merged or dropped: `MissionStartEvent`, `LocalNavigationEvent` (Aug 1998), `PlayerInfo1Event` (to Sep), `NetGhostAlwaysDoneEvent` (to Nov), `SimObjectGotoEvent` (Oct–Nov), and the GUI class `SimGui::KillServerController` (Sep).
- **Test-build expiry:** "This PC build of Starsiege has expired." (Sep–Dec 1998), a time limit on the Players Council builds.
- **The old stand-alone TED terrain-editor scripting** (`$Ted::*` variables, `editBox(...)`/`openFile(...)` script lines, Aug–Sep 1998). This matches the `ted.vol` scripts noted in README §8.

## When the Starsiege-specific classes appeared (`class_first_build.csv`)
| first build | classes new in it | of which Starsiege-only | examples |
|---|---|---|---|
| Aug 1998 (0.147) | 913 | 171 | the engine plus Herc, Tank, Flyer, Turret, the AI nets |
| Sep 18 1998 | 150 | 55 | **campaign shell** (debrief, squad, recruit, vehicle depot, save/load, encyclopedia, scan-X), **AI orders** (`Vehicle::Order*`), the map view, the dynamic-data plugin |
| Oct 7 1998 | 50 | 17 | IRC chat client, server admin, training |
| Oct 26 1998 | 43 | 18 | drop pods, game info, camera orbit/easy events, mission scramble |
| Nov 12 1998 | 24 | 3 | CD audio |
| Dec 10 1998 | 22 | 5 | pre-load, spline camera updates, pause, HUD combo boxes |
| Jan 8 1999 | 15 | 9 | footprints, timer sets (`SSTimerSet`; probably the AI schedule objects), second-CD button |
| retail 1.000 | 38 | 10 | `Damage::Component`, `DustManager`, shell music, tutorial, the team screen |
| after retail (1.003/1.004) | 67 | 19 | the component `…Definition` classes, mission-editor plugin |

Caveat: a few class records in the test builds were misread by the RTTI scanner (short junk names, excluded above). A class can therefore look newer than it is if its record in an earlier build was one of those. Treat the first-build column as "no later than", give or take one build.

## Use for the naming work
- The usage strings above give parameter names for several script commands. They can be added to `console_commands.csv` notes.
- The Jan 1999 `SSTimerSet` classes (FixedSet, DoubleSet, FullSet) are probably the schedule objects behind the AI `*Freq` fields (not yet checked in code). If so, 0x47D2BC's shift-register schedules can be named after them.
- Retail-only classes (`DustManager`, `Damage::Component`) were the last things added before release, so their code is among the least likely to have changed between 1.000 and 1.004.
