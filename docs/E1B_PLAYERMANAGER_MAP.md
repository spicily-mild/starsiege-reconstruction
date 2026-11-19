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

## Merge checklist (written at the eleventh session's handoff, 2026-11-19)
Every member except `processEvent` 0x41e00c is functional now (`tables/functional.csv`, files `PlayerManager_wip/wpma..wpmh/wpmb/
wpmj/wpmm/wpms/wpmt.cpp`, events `_p1..p3`, `_e1..e7`). Each partial file declares its own stub `PlayerManager`/`PlayerRep`; the
merged header must reconcile them. Known so far (all offsets from retail):
- **PlayerManager (1260 B, vtable 0x6b8f3c):** +0x3c id = 0x273 (ctor); +0x4c int, bumped by `startTimeLimit` (wpmc `missionSequence`)
  and by `missionEnd` (wpmm `missionEndCount`): one member, pick one name; +0x50 bool (wpmm `missionEnded`, wpmj: triggers message 4
  to a joining player); +0x51 `missionStartRun`; +0x58 bool; +0x458 `Vector<int>` (wpmj `cdTracks`, sent in CDAudioCommandEvent);
  +0x468 `Vector<PlayerRep*> clients`; +0x478 numTeamColumns; +0x47c/+0x490 `Vector<char*>` headers; +0x48c numPlayerColumns;
  +0x4a0 curScoreSequence (starts at 1); +0x4a4/+0x4a5 bools; +0x4a8 `ScoreRep teams[4]` (ScoreRep has inline ctor and dtor);
  +0x4d8 bool (starts true); +0x4dc `VectorPtr<char*> messageQueue` (template code is Vector<void*>'s, 0x402558).
- **PlayerRep (0xe4 B; `PlayerManagerEvents.h` already calls it `PlayerManager::PlayerRep`):** +0 id; +4 name[64] and +0x44
  address[32] (wpmj; the events header's `name[96]` is both); +0x64 name2/squad[64]; +0xa4 BYTE team mask; +0xa8 kills; +0xac
  deaths; +0xb0 spawns; +0xbc `Vehicle *playerObj`; +0xc0 vehicle definition id; +0xc8 bool ready; +0xcc `ScoreRep scores`;
  +0xd8 lastScoreSequence; +0xdc vehicleDataSize; +0xe0 `char *vehicleData` (`~PlayerRep() { delete [] vehicleData; }`).
- **Globals of the file (in `_DATA` order; other files read them, so not `static`):** 0x6b764c bool, 0x6b7650 message counter,
  0x6b7654 curMission[64], 0x6b7698 spawnLimit, 0x6b769c fragLimit, 0x6b76a0 timeLimit, 0x6b76a4 techLevelLimit, 0x6b76a8
  combatValueLimit (float), 0x6b76ac massLimit, 0x6b76b0 teamCombatValueLimit, 0x6b76b4 teamMassLimit, 0x6b76b8 teamPlay, 0x6b76b9
  dropInProgress (=1), 0x6b76ba allowMixedTech (=1), 0x6b76bb allowed-team mask, 0x6b76bc factoryVehOnly, 0x6b76c0 map view
  offset (floats -4096, 4096: a statically initialised pair, so not a Point2F with a constructor), 0x6b76c8 a string pointer,
  0x6b76d0 {1,2,4,8}, 0x6b76e0 and 0x6b7710: the `{0,0,0,0}` / `{1,1,1,1}` local-array templates of chooseTeam and onPlayerKilled
  (compiler-made, in function order). Names from `$server::` variables are guesses 0.6 (PROGRESS_LOG).
- **Inline event constructors** now in the headers: ServerPriorityMessageEvent, HudMapViewOffsetEvent (`Point2F offset`),
  PlayerResumeEvent; the stubs in the wpm files (PlayerSelectVehicleEvent, PlayerInfoEvent, MissionEndNotifyEvent ...) must be
  replaced by the header classes.
- **RTTI pins** for the vehicle definitions are already in `tools/communal_pins.txt`; the merged file will also dynamic_cast to
  Vehicle (0x40764c), SimGui::WaitRoomDelegate and others: check `scripts/find_pins.py PlayerManager` after the first relink.
- **After 0x422974** (about 5.9 KB): static initializer, template instances, the events' deleting destructors (`vfunc_9`): these
  come from the compiler when the whole file is compiled; compare them, do not write them.

## processEvent 0x41e00c (6,660 B): overview for the next session
**State (twelfth session):** written whole in `recon/program/code/PlayerManager_wpmp.cpp`, funcdiff -S 95.3%; every remaining
hunk is register allocation (PROGRESS_LOG, "twelfth session"). Case order = retail code order: 0x445, 0x447, 0x401 (message
cases 0xe, 0xd, 0xc, 0x468, 7, 5, 6, 0, 3, 1, 2, 4, 8, 9), 0x46e, 0x44d, 0x44e, 0x457, 0x458, 0x45e, 0x45b, 0x45d, 0x46f, 0x463,
0x456, 0x462, 0x44c, 0x461, 0x45f, 0x460, 0x465, 0x472, 0x471, default `return false`. The merge can go ahead with it as is
(the file swaps only whole; a -S difference in one function is then a byte difference to fix inside the merged file).
`gfn.py data/ghidra_export_retail 0x41e00c` (804 lines). Three switches on the event type: `type - 0x456` (PlayerReady ->
onPlayerReady 0x41fbd8, SelectVehicle -> setPlayerVehicle, PlayerInfo ...), `type - 0x45f` (ScoreColumn/Row/Request events ->
wpms members, priority messages -> queueMessage + showPriorityMessageDialog, HudMapViewOffset -> setMapViewOffset, GameInfo ->
setText 0x420e34 ...), and a SimMessageEvent switch on the low word (0 missionReset, 1/2 time warnings via 0x41b5d8, 3 missionEnd,
4 enterWaitRoom, 5 focusServer, 6 quit, 8 showPriorityMessageDialog, 0xd ...). Large inline parts: the player add (PlayerSquad,
`order(PlayerSquad, ...)`, GhostManager), the chat censor ($pref::ChatCensor, 0x5596a4), the debrief (`forceToDebrief`,
playDemo). Strings and tags: `blockmap.py`. Work it in sections with `scripts/funcdiff_variants.py`; most callees are already
named in the wpm files.
