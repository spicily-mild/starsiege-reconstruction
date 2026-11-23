> **Superseded copy (noted 2026-11-23):** the scripting project continued this document (its `docs/COMMUNITY_DOCS_CHECK.md`,
> 17 KB against 7 KB here; `scripts/held_twice.py`). This is the state of 2026-11-16; read theirs, do not update this one.

# Community scripting docs checked against the 1.004 exe

Status 2026-11-16. The owner supplied two sets of community material. They are chat uploads and are not stored in the project; only the results of the checks are recorded here.

## 1. M.I.B. scripting documents
The owner supplied four documents by the Men in Black squad (M.I.B.):
- `MIB_Scripting_Tutorial.doc`, by Com. Sentinal: the scripting basics.
- `Console_Stuff.doc`: copy-and-paste console functions.
- `Console_Stuff_Info.txt`: the list of those functions.
- `Console_Basics.txt`, by Gen. Raven: how to open the console.

Method: the two `.doc` files were converted to text with LibreOffice (headless). Every `name(` call was then extracted and matched against the registered console commands (`console_commands.csv`, `ted_commands.csv`), the exe's strings, and the functions defined in the shipped `.cs` script library.

### Result: everything resolves
- **215 distinct calls** were found.
  - 143 are engine commands, such as `healObject`, `setPosition`, `say`, `messageBox`, `schedule`, `getTerrainHeight`, `isShutdown`, `playerManager::playerNumToVehicleId` / `vehicleIdToPlayerNum`, `focusServer` and `focusClient`.
  - Most of the rest are functions the documents define themselves, or English words in parentheses.
  - Six come from the shipped script library: `adjTeamCount`, `antiTeamKill`, `dropMeteor`, `randomTransport`, `teamToColor` and `vehicle::onDestroyedLog`.
  - Two (`adjustAngle`, `radToDeg`) come from `TrigonometryStdLib.cs`, which the console functions `exec` and which is not among the scripts examined here.
- **14 callbacks defined** by the documents all exist in the exe. They are player::onAdd/onRemove, vehicle::onAdd/onDestroyed/onAttacked/onScan/onArrived/onTargeted, structure::onAttacked/onDestroyed/onScan, and trigger::onEnter/onContact/onLeave.
  - The trigger callbacks are built by `SimTrigger::buildCallbackNames` (0x69467C). It builds three more that the documents don't mention: **trigger::onAdd, trigger::onEnabled and trigger::onDisabled**.
  - The tutorial's `<class>::trigger::onEnter` form matches the code: the name is prefixed with the trigger's script class.

### Specific claims confirmed in code
| claim in the documents | confirmation |
|---|---|
| The console is unlocked by clicking a small mark below the decimal point of the version number on the main menu (Console_Basics) | `shell/mainmenu.gui` contains the only `SimGui::GuiHiddenButton` (tag `Eghb`, `persist_classes.csv`). Its `onAction` (0x504B38) calls `setConsoleEnabled(1)` (0x45BA6C), which evaluates `Console::enable(true);` and sets the flag at 0x747408 |
| Player ids look like 2049 (`goForward(2049)`) | matches the network finding that player ids are 2048 + n (`PlayerSelectVehicleEvent`, `VEHICLE_CONFIG_FORMAT.md`) |
| `onMissionLoad()` runs "when the mission loads" | true, but the script library fires it, not the engine: `stdlib.cs` calls `onMissionLoad()` and the string is absent from the exe (README §15) |
| Structures, turrets and AI units have "vehicle ids" and use `<class>::structure::…` / `<class>::vehicle::…` callbacks | matches the class-prefixed callback dispatchers in `script_callbacks.csv` |
| Triggers have an "Is Sphere" option | the inspector field `isSphere` exists in the exe |

## 2. Rock's server scripts
The owner supplied three files from Rock's server admin package. The package wraps the stock multiplayer library so that an administrator can run and play on the same server:
- `RocksTKServer.cs`: a "Turkey Shoot" deathmatch server configuration;
- `RocksDMLib.cs`: stock callbacks from `DMstdLib.cs`, `multiplayerStdLib.cs` and `missionStdLib.cs`, each with one line added that forwards to a `Rocks…` hook;
- `RocksAdminStubs.cs`: the hooks used when the full admin package is absent. They forward to `EXT…` functions from the game-mode file `RocksTurkeys.cs`, which was not supplied.

### Result
- **Every call resolves**, except the 15 `EXT…` hooks, which live in the missing `RocksTurkeys.cs`.
  - Engine commands include `dataStore`/`dataRetrieve`, `violate`, `setGameInfo`, `flushConsoleScheduler`, `reloadObject`, `getKills`/`getDeaths`/`getTeamKills`/`getTeamDeaths`, `getFancyDeathMessage`, `getHUDName`, `isFile`, `isObject`, `allowWeapon` and `allowComponent`.
  - Script-library functions include `antiTeamKill`, `countdownOffenses`, `logStandardMissionEnd`, `player::onAddLog` and `vehicle::onDestroyedLog`.
- **Every `$server::` variable** the configuration sets is read by the exe: Hostname, Password, MaxPlayers, TimeLimit, FragLimit, Mission and TeamPlay. The tuning variables (`$killPoints`, `$teamHitPenalty`, …) belong to the script library.

### Engine behaviour these scripts rely on, confirmed in code
| what the script does | how the engine supports it |
|---|---|
| Lists missions as `$MissionCycling::Stage0…5` and ends the list with `Stage6 = ""` | `PlayerManager::cycleToNextMission` (0x4205BC) walks `$MissionCycling::Stage%d` until it finds `$server::Mission`, then takes the next stage. If that stage is empty (or the current mission isn't listed) it falls back to `Stage0`. So the empty `Stage6` is the end marker that makes the list loop |
| Redefines `getPlayerScore` / `getTeamScore` to change scoring | the engine does not call these names directly. It calls whatever function the scripts name in `$ScoreBoard::PlayerColumnFunction%d` / `$ScoreBoard::TeamColumnFunction%d` (format strings in the exe), and `DMstdLib.cs` sets those to `getPlayerScore` / `getTeamScore`, so the override takes effect through that indirection |
| Overrides `onMissionPreLoad` | like `onMissionLoad`, it is called by `stdlib.cs`, not the engine |
| Uses `vehicle::onArrived` and `vehicle::onTargeted` | both are fired by the vehicle callback dispatcher (0x47A220) |
| Does not set `$server::FactoryVehOnly` (the `Server_DM_ALL.cs` it executes was not supplied and might) | the variable is read in three places (0x461090, 0x535A9C, 0x5386BC), including the loadout check (`VEHICLE_CONFIG_FORMAT.md`). If it is unset, custom loadouts are kept |

`RocksVehicleHeal` heals the killer with eight `healObject(…, 50000)` calls 0.1 s apart, then reloads. That suggests one call doesn't fully repair a vehicle (perhaps it heals only some parts or is capped), but this is not checked in the code.

## Not checked
- Run-time behaviour, such as `healObject` with a negative amount destroying a vehicle, or console functions failing on someone else's server. These need the game running.
- The trigger "contact rate" field: the name the documents use is not a string in the exe, so the inspector label must differ.
- Why the Rock scripts repeat `healObject`.
