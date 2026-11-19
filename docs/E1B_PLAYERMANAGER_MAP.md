# Starsiege PlayerManager file: function map (E1b working notes, 2026-11-18, tenth session)

Retail 1.000 block 0x41b64c-~0x424090 (file name `PlayerManager.cpp`: a guess, 0.4). The owner notes the PlayerManager also
controls players joining and leaving the server and chat. What retail shows:
- **Join:** 0x41cd88 (1,988 B) runs `exec motd.cs`, formats `%s %d %d "%s" "%s"` and calls the script `player::onAdd(%playerNum)`
  (1999 scripts: `function player::onAdd(%playerNum)` in the multiplayer scripts); it also selects the player's vehicle
  (`PlayerSelectVehicleEvent::post`, `setPlayerVehicle`). Tribes sibling: `PlayerManager::clientAdded` (`Server::onClientConnect`).
- **Leave:** 0x41d61c (324 B) calls `player::onRemove(%playerNum)`. Tribes sibling: `clientDropped` / `removeClient`.
- **Chat is NOT in this file in 1999.** Tribes keeps it in its PlayerManager.cpp (`PlayerSayEvent`, `messageClient`, `mute`);
  Starsiege has its own chat file at 0x557634-0x559f34 (`ChatEvent` 648 B, `ChannelEvent`, `ChatDispatcher` 92 B, `ChatScheduler`
  112 B with `ChatChannel`s; no Tribes counterpart) and `ChatPlugin` 0x54dfc4-0x54ee30 (console commands `say`, `say3D`,
  `setChannel`, `killChannel`, `flushChannel`; targets `Target`, `TargetTeam`, `MyTeam`, `Everybody`; `.wav` for voice).
  The scripts call `say(` (15 uses) and `chat(` (6).
- **Scoreboard:** 0x41c03c reads `$ScoreBoard::PlayerColumnHeader%d` / `TeamColumnHeader%d` (counts the columns:
  `serverInitScoreBoard`), 0x41c5e4 polls the column functions (`updateScores`, guess; recon `PlayerManager_wip.cpp`).
- **Mission flow:** 0x41cac8 `onMissionStart`, 0x41dbd4 `onMissionEnd`, 0x41de4c `cycleToNextMission` (`$MissionCycling::Stage%d`).
- **Console listing:** 0x420d6c prints `Id Name Team Kills Deaths Ping`.

Done 2026-11-19 (eleventh session): 0x41b64c-0x41bec4 (`PlayerManager_wpma.cpp`, all 13), 0x41ccc0/0x41d9c0/0x4209e4 (`_wpmc`),
0x420778 (`_wpmd`), 0x420a18 (`_wpme`), 0x41dcdc (`_wpmf`), 0x41fa10/0x41fb34 (`_wpmg`), 0x41fbd8 (`_wpmh`: 0x41fa10's
1964 B are three functions); open: processEvent 0x41e00c, the static initializer (PROGRESS_LOG).

