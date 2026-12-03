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
- **Script callbacks fired from here**: arriving at a navigation point calls the vehicle's script with (vehicle id, the
  number the arrival event carries; the lab's R-021 run on 1.003r got a drop point object there, so it is the id of the object
  arrived at, not a waypoint count: our field name "waypoint" is a guess) (0x4abc30, `onLocalNavigationArrived` [carried name]); becoming leader (MakeLeader with a non-zero parameter) calls the
  vehicle's script with the vehicle id (0x4ac3bc). Through `vehicleEvent::executeScript` 0x47868c.
- **Attack manoeuvres**: a global table of manoeuvre zones (0xc0 bytes each) is looked up by names `Att%i` (0x4ace84).
- MakeLeader moves the vehicle to the front of its group and clears the flag on the others.

## 3. Key mapping commands (InputConfig plugin, retail callback 0x40ca3c)

Your command reference already has the usage texts (`icDefaultButtonAction`, `icDefaultAxialAction`, `icEchoDefaultActionTable`,
`icNewActionMapType`, `icActionAllowed`). From the code: the text "invalid action tag" is in the exe beside `icActionAllowed`'s usage line, but no code path that prints it
was found (corrected 2026-11-22 after the lab's R-021 run: `icActionAllowed(12345)` printed `must first call icNewActionMapType`
before any map type, then nothing, and returned true); the axial range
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

