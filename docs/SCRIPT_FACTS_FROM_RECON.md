# Script-visible behaviour learned by the reconstruction (for the scripting project)

What the reconstruction project read in the **retail 1.000** exe (`Starsiege_1000_retail.exe`) while rebuilding these files
byte for byte, written as behaviour, not code. Function names are reconstruction guesses (confidence in brackets) unless the exe
prints the name. Addresses are retail 1.000; your tests run on 1.004, so check a fact there before relying on it (the retail
1.000 and 1.004 forms differ in places: `tables/differences_1999.csv` column `in_1004`). Evidence for every line: the function at
the address, which now compiles to the same bytes as retail (or is named "not exact" below). First written 2026-11-20.

## 1. Campaign saves and pilots (0x553650-0x557584, one 1999 source file)

- **Save files** go to `savedGames\<name>` through an LZH-compressed stream (0x555cb8 save, 0x555e24 load). The format version
  number is **22**; a different version gives "Cannot read saved game, wrong version" (0x556570). Layout details:
  `SAVEGAME_FORMAT.md` (1.004 addresses there).
- **Starting a campaign** (0x555634): the game executes `campaign\<name>\campaign.cs` (training: `training\campaign.cs`) by
  setting `$temp` to the path and evaluating `exec($temp);`. The script must define exactly one `Campaign` object: otherwise
  "Error: file "%s" multiple Campaign defin(itions)" or "... missing Campaign defini(tion)". The pilots the script defines are
  then taken over by the save game.
- **Default campaign definition** (0x556a18): when no campaign is installed the game evaluates the text
  `Campaign campaignInfo { usePlanetInv = t(rue) ... }` itself; errors: "Error: multiple Campaign defintions" (sic),
  "Error: could not install Campaign defint(ion)" (sic).
- **`usePlanetInv`** (0x555ef8): for every vehicle file `*.fvh` (resource search path first, then `vehicles\*.fvh`), the game
  either keeps the file's bytes in a save slot (usePlanetInv false) or loads, checks and unloads the vehicle through the vehicle
  lab (usePlanetInv true).
- **`$mission::` variables survive a save** (0x557030 / 0x557100): saving collects every variable matching `$mission::*`
  (name and value, as strings); loading first evaluates `deleteVariables("$mission::*");` and then sets each saved pair again.
  So a campaign script can keep state across a save/load in `$mission::` variables, and only there; any other `$mission::`
  variable set before the load is deleted.
- **Pilot file names** (0x553650): 8.3 names built from the pilot id: 3+4 digits (`%07d`) for Cybrid pilots, 4+4 digits (`%08d`)
  for the others. Cybrid is decided by comparing the current race text with the tag text `IDSTR_RACE_CYBRID` (tag 0x1fe2f).
- **Pilot fields read from the pilot definitions** (the ten floats at pilot +0xf0..+0x114, in the order of the `DatPilot_hu.cs`
  field list): skill, accuracy, aggressiveness, activateDist, deactivateBuff and five frequencies (trackFreq, fireFreq, LOSFreq,
  orderFreq, one more). [names 0.4]
- **Pilot experience** (0x5537f8, 0x553808): the rank score is **2 per combat drop + 1 per kill**. New score points raise the
  pilot: skill and accuracy **+0.02 per point, up to 1.0**; trackFreq **-0.05 per point, down to 0.2**; fireFreq **-0.05, down to
  0.4**; LOSFreq **-0.05, down to 0.2** (it uses fireFreq's rate); orderFreq **-0.2 per point, down to 2.0**.
- **Rank names** (0x5539d8): from the score through the tag dictionary: Cybrid pilots use tags 0x20058-0x2005e, everyone else the
  `IDSTR_REP_*` names 0x1febe-0x1fec4 (Novice ... Legendary). **Skill and accuracy words** (0x553bb0, 0x553af0): in 0.2 steps
  through `IDSTR_SKILL_POOR` ... (tags 0x1fec8-0x1fecd).
- **Inventory**: a campaign holds ten inventories (one per planet or campaign stage, 0x1530 bytes each, tag ids from a table of ten
  in the save data); each has four arrays (components, weapons, vehicles, ... [guess]) with set/add operations where index -1
  means "every entry" (0x554ad4-0x554ba4).
- **Error dialog text** (0x555c40): load/save errors set the console variable `Dlg::Error` to the tag text plus the Windows error
  text. **Debug dump** (0x555ab0): prints "Save Game Image:", name and directory, "SaveGame::File not yet initialized" when empty
  (the retail text spells "Encyclopeida").

## 2. AI orders inside the vehicle (0x4abbe0-0x4ad8a8; adds to `AI_ORDERS.md`)

- **Order types are bit masks** in the order event (IssueOrderEvent, type 0x464, 52 bytes; fields: play acknowledgement sound,
  order mask, target object id, parameter). The vehicle's handler (0x4abca8) dispatches on the mask [names 0.3-0.6, from the
  names the campaign scripts pass to `order()`]:

  | mask | order | mask | order |
  |---|---|---|---|
  | 0x1 | Clear | 0x400 | Acknowledge |
  | 0x2 | Attack | 0x4000000 | MakeLeader |
  | 0x4 | Guard | 0x8000000 | HoldFire |
  | 0x8 | Formation | 0x10000000 | HoldPosition |
  | 0x10 | Speed | 0x20000000 | Cloak |
  | 0x20 | Retreat | 0x40000000 | UseActiveRadar |
  | 0x40 | Rotation | 0x80000000 | ShutDown |
  | 0x200 | ZigZag | | |