Per function (`blockmap.py`: strings each function loads, retail-named callees; `\OV` is a data pointer, not text):
```
41b64c    64                                    |  | calls: 
41b68c    64                                    |  | calls: 
41b6cc   208                                    |  | calls: SimObject
41b79c   268 PlayerManager::~PlayerManager      |  | calls: SimObject, deleteObject
41b8a8   152                                    | \\OV | calls: 
41b940    96                                    |  | calls: 
41b9a0    72                                    |  | calls: 
41b9e8   340                                    | \\OV ; flushTextureCache(); | calls: evaluate, get, getManager
41bb3c   344                                    | \\OV | calls: get, getManager
41bc94   136                                    | \\OV | calls: 
41bd1c   148                                    |  | calls: deleteObject
41bdb0   276 PlayerManager::onAdd               | \\OV | calls: get, getManager, vfunc_13
41bec4    48 PlayerManager::onRemove            |  | calls: get, getManager, vfunc_14
41bef4   220                                    |  | calls: 
41bfd0   108                                    |  | calls: 
41c03c   524                                    | $ScoreBoard::PlayerColumnHeader%d ; $ScoreBoard::TeamColumnHeader%d | calls: getVariable
41c248   176                                    |  | calls: 
41c2f8    72                                    |  | calls: 
41c340   288                                    |  | calls: 
41c460   188                                    | \\OV | calls: 
41c51c   200                                    | $pref::preLoad ; \\OV | calls: getBoolVariable
41c5e4  1096                                    | ScoreBoard::PlayerColumnFunction%d ; %s(%d); ; ScoreBoard::TeamColumnFunction%d | calls: evaluate, getVariable
41ca2c   156                                    |  | calls: 
41cac8   504 fire_onMissionStart                | onMissionStart ; \\OV | calls: executef
41ccc0   200                                    |  | calls: 
41cd88  1988 fire_player_onAdd                  | %s %d %d "%s" "%s" ; PlayerPSC ; \\OV ; motd.cs ; exec ; motd | calls: executef, getConnectionString, getString, getVariable, isFunction, postSelectVe
41d54c   208                                    | %s%d | calls: 
41d61c   324 fire_player_onRemove               | %s %d ; player::onRemove | calls: deleteObject, executef, isFunction, printf
41d760    52                                    |  | calls: 
41d794    56                                    |  | calls: 
41d7cc    76                                    |  | calls: 
41d818    84                                    |  | calls: get, getManager
41d86c   288                                    | Gui::AllStaticsGhosted ; \\OV | calls: get, getManager, setBoolVariable
41d98c    52                                    |  | calls: 
41d9c0   532                                    | \\OV | calls: 
41dbd4   264 fire_onMissionEnd                  | onMissionEnd ; \\OV | calls: cycleToNextMission, executef
41dcdc   368                                    | GoToShellRes(); ; Gui::AllStaticsGhosted ; simCanvas | calls: evaluate, getDelegate, setBoolVariable
41de4c   448 PlayerManager::cycleToNextMission  | $MissionCycling::Stage%d ; MissionCycling::Stage0 ; \\OV ; loadMission | calls: executef, getVariable
41e00c  6660 PlayerManager::processEvent        |  | calls: 
41fa10  1964                                    | simCanvas ; $Dlg::PriorityMesg ; \\OV | calls: fire_onMissionStart, getTag, loadVehicleFromMemory, setVariable
4201bc    36                                    |  | calls: sendSelectVehicle
4201e0   208                                    |  | calls: get, getManager
4202b0    64 PlayerManager::sendSelectVehicle   |  | calls: PlayerSelectVehicleEvent
4202f0   100                                    | sending player info 1 packet | calls: printf
420354   156                                    | \\OV | calls: 
4203f0   256                                    | simCanvas ; GoToShellRes(); | calls: evaluate, getDelegate, isServer
4204f0   108                                    | simCanvas | calls: getDelegate, isServer
42055c   120                                    | simCanvas | calls: getDelegate, isServer
4205d4   108                                    | simCanvas | calls: getDelegate, isServer
420640   108                                    | simCanvas | calls: getDelegate, isServer
4206ac   100                                    | simCanvas | calls: getDelegate, isServer
420710   104                                    | simCanvas | calls: getDelegate, isServer
420778   620 PlayerManager::setPlayerVehicle    |  | calls: PlayerSelectVehicleEvent, deleteObject, isServer, loadVehicleFromMemory, saveToMemory
4209e4    52 PlayerManager::onDeleteNotify      |  | calls: 
420a18   852                                    | %s %d %d | calls: fire_onMissionEnd, getString, printf
420d6c   116                                    | Id Name Team Kills Deaths Ping ; %d %-25s %-25s %3d %3d %3d | calls: printf
420de0    84                                    |  | calls: 
420e34   348                                    | \\OV | calls: get, getManager
```
