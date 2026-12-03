# ESBasePlugin::consoleCallback 0x4afd38 scout (wf_fear, 2026-12-03)

Scouting only: no swaps lines, no edits of existing files. Files: this note, `recon/notes/fearplug_cases_2026-12-03.csv` (one row per
case body), `recon/program/tools_wf_fear/cases_csv.py` (makes the CSV from `recon/notes/switch_maps_2026-11-30/ESBasePlugin_0x4afd38.txt`,
the jump table in the exe and the Tribes FearPlugin.cpp), `recon/program/tools_wf_fear/fearcc_scout_draft.txt` (the cut-down draft).

## 1. Structure
- 47,668 B, ONE function. Calling form: this=eax, CMDConsole*=edx, id=ecx, argc/argv on the stack (`ret 8`); the default return is
  the literal "" at 0x6cca08.
- Head 0x4afd38-0x4afe7d (325 B code) + jump table 0x4afe7d, 167 dword entries (668 B) = 993 B before the first case. `cmp id, 0xa6; ja default
  0x4bb71d; jmp [id*4+0x4afe7d]`, bias 0. 160 distinct targets = 159 case bodies + the default; 46,596 B in bodies, 0x4bb71d is the
  common exit (`mov eax, 0x6cca08` ... `ret 8`; cases return a string by `mov eax, lit; jmp 0x4bb722`).
- Head locals (frame order): [-0x10] serverManager = SimGame::get()->getManager(SERVER=2); [-0x14] clientManager (CLIENT=1);
  [-0x18] `dynamic_cast<PlayerManager*>(this->manager->findObject(0x273))` (no null test of manager); [-0x24] / [-0x30] the same
  cast of the server / client manager behind a null test (the inline helper `findPlayerManager`, as in waitRoomDelegate_p.h);
  [-0x39] a bool cleared to 0 (used by some case). dynamic_cast args: 0x425458 = PlayerManager descriptor, 0x40246c = SimObject descriptor.
- Prologue is Borland's big-frame form (`push eax; mov eax,2; add esp,-0xffc; push eax; dec eax; jne`; then -0x3e4): about 9.2 KB of locals
  (e.g. [ebp-0x2e4], [ebp-0x778] are used; the real extent is the sum over all cases).
- **Source order is address order, not id order** (CSV column `source_order`): the first case in the 1999 text is squawkChatEnabled (id 114,
  0x4b0119), then squawkEnabled 113, flushConsoleScheduler 92, resetSimTimer 4, GetLeader 75, isSafe 74, add/removeSquad/GeneralOrder
  106-109, clientCursorOn 115/116... The earlier map (2026-11-30) listed value order; the CSV has real starts from the table.
  Cases are grouped by topic in the source (squad orders, scoreboard, messaging, camera ...), ids are only the init numbering.
  Shared bodies: 115+116 (clientCursorOn), 119-121 (Pick); 164 values listed in init vs 167 table entries: ids with no case fall to default.
- The table is `tables/command_handlers_retail.csv`-independent: use `--ids recon/program/code/fearPlugin.cpp` (1.000 ids) as the map note says.

## 2. Tribes comparison: almost nothing carries over
- Tribes FearPlugin.cpp is built the other way: ~220 separate `static const char *c_xxx(CMDConsole*,int,int argc,const char**argv)`
  functions, registered with `addCommand(0, "name", c_xxx)`; its `FearPlugin::consoleCallback` (line 4086) has only 14 cases
  (GetTransportAddress, ListPlayers, ResetPlayerManager, ResetGhostManagers, StartGhosting, ... the CallbackID enum, 25 ids).
- Starsiege folded all of its console commands into ONE switch with ids (the init addCommand(id, name, this) list). Only 9 of the 159 case
  names equal a Tribes addCommand name (getPosition, setPosition, getName/getPlayerName, getTeam/getPlayerTeam, setTeam, getDistance/vecDistance,
  playSound, setHudTimer, resetPlayerManager) and two more share a literal (getVehicleNavMarkerLocation, dist); 6,570 + 586 B.
  Even those differ in text (Tribes getPosition: `wrong argcount to %s(object)`; Starsiege: usage string `getPosition(%object, [ x | ...`, other
  logic). Word-for-word Tribes-identical cases: 0 found (the 11 are starting points for the logic, not copies). 148 cases (39,440 B) are
  Starsiege-only; the 1999 command names appear in the 1999 scripts (spot check: `getFancyDeathMessage` 7 x, `playerManager::getPlayerNum` 60 x,
  `isMultiplayer` 1 x, `getKills`, `getTeamKills`, `checkDiskFreeSpace`, `squawkEnabled` in data/install1000 .cs: DMstdLib.cs, training4.cs,
  mission .cs files). A full count over all scripts was not run (a recursive grep over data/ is too slow here).
- Tribes sources still help for the types used by the cases: PlayerManager::ClientRep, SimSet iteration, Console::printf formats.