- Attack, Guard, Formation, Retreat and Rotation **push an order object** on the vehicle's order stack (Attack 0x1c bytes,
  Guard 0x28, Formation 0x18, Retreat 0x28); Clear empties it; the others set a flag or a value at once (HoldFire, HoldPosition,
  Cloak, UseActiveRadar, ShutDown, ZigZag, Speed). Parameter: a position for Guard and Retreat, 0/1 for the flag orders.
- **Script callbacks fired from here**: arriving at a navigation point calls the vehicle's script with (vehicle id, waypoint
  number) (0x4abc30, `onLocalNavigationArrived` [carried name]); becoming leader (MakeLeader with a non-zero parameter) calls the
  vehicle's script with the vehicle id (0x4ac3bc). Through `vehicleEvent::executeScript` 0x47868c.
- **Attack manoeuvres**: a global table of manoeuvre zones (0xc0 bytes each) is looked up by names `Att%i` (0x4ace84).
- MakeLeader moves the vehicle to the front of its group and clears the flag on the others.

## 3. Key mapping commands (InputConfig plugin, retail callback 0x40ca3c)

Your command reference already has the usage texts (`icDefaultButtonAction`, `icDefaultAxialAction`, `icEchoDefaultActionTable`,
`icNewActionMapType`, `icActionAllowed`). From the code: an unknown action tag prints "invalid action tag"; the axial range
type is one of `linear`, `squared`, `cubed`; `icEchoDefaultActionTable` prints one line per action as
"%s num: def button: %d: def axial: %d"; `icNewActionMapType` refuses a name that exists ("%s already exits", sic). The same code
range holds a second plugin, **DatabasePlugin** (`dataStore`, `dataRetrieve`, `dataRelease`, callback 0x40f51c). Reconstruction of
this file is in progress; more facts may follow.

## 4. HUD timers (HudMtrTimer, 0x525bac-0x526708)

The HUD timer meter keeps **three timer slots** (a file-level array of three 0x10c-byte entries) and is driven by a network event
(HudTimerEvent: pack 0x5269b0 / unpack). So at most three HUD timers exist at once [inferred from the array size].

## 5. Commands your reference marks `name_in_1000 = n` (154 names; checked 2026-11-20 against every exe in our builds folder)

- **`Ted::` terrain-editor commands (84): corrected by your R-016 sweep (2026-11-20).** In 1.000 the `Ted::` names ARE callable: 35 printed a usage text with the prefix ("Ted::assignMatList: < material list file >"), 29 ended the dedicated server process, 1 ran, 8 were not called. Our first answer ("registered without the prefix") came from a search for whole strings; the prefixed names sit inside longer usage strings. Whether the bare short names (`setBrushDetail`) also work is untested. Your server/client/hosted runs agree: the 9 `Ted::` names we listed as absent answer "unknown command" in all three modes, the other 75 are known. Why the search missed them (2026-11-21): the exe holds the strings `Ted::` and `%s%s`; TedPlugin builds each command name at run time from the prefix and the short name, so 43 of the names exist nowhere in the exe as text. Note for you: 29 `Ted::` commands crash a dedicated server when called without the editor.
- **`ME::` (29), `LS::` (17), `Popup::`/`PopupButton::` (5) and 10 plain names** (`appendSearchPath`, `convertSpaces`,
  `defineKey`, `ignorePlayer`, `isEqualIP`, `loadSky`, `reCalcCRC`, `regEqual`, `resetUpdateRegion`, `unFocusCamera`): absent in
  1.000; their names appear only in the 1.004 Action Pack exe (Aug 1999), so they came with the Action Pack (the mission and
  landscape editors).
- **`MissionObjectList::` (9):** in neither exe as names (`ExpandToObject` nowhere); a 1.000 script cannot call them.
Per name: `name_in_1000_answers.csv` if you want it as a table (ask; it is not on the export list yet).
