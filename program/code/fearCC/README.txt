fearCC: the case bodies of ESBasePlugin::consoleCallback (retail 1.000 0x4afd38, 47,668 B, ONE function). cc_skel, 2026-12-03.
Everything here is a reconstruction. Names of commands: the addCommand(id,"name") calls in fearPlugin.cpp; other names are GUESSES (marked).

LAYOUT
  recon/program/code/fearPlugin_cc.cpp   the head + `switch (id)` + 159 bodies as `#include "code/fearCC/NNN_name.inc"` (NNN = SOURCE order = address
                                         order, CSV column source_order; 162 `case` labels because 115+116 clientCursorOn (order 011) and 119-121 Pick (order 118) are
                                         shared bodies). DO NOT edit the case list; regenerate only with recon/program/tools_cc_skel/gen_skel.py (never overwrites an .inc).
  recon/program/code/fearCC/NNN_name.inc ONE case body each. A batch agent edits ONLY the .inc files of its cases (plus, when a body needs a
                                         declaration, ONE line in the "Stand-ins" block of fearPlugin_cc.cpp: say so in the report).
  recon/notes/fearplug_cases_2026-12-03.csv  retail start and size of each case; recon/notes/fearplug_scout_2026-12-03.md  the plan.
  Include path: the file includes "code/fearCC/NNN.inc" (the compile runs from the folder above code/; "fearCC/NNN.inc" is NOT found).

THE HEAD (retail 0x4afd38-0x4afe7d, read from the disassembly; the scout note had the two managers the wrong way round)
  this=eax [ebp-4], console param=edx [ebp-8] (named `con`), id=ecx [ebp-0xc]; argc [ebp+0xc], argv [ebp+8] (stack).
  [ebp-0x10] clientManager = SimGame::get()->getManager(SimGame::CLIENT)   (getManager(2); enum FOCUSED=0, SERVER=1, CLIENT=2)
  [ebp-0x14] serverManager = SimGame::get()->getManager(SimGame::SERVER)   (getManager(1); case 015 compares getManager(1) with this->manager: "focus server first")
  [ebp-0x18] pm = dynamic_cast<PlayerManager *>(manager->findObject(0x273))       (no null test of `manager`)
  [ebp-0x24] clientPM = clientManager ? findPlayerManager(clientManager) : 0        (inline helper findPlayerManager)
  [ebp-0x30] serverPM = serverManager ? findPlayerManager(serverManager) : 0
  [ebp-0x39] bool flag = false   (case 033 playerFocusCamera sets it and FALLS INTO case 034 focusCamera, which tests it: keep 033 without `break;`)
  then `cmp id,0xa6; ja default; jmp [id*4+0x4afe7d]`. Cases return a string with `return "...";`, or `break;` for the common exit (returns "").
  Any case with a local variable that has an initialiser needs its own braces `{ ... }` (Borland: "case bypasses initialization").
  `con` is the CMDConsole* parameter ([ebp-8]); `globalConsole` is the global at 0x6fb57c (retail uses both: showVersion, flushDustManager, TR*: global).
  The plugin return buffer is this+0xe (pad0e in fearPlugin_p.h; hercPlugin_p.h calls it retBuf): bodies write `(char *)this + 0xe` (header request: a named char[] member).

HOW TO COMPILE AND SCORE (all commands from the repo root; SS_WORK is your own folder; ~1 min per compile)
  export SS_WORK=work/<yourname>
  .venv/bin/python -I scripts/try_func.py recon/program/code/fearPlugin_cc.cpp consoleCallback 0x4afd38     # compile check (the whole-function verdict stays DIFF)
  recon/program/tools_cc_skel/score.sh                    # per-case table (cases that are not MISSING); --all prints every row; --case VALUE prints the hunks of one case
      (it builds $SS_WORK/code/fearPlugin_cc.cpp = the real file + ONE scoring-only line that takes the address of the head locals, so they live in frame slots as in
       retail, then runs scripts/switch_cases.py OBJ @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp)
  .venv/bin/python -I recon/program/tools_cc_skel/case.py ORDER...    # retail disassembly of a case, strings and callee names added (ORDER = source order)
  The row key is the case VALUE (the id; for a shared body the first id). EXACT there = same instructions with frame offsets and registers masked.
WHAT THE SCORE CAN AND CANNOT SAY
  - Retail keeps expression temporaries in frame slots (`mov [ebp-0x118],eax; mov eax,[ebp-0x118]`, the argv copies of addSquadOrder at [ebp-0x94/-0x98]):
    the whole function has about 9.2 KB of locals and Borland spills. A cut-down function does not: cases that retail spills read DIFF here (about 60-90%)
    although the source may be right. Read the first hunk with --case VALUE: only temp stores/reloads differing = the body is probably right. Do not chase
    them with variants; they close when all 159 bodies exist (integration run).
  - Jumps to the common exit are 5 bytes in retail (far) and may be 2 in ours until the function is large: "SIZE" differences of 3 B per exit are expected.
  - Our function is small until the bodies exist: the table has 167 entries (pairs with retail's, bias 0); bodies that are still `break;` stubs merge with the exit and read MISSING.
  - A case is only DONE when it reads EXACT here, or when the remaining difference is only the spills above (say which in the report).
RULES: no inline asm, no raw offsets where a member exists (a private member = local cast + a header_request line), names that are guesses are marked GUESS.
Header requests so far: SimManager::eventQueue (+0x70) public/friend (case 004: EQ() cast in fearPlugin_cc.cpp); Vehicle::playOrderSound 5th parameter is a
float 1.0f in retail (case 014: pushes 0x3f800000; header says int unk); ESBasePlugin: named char retBuf[0x82] at +0xe.