## 3. What blocks a match
1. The "type_info at 0x6c9a38" is NOT a dynamic_cast: it is `typeid(*obj).name()` (call 0x6a91a0 = typeid lookup with the static
   descriptor 0x40246c = SimObject and the 8-byte object 0x6c9a38 as the cache/tag argument, then 0x6a918f = type_info::name). It sits in
   case 26 CheckForDups at 0x4b30b0 (`avar("%i, %s, %s" ... )`; two nested loops over the Vector<SimObject*> of two managers, prints
   id, name, class name of duplicated entries). Same form as quirk C8 (simTreeView, simBase 0x580a85, simGuiEditCtrl): `#include <typeinfo.h>`
   and spell `typeid(*obj).name()`. No pin and no class declaration is needed: Borland emits the 8-byte object itself into _DATA
   (test in the draft: _DATA holds redbook pointer, the 8-byte typeid object, then the bool, in retail's order 0x6c9a34, 0x6c9a38, 0x6c9a40).
2. The whole function is all-or-nothing for the swap: frame size (~9.2 KB), the register vs stack-slot choice of the head locals and
   every case's temporaries only line up when ALL 159 cases exist (the HercPlugin lesson, WORK_PACKAGES 4a switch_cases row). A cut-down
   function shows the head differing in register use (draft: head manager locals in esi/edi, retail keeps them in [ebp-0x10/-0x14] because
   other cases take their addresses or the pressure is higher): expected, not a fault of the shape.
3. The rest of the file around it is swapped (p1, p2 ...), the ctor 0x4aed78 waits for consoleCallback (C30: vtable). The vtable
   0x6ccaec slot 'consoleCallback' needs the function; no pin issue expected.
4. Data 0x6c9a1c-0x6ccb04: the statics (suspended flag, fps counters, "redbook" pointer 0x6c9a34, typeid object 0x6c9a38, cd flag 0x6c9a40,
   12 floats 0x6c9a44) belong to the file; literals from 0x6c9a74 are already owned by p1 (init) up to 0x6ca4ec, so the literals of
   consoleCallback (0x6ca4ec onward to 0x6ccaec, about 12 KB, in case source order) form their own part: C30 and a dword-aligned end are fine.
   Literal ORDER = first use in source order, i.e. the address order of the cases, which is exactly what the case table's order gives.
5. Private members the cases touch: e.g. resetSimTimer reaches `SimManager+0x70` (eventQueue, private in simBase.h): the draft uses a cast;
   a real file needs a public accessor / friend (header request, to `headers`, with evidence: `call 0x57edb8 SimEventQueue::setCurrentTime` on
   manager+0x70 at 0x4b02eb/0x4b0303).

## 4. Draft proving the case shape
`recon/program/tools_wf_fear/fearcc_scout_draft.txt` (copy to a `code/` folder to compile): head + cases 114 squawkChatEnabled, 4 resetSimTimer,
16 showMem(initFlag flip), 142 isMultiplayer, 26 (typeid), 14 forceFrameRender. Compiled with try_func.py (SS_WORK=work/wf_fear): compiles,
`xt check: 6 type-descriptor reference(s), 0 differ`. Case code vs retail (objdis vs retdis):
- 114 (0x4b0119, 51 B): identical instruction for instruction (`cmp argc,2; jne; push lit; push argv[1]; call stricmp; test; setne cl; and ecx,1; mov [flag],cl`)
  with `squawkChat = stricmp(argv[1], "false") != 0;` (0x671af8 = stricmp, literal "false").
- 16 (0x4b16e2, 25 B): identical (`initFlag = !initFlag`, movsx/cmp 1/sbb/neg). 142: identical shape (byte global 0x74d85c -> "true"/"false").
- 4 (0x4b02dc): same structure; retail tests [ebp-0x14]/[ebp-0x10] (memory), ours esi/edi (register choice only: function-wide).
- A switch with 6 cases compiles to a compare tree, so `switch_cases.py` cannot pair them: the full-skeleton step below creates the jump
  table (all 159 labels present; Borland's table, sparse 0..166).

## 5. Plan
- A generator like gen_init.py does NOT fit: init is a uniform list of addCommand calls, the cases are 159 different bodies (10 to 1,550 B). What the
  generator should make is the SKELETON: head, `switch (id)`, the 159 labels in retail source order (CSV), each body in its own include
  file `cases/<order>_<name>.inc` (empty = `break`/return "" stub), so a case batch is edited alone and `switch_cases.py OBJ ... --frame --regs`
  scores every case against its retail start. Literals then come in source order.
- Case size classes (CSV): 16 cases over 600 B (largest: getGroupDistance 1550, setPosition 1516, playSound 1505, ffEvent 1231, checkDirectXVersion 1108),
  about 140 under 600 B; 61 under 150 B. Order of work: (1) skeleton + head + the ~60 small cases (<150 B, 5 KB) in one run: proves the
  table pairs; (2) batches of about 3-4 KB in source order, 10-12 runs (the 16 big ones one per run), the previous run's cases locked as inc files;
  (3) integration run: whole function, frame size, literal order, data part; (4) the swap as ONE function part plus the ctor/vtable with it.
  Total about 14 agent runs of a full budget; the match is declared only when the whole function is exact (frame and registers are global).
- Needs from `headers` first: a public SimManager accessor for the event queue at +0x70; check other private members as batches hit them.
- Lab proposals: none.

```records
log:
  session: fearplug scout 2026-12-03 (wf_fear)
  text: consoleCallback 0x4afd38: the 0x6c9a38 object is typeid(*obj).name() (case 26 CheckForDups), not a dynamic_cast, quirk C8 form, no pin; 159 case bodies in address (source) order; Tribes FearPlugin.cpp has c_* functions instead (14-case switch), 0 word-for-word cases; case shape reproduced in a cut-down draft (114/16/142 identical); plan skeleton + inc files, about 14 runs
header_request:
  header: simBase.h
  change: public accessor (or friend ESBasePlugin) for SimManager::eventQueue at +0x70
  evidence: retail 0x4b02eb and 0x4b0303 call SimEventQueue::setCurrentTime on manager+0x70 from ESBasePlugin::consoleCallback case resetSimTimer
```