## 6. What scripts cost in the interpreter, and what an AI vehicle does per tick (2026-11-21, for the lab's large AI battle tests)
From the retail 1.000 code (the console files are part of the byte-identical relink: eval 0x5d6424.., dictionary 0x5d4d5c..,
string table 0x55d7c0..; the AI functions were reconstructed on 2026-11-21, names are guesses unless marked).
- **Scripts are parsed once into a tree and the tree is walked at every run** (no re-parse per call, no compilation).
- **Every value is a string.** `if (x)` evaluates `x` to text, compares it case-insensitively with "True", then runs `atof`. Confirmed in the game by the lab (R-028, `engine_facts.csv`, 2026-11-22): "abc", "False", "0" and "" are false; "True", "true", "1abc" and "0.5" are true. Note the difference to `==`: `"1abc" == true` is false (the lab's EqTrueStr rows). A
  comparison of two expressions the parser could not type as numbers evaluates both to text and tests each for "True"/"False" and
  digits before `atof` or `strcmp`; numeric literals on both sides skip that.
- **`@` (and the comma form, which inserts `_`)** writes into the evaluator's buffer and runs `strlen` over the left side: the cost
  grows with string length; there is no allocation per `@`.
- **A function call** evaluates all arguments to text, looks the name up in the global dictionary (15 buckets at the start, grown
  to 4n-1 when the entries pass 2x the buckets), pushes a local frame (reused, reset on return) and assigns each argument as a local.
- **Arrays are names.** `$a[%i]` builds the text `a` + the index, interns it in the global string table and looks that up as an
  ordinary variable (`[%i, %j]` joins with `_`). The string table has no remove function: every distinct element name ever used
  stays in memory until the game exits, and each element is its own global variable. Indices that keep rising (object ids,
  counters) grow memory for the whole server run; a fixed index range does not.
- **AI per vehicle, per server tick** (`aiTick` 0x47b56c, called from Tank::tick and Herc::tick; server only, flagged vehicle with
  a pilot, mode 0, after mission start): seven reaction timers (Tribes DeltaTimers at Vehicle +0x878, periods from the pilot record
  with random jitter, set by `Vehicle::loadAIData` 0x47b0bc, retail name) trigger target update, visibility, target part and aim,
  fire, maneuver (0x4ad060), a nearby search and voice lines. The nearby search (0x47ba48) asks the container database for objects
  (mask 0x21400100) within 40 units and, on a hostile one, pushes an Attack order and runs a script event with its id.
- **Script callbacks per AI vehicle** (names set by the mission script, kept at Vehicle +0x33c..+0x370): onAdd, onAttacked,
  onEnabled, onDisabled, onDestroyed, onArrived, onNewLeader, onNewTarget, onScan, onSpot, onTargeted, onMessage, onAction; each is
  a full script function call through `vehicleEvent__executeScript` 0x47868c (retail name; server only). The script cost of a large
  battle scales with AI count x callbacks per AI x the work in each handler.
- Each pilot loads four Bayes nets (`.dtb .dtf .sae .bay`); the retreat and fire decisions evaluate them on the timers. No hard
  cap on the AI count has been found in the code; limits and timings need the in-game increments.
- **Reading the lab's engine facts (2026-11-21, from_lab/ENGINE_FACTS_FOR_RECONSTRUCTION.md):**
  - *`False` from setPilotId, order and others is the interpreter's default, not an answer:* a C++ console callback that returns
    nothing (NULL) is printed as "False" by the function-call node (eval, retail-identical). It says nothing about success.
  - *`setPilotId(v, 1)` / `(v, 13)` ending a 1.000 server:* `Vehicle::loadAIData` 0x47b0bc (retail name; byte-exact in the relink)
    takes pilot ids 1..15 from a fixed table and reads a field of the record without a null test. That table (0x74c16c) is the
    single-player campaign SQUAD: it is written only by the squad screen (GuiSquadController 0x503d40, 0x503fb4) and read by
    PlayerManager::refreshSquad and the profile, recruit and single-player menus. Map-defined `Pilot` blocks go into the list
    0x74c0ac, which loadAIData searches only for ids outside 1..15. So on a dedicated server ids 1..15 always hit an empty squad
    slot and the server reads through a null record, whatever the map defines; 0 and 16 and up are safe. The lab's sweep on 1.000
    (2026-11-21_pilotsweep1000): ids 1-15 each end the server, also 5 and 12 with map Pilot blocks of those ids; 0 and 16-30 do not.
    (Our first prediction, "a map block for the id avoids it", was wrong; the lab's test showed it.) Confirmed on pure retail
    1.000 without mem.dll (2026-11-21_pilotsweep1000_nomemdll): ids 1-15 end the server, 0 and 16 do not: the fault is the exe's own.
    For map AI: give Pilot blocks ids of 16 or more.
  - *The seven timers:* five periods are the pilot record's values x a random 0.9..1.1; the nearby-target search runs every 0.3 s
    (fixed), the voice-line timer about every 15 s (x 0.9..1.1); each timer starts at a random phase.
  - *Client crash offsets 0x0024f94f / 0x0024f968:* in the 1.003r community client, which this project does not hold; with that
    exe (a drop from the lab or the archive) they can be mapped to a function. Not mapped against 1.000: the layouts differ.
  - *Why a crashed 1.000 server leaves no Windows crash record (lab section 9):* the game installs its own unhandled-exception filter
    (`ESMain` 0x4019ac: `SetUnhandledExceptionFilter(0x401968)`). The filter calls 0x569d90 on the global at 0x757818, destroys the
    two global objects at 0x6c3bdc (the ESCSDelegate instance: set in its onAdd 0x45e57c, cleared in its destructor 0x4605e4) and
    0x6c3bd8 through their virtual destructors, and returns 1 (`EXCEPTION_EXECUTE_HANDLER`): Windows then ends the process
    without its crash reporting, so no event-log or WER record. A server ended by an access violation (setPilotId 1..15 without a
    Pilot block; probably the newObject forms too) therefore just stops, with the console's last line the one before the call. The
    client crashes the lab logged are the 1.003r client, whose filter (if any) is not this one.
  - *Which way that filter ends the process (lab question, 2026-11-22; run 2026-11-22_silentexit1000 recorded no silent-exit event):*
    the exe never ends the process itself on this path. From the exe: (1) the Borland runtime's base exception frame (handler 0x6a6f5c,
    CW32MT.LIB, linked into the chain at fs:[0] by 0x6a7010/0x6a9700) is the last frame of the program; for a fault that is not a
    C++ exception it calls the Windows API `UnhandledExceptionFilter` (import thunk 0x6b3250; this is its only caller) and returns
    that function's result unchanged as its own answer to the exception dispatcher. (2) `UnhandledExceptionFilter` calls the game's
    filter 0x401968, which unloads Glide, destroys the two globals and returns 1. (3) The runtime frame therefore returns 1, which as a
    frame handler's answer means "continue the search": the dispatcher goes on to the frame Windows itself put under the thread's
    start. The exe's only `ExitProcess` callers are `Phoenix_Assert::process` 0x55b51e and the runtime's exit routine 0x6b2158; it
    does not import `TerminateProcess`. What follows is Windows' behaviour, not read from the exe (so: to be tested): the thread-start
    frame calls the unhandled-exception filter again (the game's filter runs a second time; its two globals are now null), gets 1,
    and its handler ends the process from inside with the exception code, by a direct system call rather than through `ExitProcess`.
    That would explain an exit that the silent-exit monitor does not see. Test: the server's exit code should be 0xC0000005
    (-1073741819), not 0 or 1. A record of the fault needs something that sees the exception before any filter (a debugger-style
    first-chance monitor); the crash-report settings act after the filter and will stay empty.
    **Tested by the lab, 2026-11-22** (run `2026-11-22_exitcode1000`, retail 1.000, dedicated, nobody joined; the lab's FINDINGS):
    the server that ends at `setPilotId(new Herc 33, 1)` left exit code 0xC0000005 (-1073741819); the control (id 16, stopped by
    `taskkill /F`) left 1; Windows recorded nothing for the first, as before. The exit code is as predicted; which code inside
    Windows ended the process is still our reading, not shown by a run.
    **The fault itself, 2026-11-22** (the lab's first-chance record, run `2026-11-22_faultdump1000`: read of address 0x34 at
    0x47b107, EDI = 0, bytes `8B 47 34`; stack through 0x47b0ba and the Herc plugin's command function 0x4a5268). 0x47b107 lies
    in `Vehicle::loadAIData` (0x47b0bc, retail name, byte-exact in the relink), called by the function that stores the pilot id
    (0x47b0a8). What that code does: for a pilot id from 1 to 15 it takes the pilot record from a table of fixed slots and at once
    reads the record's volume name (offset 0x34) without testing whether the slot gave a record; an empty slot gives a null
    record, hence the read of 0x34. For id 0 and for ids of 16 and more it searches the list of pilot records instead and
    tests the result, so an unknown id there does nothing. This is why ids 1-15 end a 1.000 server and 0 and 16-30 do not.
    Which script call fills the fifteen slots is not read yet (the lab saw that a map `Pilot` block for ids 5 and 12 does not).
  - *The two 1.003r client crashes (c0000005 at module offsets 0x0024f94f and 0x0024f968):* both are the texel read `mov al, [esi]`
    of the inner loop of `_GFXRenderSpanUVS`, the software renderer's non-perspective textured shaded span filler (Tribes Dgfx
    assembly `rn_nptex.asm`; retail 1.000 0x63ca27, the identical loop at 0x63cc8b; in the 1.003r client 0x12cbc higher, around
    0x64f947). The read walks outside the texture. So the client was drawing in SOFTWARE mode when it crashed; whether the crash
    belongs to the software renderer can be tested by running the same ramp with the OpenGL or Glide renderer. (Exe from from_lab,
    sha256 7dde1c9c..., kept in data/inbox_picks/from_lab/; never run here.)
  - *1.003r is retail plus community patches at run time:* the lab's installs load `mem.dll`, which is **MemStar** (2021 community
    DLL, "Copyright (C) 2021 Starsiege Players Community", initial versions by NoFix and floodyberry; MSVC 14.28, 2021-07-01). It
    changes the game while it runs. **Retail 1.000 loads it too:** the 1999 game has a pluggable memory manager. Its operator new,
    new[], delete and delete[] (0x448474, 0x4484b8, 0x448508, 0x44854c) call 0x448398, which on first use does
    `LoadLibraryA("mem.dll")` and, when the DLL is there, takes `MS_Malloc`, `MS_Free`, `MS_Realloc`, `MS_Calloc` from it
    (GetProcAddress) for every allocation; without the DLL it sets a flag (0x71e4d8) and uses its own allocator. MemStar exports
    exactly those four names, so any 1.000 or 1.003r folder holding mem.dll runs MemStar. The lab's check: appendSearchPath on
    1.003r gives the same result without mem.dll (run 2026-11-21_files_nomemdll). For a pure 1.000 result, run without mem.dll.

## 7. Terrain verification: "Could not verify Terrain: %s" (2026-11-22, for the lab's test R-018 c)
Read in files that are byte-exact in the relink (`SimTerrain::onAdd` retail 0x56d61c, the terrain's CRC routine, the resource
manager's CRC function, the terrain block list, the packet stream loop near 0x66e270). One text serves two checks:
- **Server (the terrain object is not a ghost), at mission load, when the terrain object is added.** It computes the CRC of its
  own terrain files and keeps it to send. It compares with nothing: changed contents are accepted. The text is set only when a
  file cannot be found through the resource manager (the grid file, one of its blocks, or the material list); the add then fails.
  Nothing in the code read sends or prints the text on this path; what a dedicated server's console shows is not known.
- **Client (ghost), at a join, when the terrain ghost arrives.** The server's 32-bit value comes with the terrain's first update.
  The client computes the CRC of its own files and compares; a difference or a missing file sets the text and the add fails
  **before the terrain is loaded**. The ghost manager stops, and the packet stream hands the text to the client-server
  delegate's connection-error function on the client. That delegate (`ESCSDelegate`, 0x45c838-0x4609f0) is not rebuilt yet: what
  the player sees (console line, dialog, back to the shell) is what a run would add. The text comes from the client's exe.
- **What the CRC covers**, in this order, as one running CRC over each member's bytes as they lie in the volume (or loose
  file), read raw: (1) the grid file the mission's terrain names (`.dtf`); (2) every block of its block list, members named
  `<grid file base>#<id>.dtb`; (3) the material list the grid file names (`.dml`, usually in another volume). The volume's own
  header and directory are not covered. The grid file is also parsed (for its block list) before the comparison; the blocks
  are not.
- **Seen in the game, 2026-11-22 (the lab, R-018 c; server retail 1.000 with one name-padding byte changed, client the 2021
  exe 1.003r with the original file):** the server alone loads and runs as before and prints nothing about the terrain. At the
  join the server logs the JOIN and, under a second later, the DROP (`player::onAdd`, `player::onRemove`, no `onMissionStart`);
  the client is back in the multiplayer shell with a box titled ERROR, the text "Could not verify Terrain: DM_Impact.ted.dtf"
  and an OK button; no console line on either side carries the text. So the delegate's connection-error function shows the
  text in a dialog and leaves the game (as seen on 1.003r; a 1.000 client was not run).
- **A byte that is checked and harmless:** a block's 16-byte name field. Stock `dm_avalanche.ted.vol` (630,725 B): member
  `DM_Avalanche.ted#0.dtb` starts at file offset 0x3bc with `GBLK`, its size and version 5; the name `block-0` is at 0x3c8, its
  terminating zero at 0x3cf, unused padding 0x3d0-0x3d7. The heights behind it are compressed (version 4 and later): not there.


## 8. How the `Control::` commands find a control (2026-11-22, for the scripting project's S-009)

Code read: the SimGui plugin's command callback 0x5c1584-0x5c25d8 (`Plugin::consoleCallback`), its lookup 0x5c1488 (`findControl`,
name a guess, 0.8), `Control::onAdd`/`setTag`/`onNameChange` (0x5b92e0 file), the two sets made at start (0x58bf50 file), the
string table (0x55d7c0) and the interpreter's call of a command (0x5d6424 file). All are byte-exact in our relink.
Commands covered: `Control::performClick`, `getValue`, `getVisible`, `getActive`, `getText`, `TextList::Clear` (one argument) and
`Control::setValue`, `setVisible`, `setActive`, `setText`, `TextList::AddLine` (two arguments).

- **The lookup.** The first argument is read as a number first (C `atoi`): if it gives a non-zero number, the control is looked up
  **by tag**; otherwise **by name**. So `Control::getValue(1234)` and `Control::getValue("1234")` are tag lookups, and a name that
  begins with digits (`"2ndList"`) is taken as tag 2. A name cannot be found if it starts with a non-zero number.
- **Where it looks.** Not in the canvas or the top window: in two global sets of the **client** sim manager, `NamedGuiSet` (every
  control that has a name; it joins when it is added or renamed) and an unnamed tagged set (every control with a non-zero tag).
  So a control of any loaded GUI can be found, also one of a dialog or screen that is not shown, as long as the control object
  still exists (a deleted control leaves the sets). The **first** match in the order the controls were added wins; two controls
  with the same name or tag: the older one is used.
- **Names are not case-sensitive** (both go through the string table, which is case-insensitive by default): `"GroupList"` and
  `"grouplist"` are the same control. A tag must match exactly.
- **Not found:** nothing is printed; the command returns an empty string (`""`), for the getters and the setters alike.
- **Returns when found.** `performClick`: `""` (it sends one mouse-down at the control's top left corner, not a mouse-up).
  `getValue`: the control's own value text; a control class without one gives `"False"` (the command returns no string and the
  interpreter turns that into "False"). Classes with a value we have read: SimpleText (and its kin), TextList, the test check
  box and radial; ProgressCtrl takes a value but gives none back. `getVisible`: "True"/"False". `getActive`: "True"/"False"
  ("False" also for a control that is not an active control). `getText`: the text of a text control, `""` for any other.
  `TextList::Clear`: "True" (also when the control is no text list, which is then left alone). Every setter returns **"True"**
  once the control is found, also when the control is of the wrong class and nothing changed (`setText` on a non-text control,
  `setActive` on a non-active one). `setVisible` changes visibility only (no redraw request of its own).
- **Wrong argument count: the two usage lines.** A one-argument command with the wrong count prints `<command>(control);` and
  then runs on into the two-argument part, so: with **two** arguments it does the lookup and returns "True" (or `""` if not
  found) and changes nothing, `Control::getValue(c, x)` prints `Control::getValue(control);` and returns "True"; with **no** or
  three or more arguments it also prints `<command>(control, value);` and returns "False". This is why the lab's sweep shows both
  usage forms for the getters. A two-argument command with the wrong count prints only `<command>(control, value);` and returns
  "False".
- Every command returns "False" before anything else if the plugin has no sim manager (not met in a running game).

## 9. Text format control codes in GUI text (`<S#>` and the rest; 2026-11-22, with S-009)

Code read: `TextFormat::formatControlString` 0x5b7710-0x5b8ec4 (name from the 1.004 symbols' class, 0.8), byte-exact in our relink.
Your reading of the Dynamix comment in the stock `sim.strings.cs` is right; the details as the exe has them:
- A code is `<` letter argument `>`; letters are not case-sensitive. `<<` draws a `<`. A `<` with no `>` after it ends the
  formatting.
- `<S#>` line spacing: each new line moves down by **#/2 times the font height**; default 2 (single spacing), `<S1>` half, `<S4>`
  double. Retail 1.000 clamps it to at least 1 (`<S0>` acts as `<S1>`; Tribes' form of this file clamps to 2).
- `<Y#>` (not in the Tribes form): moves the current line **up** by # pixels.
- `<N>` new line (also clears past a bitmap's bottom). `<J>` justify: `<JC>` centre, `<JR>` right, anything else left.
- `<F#>` font number 0-9 (clamped; a number with no font loaded falls back to font 0).
- `<L#>` / `<R#>` left / right margin in space widths.
- `<V` name `>`: the text after the V is looked up as a console variable and the code is replaced by its value when the text is
  formatted (whether the name is written with or without `$` was not read).
- `<B` bitmap `>`: at most 8 bitmaps per text; padding `<Bx,y:name.bmp>` (default 4 pixels each side).

## 10. `dumpDamage(%vehicle)`: what each line means (2026-11-22, from the class run of Damage/ESDamage)

Code read: the HercPlugin case 0x4a83c0 and `Damage::dump` 0x463648 (name a guess, 0.6), byte-exact as a function but not yet in
our relink (its file's second part is a draft). The command takes the vehicle's damage object and prints **one line per damage
part**, in the order the parts were built from the vehicle's data:
- `<part>: <health %> (<health>/<max health>)`: format `%s: %4.1f%% (%3.0f/%3.0f)`; the percent is health / max health x 100.
- A part that carries armor adds `, armor: <armor %> (<armor>/<armor limit>)` (format `armor: %4.1f (%3.0f/%3.0f)`): the
  "Armor total" the lab's damageObject/healObject runs read is this pair.
- `<part>` is the part's string tag when it has one, else the name of its shape node (one of 55 built-in part names), else
  `unknown` (IDSTR_UNKNOWN 00130167, Gui.Strings.cs).
- A second routine beside it (0x46375c) builds a "   contains: armor , <part> , ..." text for each part but prints nothing and
  nothing calls it in retail 1.000 (xref: 0 callers): no command shows that list.


## 11. Joining a server, server queries and the ping reply (ESCSDelegate, 2026-11-22, class run escs)

Read from the ESCSDelegate code 0x45c838-0x460a44 (Tribes counterpart FearCSDelegate; names are guesses). **Not all of it is byte-exact
yet** (17 of 44 functions exact, 3 in our relink: findTransport, expireBans, findBan); the rest is our reading of the retail code, as
behaviour. The community's ping-reply layout (darkstar-query-go) agrees with the code on "es3a", the status bits from bit 0
(password, dedicated, drop-in, mission started, dynamix, wonnet), the 10-byte version and the host name; the code shows the
header byte 0xfd and the player and max-player counts beside it.
Connection protocol (server answers a client's connect request; "es3a" is the 4-byte tag, "V 001.000r" the version string):
- Client connect request (simConnect, packet through DNet connect): "es3a" (4 raw bytes), version string, $client::Password (max 22 chars), a flag +
  (when $client::Vehicle names a saved vehicle: 8-bit size and the vehicle bytes), then three bytes: number of vehicle definitions, weapon definitions,
  component definitions, then $client::Name and $client::SquadName (max 22 chars, "no name" when unset), $client::Team (byte, default 0),
  $client::autoDrop (flag, default true). A LOOPBACK address switches $pref::PacketRate/PacketSize to $pref::LoopbackPacketRate (30) / LoopbackPacketSize (1024)
  until onGhostAlwaysDone restores them.
- Server rejects (rejection text shown in Error.dlg): not a server; wrong tag; wrong version; server full ($server::MaxPlayers reached);
  "Invalid Password" (skipped for addresses starting "COM"); "no drop in progress" ($server::DropInProgress false and the mission started); a different
  number of vehicle/weapon/component definitions; a banned address ("You have been banned from this server for %d minutes.").
- Accept reply: manager ids, mission name, $server:: limits (MaxPlayers default 8, SpawnLimit, FragLimit, TimeLimit clamped to 1-1440 min, TechLevelLimit,
  CombatValueLimit, MassLimit, TeamCombatValueLimit, TeamMassLimit as floats), TeamPlay, DropInProgress, AllowMixedTech, the team mask
  (AllowTeamRed 4, Yellow 1, Blue 2, Purple 8; 0xf without team play), FactoryVehOnly, map view offset (-4096, 4096), the hostility table, then one allowed flag
  per vehicle/component/weapon definition sorted by id (restricted vehicle ids 0x1d 0x28 0x2a-0x2d 0x85 0x86 0x89 0x8a are forced off on the client).
- Console variables set/read: Dlg::Error / $Dlg::Error (error text), Gui::OnErrScreen (a script evaluated on rejection), $Gui::PlayingDemo,
  $Gui::LoadedSavedVehicle, $Gui::RebuildMap, Gui::AllStaticsGhosted, $Gui::ServerCreated, $Gui::AbortCampaign, recorderFileName (a recording stream when set;
  reset to "" on accept), Version (defaults to the version string), $Inet::Master1..3 (master servers, polled in turn on a ping timeout).
- Script text evaluated: cdAudioStop(); clientCursorOff(); clientCursorOn(); GoToShellRes(); InitQuickChat(); deleteServer(); missionObjStatus() (the result
  "ALL_COMPLETED" with a debrief cinematic starts the pre-debrief playback), setHudTimer(-1,1,"",1) .. (...,3) when the ghosts are done.
- Query packets (onGameInfoPacket): 3-byte 'p'/'r' probes are answered with 'q'/'s' + the two bytes + 'r', "Starsiege", the version, host name ($server::HostName
  or the "no name" string, 22 chars), flags (password, dedicated, drop-in, mission started), player count, max players, team play; 'r' adds mission, CPU speed
  (2 bytes), factory-only, mixed tech, limits and as many (name, team) pairs as fit in 1400 bytes.
- Game info packets (getGameInfo/gotGameInfo): "es3a", version, host name, game type 1, mission, status flags (bit 0 password, 1 dedicated, 2 drop-in,
  3 mission started, 4 $server::dynamix, 5 $server::wonnet), CPU speed, mode byte (2 team play, else 1), limits, players (name, team, vehicle id).
  Ping reply (getPingInfo): 0xfd, player and max counts, name area "es3a" + status byte (same bits) + 10-byte version + 16-char host name.
- kick(playerId, reason): server only ("not a server" otherwise); sends the reason (default text when empty) in the disconnect and removes the player;
  the non-virtual 0x460180 additionally bans the stream's address for the given minutes (negative minutes: nothing). No caller of 0x460180 was found
  (xref: 0 hits): it is reached from a table or a script handler of another file.
- gotMasterServer: the master's first packet carries its newest version string in the message of the day; a newer one shows the "newer version" priority message,
  and the rest of the message (after the 10-byte version) is shown with "Message of the day from <master>".

## 12. The scoreboard: where its rows come from (2026-11-22, for the lab's L-009)
Read from the reconstructed PlayerManager functions (retail 1.000; each byte-exact or `functional`, `tables/functional.csv`) and the
raw retail code of the scoreboard control. Function names are guesses unless marked.
- **`serverInitScoreBoard()`** (ESBasePlugin case at 0x4b0bc8): only with the server focused ("focus server first") and a player manager
  ("could not locate player manager on server"); it runs the same routine as the player manager's own start (0x41c03c, called from its
  onAdd). That routine clears the board, then reads `$ScoreBoard::PlayerColumnHeader1`, `2`, ... until one is empty or unset, **at most 49**
  columns, and copies the header texts (so they are read **once, at that call**; a later change of a header needs another call). Team
  columns `$ScoreBoard::TeamColumnHeaderN` the same way, **only when team play is on** (a flag the server takes from `$server::TeamPlay`; that link is a guess, 0.6). Then it sends the headers to every client.
  The `...ColumnFunctionN` names are **not** read there: they are read again each time the scores are polled (below), so a script may
  change which function fills a column without re-initialising.
- **`serverResetScores()`** (0x4b0bf2, same two checks): sets every player row's kills and deaths to 0 (0x41d98c). It does not touch
  the column texts.
- **Rows.** A player row is one entry in the player manager's client list. On the server that list grows only in 0x41cd88, the routine
  that also calls `player::onAdd` and runs `motd.cs`, and its only caller is the connection handler (ESCSDelegate::onConnectionRequested,
  call at 0x45cd19); on a client it grows only from the server's player-add event. **So only a connected client is a row: no AI vehicle,
  pilot or made-up player can get one, and no script command adds one.** A row's label is the client's name (and squad) as given when it
  connected; no command found renames it (the console command list has none for a player's name). Team rows are always exactly **four**,
  for the team ids 1, 2, 4, 8 (a table of four in the exe); a fifth team cannot have a row. What a script can do: put an AI's figures into a
  **column** of a real row or a team row (the column function gets the player id or team id and returns any text).
- **When the column functions run.** The client's scoreboard control, each time it is drawn, asks the server for scores **at most once a
  second** (0x4ff490: 1.0 s since its last request); joining asks once more with the headers. On that request the server polls the board
  (0x41c5e4), **at most once per sim time stamp**: for every player row and every player column it reads `$ScoreBoard::PlayerColumnFunctionN`
  (N = column, from 1) and, when it is set, evaluates `fn(playerId);`; for every team row and team column `fn(teamId);` with the ids above.
  An empty or unset function name gives an empty cell. A changed text (compared without case) marks the row; only marked rows are sent,
  to the client that asked. **So the functions run while someone has the board open, once a second per asking client at most, and on
  the server only.** Also at mission end every client is sent the scores once.
- **Limits of what goes to the client.** One row travels as one event of at most **800 bytes**: the cells one after another, each with its
  terminating 0; a cell that would pass 800 is dropped with every cell after it. On the client such a cell keeps the text it
  had before; it is not emptied (lab, R-031 (c), retail 1.000, 2026-11-23: our prediction "empty" was wrong). The column functions
  also run once when a client joins, not only while a board is open (lab, R-031 (d)); a 50th player column is never asked (b). Header texts travel in events of 400 bytes, as many as it
  takes. The text is sent as it is (any characters but NUL); whether the list draws a GUI format code inside a cell was not read.
- **Row order (read 2026-11-22, raw retail 0x4fe864):** the client's list (SimGui::GuiScoreList, one per column) is rebuilt from the
  client's own player list **in that list's order**, which is the order the players were added on that client (join order).
  **No sort**: none of GuiScoreList's functions (0x4fe7b8-0x4ff490) calls a sort or compares cells.
  Team rows: with team play only the teams in play (a mask the client keeps), without it all four; a team row's name cell is the
  team's name string. So a script cannot change the order, and sorting by a column does not exist in 1.000.

## 13. How an AI pilot chooses its target (2026-11-22, for the lab's L-010)
Read from retail 1.000. **Byte-exact code** (in the relink): the timer set-up `loadAIData` 0x47b0bc and the vehicle's reply to a sensor
(0x46caf0, processQuery 0x493). **Raw retail code, not yet reconstructed** (so a reading, confidence given): the chooser 0x47dae4
(`aiChooseTarget`, 1,736 B), `aiUpdateTarget` 0x47d93c, the sensor sweep 0x54d938 and its detection test 0x54d6d0 (class `Sensor`,
contacts `Vector<Sensor::Blip>`, both names from the RTTI table); `aiTick` 0x47b56c is `functional`. All function names are guesses.
- **How often.** Each pilot field is a period in seconds, set once when the pilot is loaded, times a random 0.9-1.1, with a random phase:
  `targetFreq` → target choice; `trackFreq` → target part and aim; `fireFreq` → fire; `LOSFreq` → the line-of-sight flag; fixed 15 s →
  maneuver; fixed 0.3 s → the "nearby" scan below. **`orderFreq` has no effect in 1.000:** its timer is set and never advanced or tested
  anywhere in the exe (confidence 85). An order acts when it arrives.
- **Step 1, the sensor (this is where RCS and "activity" count).** The vehicle's sensor sweeps a box of its mode's `range` around it
  and keeps a list of contacts (position, distance, type, id, team). Each object answers with its RCS (vehicle: the armor's value plus
  the vehicle's own; `type bit 0x4000000` objects ×10) and status flags: shut down, stopped / slow (< 5.5 m/s) / fast, active sensor on,
  camouflage (thermal diffuser), shields up, and two jammer strengths. The detection value is
  `RCS × (base + the sensorMode weights of the flags that are on: shutdown, squat, stop, slow, fast, activ, camo, shld; jam and tjam times
  the jammer strength) × 1000 / (distance + 0.001)`: ≥ 1 seen, ≤ 0 never, between: seen with that probability on each sweep. In one of
  the two modes a ray must also reach the object. **A low-RCS vehicle is never a contact, so it is never chosen** (the Predator runs).
- **Step 2, the candidates** (each `targetFreq`): contacts that are vehicles or turret-like types, of a hostile team (the team table; a
  vehicle with team 0 attacks nothing), not on the pilot's ignore list, **closer than `activateDist`**, or, for the current target only,
  closer than `activateDist + deactivateBuff` (so **deactivateBuff is hysteresis: it only keeps a target, it never adds one**), and not
  fleeing. A vehicle without a pilot record chooses nothing (the chooser returns none at once).
- **Step 3, the score** of each candidate (terms added in this order; d = distance):
  1. proximity `2 × (1 − d / activateDist)` (0 to 2);
  2. bearing `1 − sin(angle off this vehicle's forward axis) / 0.35`: +1 dead ahead, 0 at about 20°, −1.86 abeam, and **+1 again dead
     astern** (sin, not cos: a quirk, confidence 75);
  3. motion: when the target moves, `c + |c|` with c the **world-Y (north) part of its velocity direction**: up to +2 for a target
     moving north, 0 for one moving south or standing. The code rotates the velocity by this vehicle's matrix and dots it with the same
     matrix's forward row, which cancels; probably meant "moving across / along my heading" (bug, confidence 70);
  4. crowding: `1 − n/2` (integer) with n = vehicles already targeting it (not counting this one): 0-1 → +1, 2-3 → 0, 4-5 → −1;
  5. weapons: a weapon array with none mounted → −2; otherwise + (count ÷ a capacity field), integer (0 or 1, confidence 50);
  6. **+1 if it is targeting this vehicle** (it is in this vehicle's "targeted by" list, the one `onTargeted` reports);
  7. line of sight from this vehicle's aim point: clear → `(score + 3) × 1.5`, blocked → −2 (artillery vehicles: always clear);
  8. noise: + random 0-1 × (1 − `skill`) × 2;
  9. +0.5 if it is the current target;
  10. under **HoldPosition**: × 4 if it is the object the vehicle's Navigator points at (the order's subject, guess 0.5).
  The highest score wins (start: the current target's previous score, or −1). A fleeing current target's score decays ×0.95 per choice
  and is dropped below 0.01. **Not read at all: vehicle class, mass, the target's firing, damage dealt or "last attacker"**
  (only "targeting me", term 6). `accuracy` and `aggressiveness` are not in the target choice (they go to aim and maneuver nets).
- **Step 4, orders against the choice.** Without HoldPosition, a winner that differs from the current target becomes a **new Attack
  order** (scripts get the new target; a radio line). **So an `order(v, Attack, X)` lasts only until the next `targetFreq` tick, unless X
  also wins the score.** With HoldPosition the winner is only set as the target (no order is pushed): the vehicle keeps aiming and firing
  at it (aim, fire and maneuver timers still run; whether the hull turns was not read). After the choice a non-artillery vehicle with a
  target evaluates its retreat net: P > 0.6 pushes a Retreat order.
- **The nearby scan** (every 0.3 s, only with no target and not on HoldPosition): the **first** hostile object within **40 m** that is not
  ignored becomes an Attack order at once (no score; script callback, radio line 0x16).
- **Reading of the HoldRelease runs** (prediction, to test): A and B, 60 m apart, each score the other higher than the client 200 m away
  (proximity 1.86 against 1.53 at activateDist 850), and once one targets the other, term 6 (+1) and term 9 (+0.5) lock them together;
  an Attack order on the client is replaced at the next choice (2 s ×0.9-1.1). Tests that would separate the terms: remove B (A should
  take the client); put the client nearer than B; let the client lock on A (+1); move the client north against south (term 3, up to 2);
  put the client dead astern of A against abeam (term 2); change `orderFreq` (no effect expected); HoldPosition with an Attack order on the
  client (term 10, ×4). And: if a vehicle with no Pilot block fights, it got a pilot record from elsewhere (default table, ids 1-15).

## 14. A vehicle's script class and its handlers; vehicle definitions at runtime (2026-11-23, S-016, R-038)
Behaviour read from retail 1.000 code; [E] = read from the exe, not yet seen in the game.
- **Script class.** The mission editor's "Script Class:" field (string tag IDCOMEDIT_ITG_CLASSNAME) is kept per vehicle and saved in
  the vehicle's record in the `.mis` (inside the compressed vehicle data: a raw text search of the file does not find it). In the
  retail missions 1,452 of 3,044 vehicle records carry one (HA1: `convoy`, `patrolA`, `patrolB`, `rebel`; HB1: `impPatrol1`-`5`;
  CC1: `human`, `transport`). `mis_tool.py` shows and edits it as `script_class`.
- **Handler lookup** for each of the 13 vehicle events (onAdd, onAttacked, onEnabled, onDisabled, onDestroyed, onArrived, onScan,
  onSpot, onNewLeader, onNewTarget, onTargeted, onMessage, onAction): first `<object name>::vehicle::onX`, then
  `<script class>::vehicle::onX`, then `vehicle::onX`; the first function that exists wins. Group names are never looked up: a
  handler named after a group works because the vehicles in that group carry the group's name as their class. The names are
  resolved when the vehicle is added and again whenever a mission has started (so renaming a vehicle later changes nothing until
  then) [E].
- **Confirmed in the game by the lab (FINDINGS 2026-11-23: ClassName, NameHandler, ScriptClass parts 1-4, ClassCopy; 1.000, 1.003r,
  1.004 alike):** the object name wins over the script class, and the class over the plain `vehicle::onX`. The handlers are fixed
  when the vehicle is made: a handler defined later, or a `renameObject`, changes nothing. A name given later (`loadObject`'s name,
  `renameObject` on a clone) does not pick the handler; such copies, and clones (a clone has no name), are decided by their class.
  No script command sets a class: only the `.mis` does (ScriptClass part 4); the name given in `newObject()` does pick the handler.
  Every copy a script makes of a classed vehicle (`cloneVehicle`, `storeObject` + `loadObject`, a clone of its wreck) keeps the class
  and its handlers, so a classed vehicle kept in the `.mis` as a template can be cloned (the WAR maps' respawn form,
  `cloneVehicle(%old)`). Many vehicles can share one name and all get that name's handlers.
- **Vehicles in a `.mis` written by a tool.** The game reads a vehicle's compressed record with a read-ahead: a stream cut short by
  even one byte was not created, with no message (the old `mis_tool.py`'s edited Hercs, 2026-11-22). **Corrected by the lab (R-032 (b),
  retail 1.000, 2026-11-23):** three community maps whose one Tank record is in the same shortened form (`h_FiRe_Origins`, `c_FiRe_Origins`
  Drone2, `Pentagon` Drone1) had every vehicle created, the shortened Tank too. So a short stream fails only for some records; a reading
  to check, not done: the read-ahead byte is needed only when the last field's bits run into it, which a Herc record's tail does and
  these Tank records' does not. `mis_tool.py check` reports SHORT for both kinds; the new writer gives the full length.
- **Vehicle definitions at runtime [E].** `newHerc(id, techBase)`, `newTank`, `newFlyer(id)` look the id up first: a new id makes a new
  definition, an existing id is taken as it is, and the field commands after it (as in the `dat*.cs` files) edit that definition.
  No check that the game is still loading was seen. Each process builds definitions from its own scripts.
  **Tested (lab, R-038 parts 1-3, retail 1.000 server, 2026-11-23):** `newHerc(46, "H"); exec(file)` mid-mission works (no error line) and a
  vehicle of the new id can then be made (`newObject`), where an undefined id ends the server. Over a stock id (33): vehicles made AFTER the
  exec take the new values (top speed 10: about 6 m/s against 16); a vehicle made BEFORE keeps its old speed but reads the new name, so
  movement values are copied into the vehicle when it is made and the name is read from the definition each time. A 1.003r client that
  sees a vehicle of an id it never defined hangs (CPU near full, no console line), the server goes on. Part 4 (offline client) open.
- **Flyers** are defined by eleven datFlyer_*.cs scripts (ids 9, 18, 19, 91, 92, 93, 110, 111, 130, 131, 132); no shipped script
  allows one to a player.

## 15. Why a bare word can come back in another case (2026-11-23, for the lab's L-011)
Code read: the string table (`StringTable::insert` 0x55d97c, a file that is byte-exact in the relink) and its callers in retail 1.000
(`xref.py 0x55d97c`: 131 call sites in 80 functions); the scanner `CMDlex` 0x5d7e78 (not reconstructed yet: its two word rules read
as raw code at 0x5d84b3 and 0x5d84e0, the variable rule in the function at 0x5d8650); for the string rule the Tribes scanner source.
- **One table of names for the whole process, compared without case [E].** The engine keeps every name it meets in one string table.
  A word is hashed in lower case and compared without case: when a word with the same letters is already there, the caller gets that
  earlier entry back, in the spelling of the first time. Only a word that is not there yet is stored as written. The table has no
  remove: an entry stays until the process ends.
- **The scanner passes every bare word through it [E, raw code].** A bare word (identifier), a tag word and a variable name (with its
  `%` or `$`) are replaced by the table's entry while the script text is read, with the flag for "compare with case" off. So
  `%v.mark = a;` stores the table's spelling of `a`: `A` if anything entered `A` first.
- **A quoted string is not looked up** (Tribes scanner source; it fits the lab's runs; retail's string rule was not read): it is
  copied as written. `%v.mark = "a";` keeps `a`. To keep a spelling, quote it.
- **Who enters words [E]:** the scanner (every identifier, variable name and tag of every script read so far: stock scripts, GUI
  scripts, the map), the evaluator (the member name of `obj.member`, variable names, the name of each function called), `addCommand`
  (every engine command name), `setVariable`/`getVariable`, `SimGui::findControl` (control names), file readers such as the interior
  reader, and more. So the spelling is decided by the order in which this process met the words. Which earlier use entered `A`, `B`,
  `C` and `f3` was not traced; key and action names are a guess.
- **What it changes:** only the text that a bare word gives as a VALUE (assigned, passed, printed). Names are found without case, so a
  changed case never breaks the lookup of a variable, function, member or object. It shows where the text is printed, saved, or
  compared with case by a script.
- **Not looked at:** why the two values of the `F3` call arrived empty in MixVars (that is not the case question). 1.004 was not
  read; the lab saw the same there.

## 16. The client's chat flood guard (2026-11-23, from the class run of ActionCoordinator; a reading [E], asked of the lab as R-039)

Code read: retail 0x45abe8 (328 B, not byte-exact yet; name a guess, `ActionCoordinator::checkChatFlood`, 0.5), called from the in-game
chat dialog (0x5284bc), the shell's chat control (0x4f5fec) and the action handler (0x459be8, the chat hot keys).
- Three console variables are read on the CLIENT each time a chat is about to go out: `$chat::numConsecutiveAllowed` (default 5),
  `$chat::consecutiveThreshold` (default 5, seconds) and `$chat::mutePenalty` (default 15, seconds). No stock script sets them.
- The object keeps the times of its last chats. While fewer than `numConsecutiveAllowed` are on the list, the chat passes. With the
  list full: if less than `mutePenalty` seconds have passed since the mute began, the chat is dropped; otherwise, if the oldest chat
  on the list is younger than `consecutiveThreshold` seconds, a mute begins now and the chat is dropped; otherwise the oldest time is
  removed and the chat passes. A dropped chat shows the sender the text of string tag `IDSTR_MUTE_CHAT_FLOODING` (0x1ff32) with a
  number in it (the penalty, or the threshold when the mute has just begun) as a local message; nothing is sent.
- So the guard is the sender's own client: a client that raises `$chat::numConsecutiveAllowed` is not limited, and a script's
  `say()` does not pass through it. Not read: what the server does with chat that arrives fast.

## 17. `createSSMutex()`: one client per desktop (2026-11-23, for the lab's L-012; read in retail 1.000)
`createSSMutex();` (the stock `console.cs` calls it for every start that is not `-s`) creates a Windows mutex with the fixed name
`StarSiege`. When the mutex exists already (another client of any version that made it is running) or cannot be made, the game ends at
once with exit code 1, before any window and before any further line of the script. No argument, pref or file changes the name.
Without the call, a second client goes on; it ends later with exit code 0 for a reason not yet read (a clean quit, likely while the
canvas or its display device is made: L-012 (b)).
L-012 (b), read 2026-11-23 after the lab placed the end inside `newObject(simCanvas, ...)`: on that line the exe ends a process with code 0 only through `exit(FALSE)` in `GWWindowClass::registerClass` 0x565728 (a failed `RegisterClassEx`, unlikely in a second process: the class is process-local). A failed `CreateWindow` prints `SimCanvas: error creating GWCanvas` and the script goes on; a fault leaves 0xC0000005; no message loop runs yet, so a posted quit cannot end it. Most likely a DLL in the folder (`mem.dll`, a display wrapper) ends it; test with them moved out.

## 18. The script parser of 1.000 is Tribes' parser with a smaller stack (2026-11-24; exact code [E], `console/code/gram.cpp` in the relink)
The console language's grammar in retail 1.000 is the grammar of the Tribes source: the parser's tables in the exe (4,640 bytes at
0x6f9f4c) equal, byte for byte, those of the parser generated from Tribes' `gram.y`. So what parses in Tribes 1.x parses in
Starsiege 1.000 and the other way round, as far as the grammar goes (the scanner and the functions behind the statements are
separate files). Two differences in the parser itself: (1) its state stack holds 150 entries where Tribes' holds 350 (Tribes 1.3 of
March 1999 already has 350): a script nested or chained deeply enough to need more ends with the parser's message
`Parser stack overflow` and is not run; (2) the grammar has no error rule, in either game, so the first syntax error ends the
parse of that file or `eval` text: nothing after it is parsed.

## 19. First-run detail presets and `IRCDefaults.cs` (2026-11-26, for scripting's S-026 and S-027; read in retail 1.000)
**When (S-026, S-027 a):** `SimGui::SplashDelegate` (its function 0x537ea8, called once from 0x5380cc) tries to open `defaultPrefs.cs`.
If the file **exists**, nothing below happens. If it is **missing** (the first start, or after the file was deleted), the exe:
1. measures the CPU clock (0x460cc4): `rdtsc` before and after a 500 ms `GetTickCount` busy wait, MHz = ticks / ms * 0.001. A CPU
   without `rdtsc` (the exception handler) counts as **166 MHz**;
2. picks a preset from a table of 13 rows {low MHz, upper MHz, preset} (retail 0x6c4468): the first row whose upper MHz is **>=** the
   measured value (the compare is `upper < MHz` = go on). Upper bounds and presets: 66, 94, 110, 125, 140 -> 133; 172 -> 166; 210 -> 200;
   240 -> 233; 280 -> 266; 310 -> 300; 340, 355, 450 -> 333. The "low" column is not read by this code;
3. runs `exec("IRCDefaults.cs");`, then `exec(prefs%i);` with the preset (no quotes and no `.cs` in the format: the console takes the bare
   word `prefs133` as the file name), then `saveDefaultPrefs();`, then resets the console search path (0x460e10 with no argument).
**A 1.000 quirk:** above 450 MHz the loop runs into the table's zero end row, and the preset is **0**: `exec(prefs0);`, a file the game does
not ship, so a CPU over 450 MHz gets no detail preset on its first start (the sliders keep the exe's defaults). Not tested in the game.
**The Options screen** (OptionsDelegate, our rebuilt `optionsDelegate.cpp`, byte-identical in the relink): the **DEFAULT** button
(`IDSTR_DEFAULT_UC` 130443 = message 0x1fd8b) measures the CPU the same way and runs `exec("Prefs%i.cs");` (quoted, with `.cs`) and
`exec("IRCDefaults.cs");`, then reloads sliders, checks and text fields. So IRCDefaults.cs runs on the first start and on DEFAULT only.
**S-027 b, `$IRC::OnInSim`:** the Chat page check box `IDOPT_CHT_BTN_YES_DISCONNECT` (tag 0x2316e) shows `!$IRC::OnInSim` and writes
`$IRC::OnInSim = !checked` (OptionsDelegate::loadChecks 0x53909c). So **OnInSim true = stay connected = DISCONNECT ... : No**; false =
Yes. Host and Join (HostDelegate::onMessage, JoinDelegate) call the IRC client's `disconnect()` when a game starts only if
`$IRC::OnInSim` is false (default false when unset there; loadChecks' default is true on one path, false on the other).
**S-027 c, `$IRC::Server%d` / `$IRC::Port%d`:** read by `GuiIRCConnectControl::onWake` (0x4c183c, the Connect dialog's server list) and
`OptionsDelegate::loadTextFields` (0x53942c); written by `OptionsDelegate::saveTextFields` (0x5396f0, when the Options screen is left).

## 20. `messageBox` texts of 255 characters or more (2026-11-26, for the lab's L-017; read in retail 1.000)
**Path:** `messageBox(client, text)` (ESBasePlugin console callback 0x4afd38, case 0x47) calls PlayerManager 0x41bb3c (our name
`sendPriorityMessage`, a guess), which for each target client allocates a `ServerPriorityMessageEvent` (type 0x465, 0x120 bytes on the
heap: 0x20 of SimEvent and `char message[256]`) and copies the text with `strncpy(message, text, 255)` (retail 0x41bc56: `push 0xff`,
`call 0x6a6a24`, the RTL `strncpy`). `pack` (in the byte-identical relink, `PlayerManager_p1.cpp`) sends `BYTE len = strlen(message)`,
then `len` bytes; the client's `unpack` reads `len` bytes and ends them with a zero (safe: at most 255).
**Why 255 is the first length that fails:** `strncpy` with a count of 255 always writes exactly 255 bytes (a shorter text is padded
with zeros up to `message[254]`) and **never writes `message[255]`**, the last byte of the heap block. A text of 255 or more fills
`message[0..254]` with no terminating zero, so the server's `strlen` runs on into `message[255]` and past the block (whatever the heap
keeps after it: not read, an inference) to the first zero byte, and the result is cut to a **byte**: the length sent is `strlen mod 256`.
- `message[255]` happens to be 0: length 255, the first 255 characters are sent and drawn (the "whole on five lines" runs);
- it is not: `strlen` = 256 + k, the client gets the first k characters: `0001--` = 6 means `strlen` was 262 (k = 0 gives an
  empty box). Never more than the first 255 characters of a longer text reach the client.
**Why one way per run:** the byte is left over from whatever used that heap memory before; a 0x120-byte event freed after it was sent
is handed out again for the next one, `message[255]` keeps its value (no box ever writes it), and what lies after it is the same,
so every long box of that run gets the same length. A different process start lays the heap out differently.
**`localMessageBox(text)`** (case 0x48, 0x41bc94) builds the same event on the stack and processes it at once, with no `pack`:
`message[255]` is stack garbage and nothing cuts the length to a byte, so a 255+ text may be drawn with stray characters after it
(a prediction from the code, not run). `say()` takes another path (not this event). **For scripts:** keep a box at 254 characters or
fewer. Collected for after the reconstruction (`docs/AFTER_RECONSTRUCTION.md` §3b).

## 21. `MissionBriefLoad`, `MissionBriefFlush`, `MissionBriefEcho` (2026-11-27; read in retail 1.000, the code is exact in the relink [E]; function names are our guesses, 0.3)
The mission brief is three kinds of script blocks: one `MissionBriefInfo`, any number of `MissionBriefObjective` and `DropPoint`.
- **`MissionBriefLoad()`** (0x5529fc) does nothing but print `MissionBrief::Info is already loaded, call flush first` when an info is
  loaded or any objective is listed. Otherwise it lists every registered `DropPoint` block, takes the FIRST registered
  `MissionBriefInfo` block as the info (a second one is ignored), and puts each `MissionBriefObjective` block into the primary list
  when its `isPrimary` is true, else into the secondary list, in the order the blocks were registered. It also empties two small
  lists of counts kept beside the brief (their use is not read yet).
- **`MissionBriefFlush()`** (0x552b34) forgets the info, empties the three lists and DELETES the registered blocks of the three
  kinds (registry types 2 = objective, 3 = info, 6 = drop point). After it the blocks must be declared again before a load.
- **A reload without a command** (0x552bc8): when the number of listed objectives (primary + secondary) differs from the number of
  registered objective blocks, the lists are emptied and the load runs again. Called when the objectives HUD dialog is added and
  before each of its renders, when the debrief screen is added, and when the client's connection drops. So an objective block
  declared in mid-mission appears in the objectives dialog by itself; a changed `status` of an existing block needs no reload (the
  list holds the block, not a copy).
- **`MissionBriefEcho()`** (0x552c48) prints, when an info is loaded: `MissionBriefInfo title: %s, dateOnMissionEnd: %d`, then one
  line each ` Planet:`, ` Location:`, ` Campaign:`, ` Short Desc:`, ` Long Desc:`, ` Success:`, ` Failure:`, ` Media:`,
  ` Success WAV:`, ` NextMission:`, ` CinematicRec:`, ` CinematicSmk:`. The last one prints the RECORDING's name when a Smacker
  name is set (a bug of 1.000: it tests one field and prints the other), and an empty text when none is set. Then per primary
  objective `PrimaryObjetive status: %s` (spelled so) with ` Short Txt:`, ` Long  Txt:`, ` Bmp:`; the same with
  `SecondaryObjetive status:` for the secondary ones; then per drop point `Drop Point N: name` (N from 1) and a line with its
  description. With nothing loaded it prints nothing (the lab's sweep of 1.000 saw exactly that).
- **The sound volume of a mission** (0x5528b8; called when the game exits, from the play screen and from the debrief screen): the
  info's `soundVol` names a volume; if it is not open yet it is added to the resource manager. Every OTHER volume that this code had opened, and every other
  entry of a second volume list (its owner is a guess: the network side), is closed. So a mission's `soundVol` stays open until another brief names another volume
  or the brief is gone.
- The planet decides the inventory: the vehicle lab asks the campaign for the inventory named by the info's `planet` field (0x4ef161,
  exact code; the recruit screen reads the same field in our draft of it, not exact). Before 2026-11-27 our headers called that
  field the campaign name: wrong.

## 22. The next campaign mission and the save's list of text pairs (2026-11-28, for scripting's S-028; read in retail 1.000)
[E] = code that is byte-exact in the relink (`SaveGame::write` 0x5561a8, `exportVariables` 0x557030, `importVariables` 0x557100).
The screen handlers (debrief 0x542600, SP main 0x53fc68, Omniweb 0x541678, the command switch 0x4afd38) are read from retail
disassembly and Ghidra's output, not exact code yet. Field names come from the names the engine registers for the script blocks;
function names are our guesses (0.3).
- **(1) The list of text pairs is every `$mission::` console variable [E].** `exportVariables` empties the list, calls
  `exportVariables("$mission::*", ...)` and keeps each name and value. `SaveGame::write` writes it after the campaign block
  (`u32 n; n x (name, value)`). `importVariables` runs `deleteVariables("$mission::*");` and then sets each kept pair again. The
  two samples hold an empty list because no stock script uses `$mission::` variables. No console command reaches the list
  directly, but none is needed: a script that sets `$mission::Anything` has it saved and restored.
  When this happens: the export runs when the debrief's accept button is handled (message 0x233e1, before the slots are compacted and the
  next screen comes up). The import runs when the SP main screen wakes (gated by `$Gui::NoAutoCreate` false and a loaded game),
  just before the next mission's script runs. So a value set during a mission, up to the debrief, reaches the next mission and the save.
  A save made before the debrief carries the values of the previous export.
- **(2) The next mission is read from the live `MissionBriefInfo` block at the debrief's accept.** On message 0x233e1 the debrief copies
  from `gMissionBriefInfo` (0x6e8448) into the save's campaign (`gSaveGame`+0x190):
  `nextMission` (+0x38) to the campaign's `curMission` (+0x20), `scrambleNextMission` (+0x3c) to campaign +0x30,
  `endCinematicRec`/`endCinematicSmk` (+0x40/+0x44) to the campaign's `cinematicRec`/`cinematicSmk` (+0x24/+0x28), and
  `dateOnMissionEnd` (+0x34) to `curDate` (+0xfe78, the old date first goes to +0xfe74). It reads the block as it stands at that
  moment, not a copy made at load. The brief's lists hold the blocks themselves (§21), so a change to the info block before
  `forceToDebrief()` would count. Whether a script can change a field of the already-built block is not read here: the lab's run decides.
- **The SP main screen then runs the mission file named by `curMission`:** it sets `$temp` to campaign +0x20, prints
  `loading mission: %s` and evaluates `exec($temp);` (strings at 0x6e5cf0 ... 0x6e5d0d). `nextMission` is therefore a script file name.
- **`scrambleNextMission`:** the Omniweb screen's continue message (0x1fe2a) goes to `IDGUI_SCRAMBLE` (0x186c3) when campaign +0x30 is set,
  otherwise to `IDGUI_SP_MAIN` (0x186b6). That matches the owner's observation (no campaign screen, no vehicle bay, no save). The
  scramble screen's own path into the mission is not traced here.
- **`campaignInfo` is the script's `Campaign` block** (the exe makes it with `Campaign campaignInfo { usePlanetInv = true; };` when a campaign file has
  none). Its registered fields are `name`, `usePlanetInv`, `scanX`, `encyclopedia`, `curMission` (+0x20), `curDate`, `techLevel`,
  `playerTeam`, `playerRace`, `cinematicRec`, `cinematicSmk` and `campaignEndSmk`. **There is no `nextMission` field on it**, so stock
  `stdlib.cs`'s `campaignInfo.nextMission = %mission;` names no engine field. The field the engine reads is `curMission`.
- **The console command `loadSinglePlayMission` does nothing in 1.000:** it is registered as id 99 (`mov ecx,0x6c9fa4` / `mov edx,0x63` at 0x4af59a), and
  entry 99 of the command switch's jump table (0x4afe7d) is the default, which returns `"true"` (0x4bb71d). The crash on a bare call
  that `SS function.doc` reports may belong to a later build (our 1.004 table puts that command in another case), or the stock script
  function of the same name may have run instead of the command; not checked.

## 23. `damage` and `damageDetail` print a vehicle's damage state; they damage nothing (2026-11-28, for the lab's question under R-058; read in retail 1.000)
Read from the retail command switch 0x4afd38 (Ghidra's output and disassembly: that function is not exact code yet) and from the two
functions it calls, of which `Damage::dump` (0x463648) is byte-exact in our files and `Damage::dumpContains` (0x46375c) is a draft.
The function names are our guesses (0.3); the command names and ids are retail's (registered at 0x4aef17 and 0x4aef2c).
- **`damage` (ESBasePlugin, id 0x12)** takes no argument (the count is not tested). It walks the objects of the manager the plugin
  belongs to, takes the FIRST vehicle whose flag 1 of the word at +0x5d8 is set (our guess: the vehicle this process's player
  controls; the same flag guards client-only code in the vehicle files) and prints one console line per part of its damage object
  (vehicle +0x234): `%s: %4.1f%% (%3.0f/%3.0f), armor: %4.1f` for a part with armor, `%s: %4.1f%% (%3.0f/%3.0f)` for one without
  (name, percent, current/full). No vehicle with the flag: nothing is printed.
- **`damageDetail` (id 0x13)** finds the vehicle the same way and prints, per part, what the part contains (`   contains: armor`,
  `   contains:` and the component names).
- **Neither changes a value.** Both return the switch's default. So "printed nothing and returned True" on a dedicated server is what
  the code does: no object there has the flag. Predicted, not run: on a client in play (or a host), `damage();` prints the player's
  own vehicle part by part; that would be a way to READ component damage in a test.
- **A command that damages ONE component:** none is known. The other damage commands of the same plugin take a whole object or a
  place: `damageObject( targetId, fValue );` and `damageArea( objectId, posx, posy, posz, radius, damage );` (usage texts in the exe);
  `hardPointDamage` (DatPlugin) is a data-file field, not an action. In our 1.004 tables `damage` and `damageDetail` are ids 19 and
  20 (one command more before them): the table `command_handlers_retail.csv` gives the 1.004 ids in `command_id`.

## 24. `$Gui::DebugAI` lifts the 250 m limit on HUD contact name labels (2026-11-28, for the lab's question under R-054; read in retail 1.000, decompile, the code is a draft [D])
- The aim reticle's contact pass (0x51ca50, our name `HudMtrAimReticle::drawContacts`, a guess 0.2) walks the HUD's contact list;
  for each contact that projects on the screen it draws a box, coloured by the contact's kind (five palette entries 0xf0-0xf3, 0xf9).
- A **name label** above the box is drawn when the contact is at most **250 m** away (float 250.0 at 0x51d424), or at **any distance
  when `$Gui::DebugAI` is true** (`getBoolVariable("$Gui::DebugAI", false)`, read once per contact). Nothing else depends on it.
- The label text comes from 0x46fca4 (the vehicle's name, or a tag string; for one vehicle kind the name only toward the viewer's
  own team). Not read: which kind that is.
- So a test at 150 m cannot show a difference (the lab's R-054 runs); one at 400 m should show a label only with the variable set.

## 25. A vehicle is placed at a drop point by asking EVERY member of the drop-point group for its transform; a member that does not answer leaves the place unset (2026-12-02, for the lab's R-064 and LN-028; read in retail 1.000, disassembly and decompile, the code is a draft [D])
- The placement (0x487df0, one caller 0x46cdc0 with the strings `MissionGroup\DropPointGroup%d`, `MissionGroup\DropPointGroup`,
  `$Client::DropPointName`) starts at the group's own counter when the group is an `ESDropPointGroup` (round robin), else at
  `GetTickCount() % size`, and takes the first member with nothing in the 200 units above it (or the last one asked).
- It asks each member for its transform and tests the answer, but nothing uses the test in the release build: the transform of a member
  that does not answer (anything that is not a marker) is whatever the stack held. The vehicle then goes to a random place; when the
  value is not a number, the server ends at 0x57a1fe (`SimContainer::updateObject`, no check for "no parent container" in 1.000).
- A place far off the map is NOT that fault: the root container's box is -1.0E30 to +1.0E30 (matched code). Not run in the game.

## 26. `localNavIgnoreObject` and `localNavIgnoreEverything`: one global ignore list for every AI pilot, and one flag per pilot (2026-12-02; read in retail 1.000, not run in the game)
- `localNavIgnoreObject(%object);` (single player only, by its error text) adds the object to ONE list that all AI pilots share
  (0x71e474, filled through 0x42d880). An AI vehicle that meets an object on the list does not start avoiding it (0x42a1e0).
- The list is emptied by 0x42d8b8, which Vehicle::onRemove calls (0x46a63f). Not read: under which condition; if it is every removal,
  the effect of the command ends when any vehicle leaves the mission.
- `localNavIgnoreEverything(%object, t/f);` ("causes %object to ignore all obsticles", the exe's spelling) sets or clears one byte of
  that vehicle's pilot (+8); while it is set the pilot's obstacle handler returns at once. The command also adds an object to the list
  above (not read: which).
- Objects with type bit 0x2 never start avoidance. For the others (type bits 0x3000, or while already avoiding) the pilot goes to
  avoidance state 1; the third meeting less than 5.0 s after the one before gives state 7 and stores the vehicle's forward direction.
- A pilot on the Ram maneuver (id 3) that meets its own target does not avoid it (0x42b44c instead).

## 27. The turn-rate limit of a vehicle: from `hercRot` and `hercPos`, capped at 100 degrees (2026-12-02; read in retail 1.000, not run in the game)
- Turn limit = (maxRVSlow + |speed| / maxForPosVel * (maxRVFast - maxRVSlow)) * a per-vehicle factor, and never more than 100 degrees
  (1.7453293 rad). The same expression stands at 21 places: the AI pilot (3), Tank (5), Herc (13).
- `hercRot(minRotVel, maxRVSlow, maxRVFast)`, `TankRot`, `droneRot`: values in degrees, stored in radians; the third is stored as the
  difference maxRVFast - maxRVSlow. `hercPos` column 3 (maxForPosVel) is the speed at which the limit reaches maxRVFast.
- Not checked: the per-vehicle factor (Vehicle +0x388), and whether stock data ever asks for more than 100 degrees (EXCHANGE_NOTES N-076).

## 28. How an AI vehicle picks its target, the part of the target it aims at, and its maneuver (2026-12-02; read in retail 1.000, drafts [D], not run in the game)
- **Target (0x47dae4):** each hostile vehicle or turret contact on the vehicle's own sensor list is scored by ten terms (§13): the distance
  against the pilot's activate distance and deactivate buffer (pilot record +0xfc, +0x100), the angle between the line to it and the heading,
  and the rest; the current target keeps its score, scaled down when it is fleeing. The best score wins and is kept (+0x824).
- **Part of the target (0x47e1ac, `targetPart.ai`):** the net is told Veteran or Rookie (pilot skill), armed or unarmed (the target's weapons
  against its mounts), and Straight, Left or Right (the target's heading against the line to it). Retail then tests the outputs in the order
  weapon, left body, right body, random; a part wins when its output beats the body output; otherwise the body is aimed at.
- **Maneuver (0x47e7a8, `*maneuver.ai`):** inputs: under fire = 1 - 0.1 x seconds since the last hit (0 after 10 s); the pilot's skill and
  aggressiveness; own ammunition plus charge (one sum, not clamped); the target armed (an integer weight, 0 for targets with two or more mounts),
  its damage in steps at 0.33, 0.5, 0.67, its zone class, Frontal or Behind (its velocity against our forward axis); Trgt and Detected from the
  vehicles that target us. The Fitness inputs are written AFTER the net is evaluated: each decision sees the previous tick's fitness.
  Then: ram = -1000 when the target is not a vehicle; snipe x3 in one case (a flag, the target not sniping, an angle test), -1000 beyond the
  weapons' maximum range. The highest of circle, flank, snipe, ram, straffe wins (ties keep the earlier one); straightstop wins when it beats the
  best. No ammunition forces ram; an artillery vehicle (the vehicle definition's artillery byte) always snipes.
