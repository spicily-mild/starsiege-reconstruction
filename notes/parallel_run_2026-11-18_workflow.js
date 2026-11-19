export const meta = {
  name: 'starsiege-timebox',
  description: 'Time-boxed parallel reconstruction: PlayerManager events and members, high-value back-ports',
  phases: [{ title: 'Events' }, { title: 'PlayerManager' }, { title: 'Back-ports' }],
}
const D = args.deadline
const REPORT = {
  type: 'object',
  properties: {
    files: { type: 'array', items: { type: 'string' } },
    compiles: { type: 'boolean' },
    functions: { type: 'array', items: { type: 'object', properties: { addr: { type: 'string' }, name: { type: 'string' }, verdict: { type: 'string' }, note: { type: 'string' } }, required: ['addr', 'name', 'verdict'] } },
    swaps_lines: { type: 'array', items: { type: 'string' } },
    new_headers: { type: 'array', items: { type: 'string' } },
    differences: { type: 'array', items: { type: 'string' } },
    guesses: { type: 'array', items: { type: 'string' } },
    leads: { type: 'string' },
  },
  required: ['files', 'compiles', 'functions', 'leads'],
}
const common = (tag) => `You are one of several parallel workers in a TIME-BOXED run on the Starsiege reconstruction project. Repo root: /home/olli/claude/transfer/linux_kit/starsiege (CLAUDE.md rules apply; everything is a reconstruction, never "recovered source").
HARD DEADLINE: ${D} local time. Check the clock with: date +%T  (every few steps). At the deadline stop where you are, make sure your file compiles (or say it does not) and return your report at once. The run is killed about a minute later.
Do NOT read docs/STATUS.md or docs/WORK_PACKAGES.md: this brief is your whole task. Read only what it names. Work in small steps: one function, build, compare, fix; keep the file compiling.

RULES OF THIS RUN
- Start every shell command with: cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/uc_${tag} &&
  (your own object folder; your objects are work/uc_${tag}/<file>.obj)
- Create or edit ONLY the files this brief assigns to you. Never touch tools/swaps.txt, docs/, tables/, existing files in recon/include, or other recon files. Never run tools/check_state, port_file.py --apply, git commit/checkout/stash/reset/clean, or anything from data/.
- Notes file: after each function reaches its goal, append one line "0xADDR name verdict" to work/uc/${tag}.txt . If you are cut off, that file is your report.

TOOLS (from the repo root)
- Build and report per function (3 s):  .venv/bin/python -I scripts/port_file.py <path/to/file.cpp> --all 2>&1 | grep -v "0 of 0 data" | tail -45
  Verdicts are EXACT / CALLS / DIFF / UNPLACED; when the object's code occurs whole in retail it prints "WHOLE <name> _TEXT <addr>"; "_TEXT xN" means the bytes occur N times in retail (fine when this brief gives the address).
- One function against retail at an address:  .venv/bin/python -I scripts/funcdiff.py work/uc_${tag}/<file>.obj "<symbol substring>" 0xADDR SIZE   (-S ignores register and stack-slot choice: structural differences only; --slots prints the stack-slot table). A hunk whose only difference is an absolute address or fixup operand (the compiled side shows 0) is a relocation, not a difference.
- Retail disassembly:  .venv/bin/python -I scripts/retdis.py 0xADDR NBYTES     Decompilation:  python3 -I scripts/gfn.py data/ghidra_export_retail 0xADDR
- Retail data/strings:  .venv/bin/python -I scripts/retdata.py 0xADDR [NBYTES] [--strings]     Strings and callees of each function in a range:  .venv/bin/python -I scripts/blockmap.py 0xSTART 0xEND     References to an address:  .venv/bin/python -I scripts/xref.py 0xADDR
- Functions of an object:  .venv/bin/python -I scripts/objdis.py work/uc_${tag}/<file>.obj     Its data:  .venv/bin/python -I scripts/obj_data.py work/uc_${tag}/<file>.obj
- Tribes source (reference for developer intent and style): tribes/ . The 1999 game scripts: data/extract/pick_nov13/data1_files/scripts/*.cs and .../multiplayer/*.cs (grep them for a function's strings; they are data).

BORLAND 5.02 FACTS (retail 1.000)
- Register convention: this in eax, then edx, ecx; further arguments are pushed LEFT TO RIGHT, so the LAST argument is at [ebp+8]; "ret N" drops N bytes of stack arguments.
- Functions are emitted in source order, each padded to 4 bytes.
- strcmp is compiled inline; stricmp is a call (retail 0x671af8). operator new 0x448474, new[] 0x4484b8, delete 0x448508, delete[] 0x44854c, strlen 0x6a6894, sprintf 0x6aad50, memcpy 0x6a66a4, strncpy 0x6a6a24. The console pointer is at 0x6fb57c (Console->getVariable 0x5d44d8, Console->evaluate 0x5d4690).
- Where a local is declared changes register allocation: if retail keeps a loop index on the stack and a pointer in a register, declare the inner locals at function scope.
- "T *p = new T(args); use(p);" and "use(new T(args))" compile differently; retail usually has the named local.
- Tribes' unused-parameter statements ("manager; ps;") are not in retail (they make Borland spill the parameters).
- A one-operand difference that is a member offset or an allocation size is a class-layout difference, not a code difference.
- Names you invent are guesses: mark them in a comment with a confidence. Put retail evidence in comments: "// reconstruction (retail 1.000, 0xADDR): ...".

`
const eventBody = (tag, cls, range, list, extra) => `TASK (Starsiege-only code, the project's main line): reconstruct ${cls} of the Starsiege PlayerManager file as a partial file: a contiguous run of retail functions compiled as its own object, byte-exact.
Retail range ${range}. Functions (address, size, name):
${list}
Unnamed ones are probably a constructor and/or a static post(); find out from the code.
FILES YOU CREATE: recon/include/PlayerManager_${tag}.h (your class declaration(s) and event-type defines, include guard, it includes "PlayerManagerEvents.h") and recon/program/code/PlayerManager_${tag}.cpp (includes your header; the functions in retail order).
READ FIRST (byte-exact worked examples from the same 1999 file): recon/include/PlayerManagerEvents.h, recon/program/code/PlayerManager_p1.cpp, recon/program/code/PlayerManager_p3.cpp. Copy their style: comment header (retail range, what is guessed), members with offset comments.
FACTS: SimEvent is 0x20 bytes (vptr 0, type +4, flags +8, time +0xc, address.pObject +0x10, address.objectId +0x14, address.managerId +0x18, sourceManagerId +0x1c); your members start at +0x20. getClass is written IMPLEMENT_PERSISTENT_TAG_GETCLASS_ONLY(Class) (macro in PlayerManagerEvents.h: the static t stays external). 0x273 is PlayerManagerId and 2048 ServerManagerId (macros there). New event types: #define <Name>EventType SimRangeNum(AppTypeRange, N) with N = retail value - 1074 (guessed names). BitStream calls in this file: bs->write(x) / bs->read(&x) for ints and bytes (virtual calls at +0x18 / +0x1c of the stream, the value copied to a temporary first), bs->writeInt(v, bits) 0x55badc, bs->readInt(bits) 0x55baac, bs->writeFlag(b) 0x55b994, bs->readFlag() (inline bit test). Strings go as a BYTE length then the bytes: "BYTE len = strlen(s); bs->write(len); bs->write(len, s);" and "BYTE len; bs->read(&len); bs->read(len, s); s[len] = 0;". Most pack/unpack call SimEvent::pack (0x57eb9c) / SimEvent::unpack (0x57ec20) first; some do not. Constructors look like: type = XEventType; members; flags.set(SimEvent::Guaranteed); flags.set(SimEvent::Ordered); address.set(PlayerManagerId, destManagerId);  in the order retail shows. A static post(SimManager *manager, ...) does "X *ev = new X(...); ...; manager->postCurrentEvent(ev);" (virtual at +0x54).
GOAL: every function EXACT, and the object swappable: port_file prints WHOLE (or "_TEXT xN") and obj_data.py shows _DATA length 0.
DATA RULE: an object with string literals cannot be swapped as a partial file. If a function needs a literal (for example "" as a default text): get it EXACT first, then move it under "#if 0 ... #endif" at the end of the .cpp with a one-line note. The swappable object must still be ONE contiguous run of retail functions: if the excluded function sits in the middle, keep one contiguous side in PlayerManager_${tag}.cpp and put the other side in PlayerManager_${tag}b.cpp (same header).
${extra || ''}
REPORT: files; compiles; functions (addr, name, verdict EXACT / DIFF / NOT DONE, note); swaps_lines: one per swappable .cpp, "recon/program/code/<file>.cpp <first retail address of its run, hex without 0x>"; guesses; differences; leads (what the lead must know: excluded functions and why, layout facts).`
const pmBody = (tag, list) => `TASK (Starsiege-only code, the project's main line): reconstruct member functions of the Starsiege PlayerManager class (retail block 0x41b64c-0x420f90; no Tribes counterpart file, the sibling for intent and names is tribes/program/code/PlayerManager.cpp: grep -rn there and in tribes/program for its class) until each is byte-equal to retail apart from relocations. These functions use string literals and file statics, so your file is NOT swapped in this run: the goal is per-function equality, checked with funcdiff at the retail address.
YOUR FUNCTIONS, in priority order (address, size, what is known):
${list}
FILE YOU CREATE: recon/program/code/PlayerManager_w${tag}.cpp
READ FIRST: recon/program/code/PlayerManager_wip.cpp (a 1,096 B member of this class that equals retail: it shows how the class is declared with padding members at retail offsets, the members known so far, and the comment style) and docs/E1B_PLAYERMANAGER_MAP.md (strings and callees of every function of the block). Do NOT include PlayerManagerEvents.h (it has a placeholder PlayerManager). Declare what you need in your .cpp: the class (base SimObject) with padding and the members you establish, and minimal declarations of other classes whose functions you call (only the signature matters; calls resolve as externals).
METHOD per function: retdis and gfn for the code; retdata --strings for its literals; grep the 1999 scripts and the Tribes sibling for the same strings and roles (intent, names); write it; build; funcdiff work/uc_${tag}/PlayerManager_w${tag}.obj "<name>" 0xADDR SIZE -S until no structural hunk remains, then without -S until only relocation hunks remain. port_file says UNPLACED for these (no retail names): expected; funcdiff is the check.
REPORT: files; compiles; functions with verdict EQUAL (only relocations differ) / STRUCTURAL (equal under -S only) / DIFF (similarity %) / NOT DONE; guesses: the class members you established, one per line "offset type name (guess n.n): evidence"; differences; leads.`
const bpBody = (name, state, leads) => `TASK (high-value back-port): bring the Tribes file ${name} to its retail 1.000 form until every function is EXACT and port_file prints WHOLE. State now: ${state}. ${leads}
Read .claude/skills/backport/SKILL.md and its traps.md first (quickly), with this run's restrictions (no check_state, no --apply, no swaps.txt edit).
YOUR FILE: the recon copy of ${name}.cpp (run:  .venv/bin/python -I scripts/port_file.py ${name} --init --all  ; it prints the path; --init copies the Tribes file if recon has none).
HEADERS: never edit an existing file in recon/include. If retail evidence shows that the layout of a class declared in a header that is NOT yet in recon/include must change, you may add that header (copied from tribes/, same name) to recon/include with the retail layout and evidence comments, and list it under new_headers. If the needed change is in a header that already exists in recon/include, do not make it: describe it under leads with the evidence (addresses, sizes, offsets).
Each retail difference you establish gets a comment at the place ("// reconstruction (retail 1.000, 0xADDR): ...") and one line under differences: "symbol | 0xaddr | what retail 1.000 shows | what Tribes has".
Take the smallest differences first (funcdiff -S shows what is structural). 
REPORT: files; compiles; functions still not EXACT (addr, name, verdict, note) plus one summary entry "N of M exact"; swaps_lines: the line port_file proposes if WHOLE; new_headers; differences; guesses; leads.`
const items = [
  { tag: 'e1', phase: 'Events', effort: 'medium', body: eventBody('e1', 'the event class PlayerReadyEvent', '0x421b88-0x421ce8', '0x421b88 8 getClass\n0x421b90 104 (unnamed)\n0x421bf8 108 PlayerReadyEvent::pack\n0x421c64 132 PlayerReadyEvent::unpack') },
  { tag: 'e2', phase: 'Events', effort: 'medium', body: eventBody('e2', 'the event class ScoreColumnInfoEvent', '0x421ce8-0x422014', '0x421ce8 8 getClass\n0x421cf0 256 (unnamed)\n0x421df0 212 (unnamed)\n0x421ec4 152 ScoreColumnInfoEvent::pack\n0x421f5c 184 ScoreColumnInfoEvent::unpack', 'CONTEXT: the scoreboard columns come from script variables $ScoreBoard::PlayerColumnHeader<N> / TeamColumnHeader<N> (missionStdLib.cs initScoreBoard).') },
  { tag: 'e3', phase: 'Events', effort: 'medium', body: eventBody('e3', 'the event class ScoreRowInfoEvent', '0x422014-0x4222b0', '0x422014 8 getClass\n0x42201c 248 (unnamed)\n0x422114 156 (unnamed)\n0x4221b0 108 ScoreRowInfoEvent::pack\n0x42221c 148 ScoreRowInfoEvent::unpack', 'CONTEXT: score rows hold one text per scoreboard column for a player or team (missionStdLib.cs initScoreBoard; the server keeps char** column strings per player).') },
  { tag: 'e4', phase: 'Events', effort: 'medium', body: eventBody('e4', 'the event class ScoreInfoRequestEvent', '0x4222b0-0x4223e4', '0x4222b0 8 getClass\n0x4222b8 88 ScoreInfoRequestEvent::pack\n0x422310 84 ScoreInfoRequestEvent::unpack\n0x422364 128 (unnamed)') },
  { tag: 'e5', phase: 'Events', effort: 'medium', body: eventBody('e5', 'the two event classes HostilitiesChangedEvent and HudMapViewOffsetEvent (one file, both classes)', '0x4223e4-0x4224b8', '0x4223e4 8 HostilitiesChangedEvent getClass\n0x4223ec 16 HostilitiesChangedEvent::pack (calls 0x419694 with the bit stream)\n0x4223fc 40 HostilitiesChangedEvent::unpack (calls 0x4196bc, then sets the address to object 0x273)\n0x422424 8 HudMapViewOffsetEvent getClass\n0x42242c 68 HudMapViewOffsetEvent::pack\n0x422470 72 HudMapViewOffsetEvent::unpack', 'NOTE: 0x419694 / 0x4196bc are free or static functions of another file that write / read 4 bytes of a table at 0x71e074 to / from the bit stream: declare them extern with guessed names.') },
  { tag: 'e6', phase: 'Events', effort: 'high', body: eventBody('e6', 'the event class GameInfoEvent', '0x4224b8-0x42275c', '0x4224b8 8 getClass\n0x4224c0 92 GameInfoEvent::pack\n0x42251c 92 GameInfoEvent::unpack\n0x422578 484 (unnamed)') },
  { tag: 'e7', phase: 'Events', effort: 'medium', body: eventBody('e7', 'the event class CDAudioCommandEvent', '0x42275c-0x42286c', '0x42275c 8 getClass\n0x422764 128 CDAudioCommandEvent::pack\n0x4227e4 136 CDAudioCommandEvent::unpack', 'IF TIME REMAINS after that file is whole: the CDAudio class at 0x423f74-0x424090 (2 functions) as a second partial file PlayerManager_e7b.cpp, same rules.') },
  { tag: 'pmb', phase: 'PlayerManager', effort: 'high', body: pmBody('pmb', '0x41d61c 324 calls the script player::onRemove (a player leaves): strings "%s %d", "player::onRemove"\n0x41d54c 208 string "%s%d"\n0x41d760 52\n0x41d794 56\n0x41d7cc 76\n0x41d818 84\n0x41d98c 52') },
  { tag: 'pmj', phase: 'PlayerManager', effort: 'high', body: pmBody('pmj', '0x41cd88 1988 a player joins: exec motd.cs, format "%s %d %d \\"%s\\" \\"%s\\"", "PlayerPSC", calls the script player::onAdd, PlayerSelectVehicleEvent::post (0x421370), setPlayerVehicle (0x420778). Tribes sibling: PlayerManager::clientAdded. This one function is your whole task; get as far as you can and report the similarity.') },
  { tag: 'pms', phase: 'PlayerManager', effort: 'high', body: pmBody('pms', '0x41c03c 524 reads $ScoreBoard::PlayerColumnHeader%d and $ScoreBoard::TeamColumnHeader%d (serverInitScoreBoard: counts and stores the columns)\n0x41bfd0 108\n0x41bef4 220\n0x41c248 176\n0x41c2f8 72\n0x41c340 288\n0x41c460 188\n0x41c51c 200 uses $pref::preLoad\n0x41ca2c 156') },
  { tag: 'pmm', phase: 'PlayerManager', effort: 'high', body: pmBody('pmm', '0x41dbd4 264 calls the script onMissionEnd, then PlayerManager::cycleToNextMission\n0x41de4c 448 PlayerManager::cycleToNextMission: "$MissionCycling::Stage%d", "MissionCycling::Stage0", "loadMission"\n0x41cac8 504 calls the script onMissionStart\n0x41dcdc 368 "GoToShellRes();", "Gui::AllStaticsGhosted", "simCanvas"\n0x41d86c 288 "Gui::AllStaticsGhosted"') },
  { tag: 'bp1', phase: 'Back-ports', effort: 'high', body: bpBody('simGuiCanvas', '67 functions, 55 exact, 12 to fix (17 KB of retail code)', 'recon/include/simGuiCanvas.h already has the retail layout (three update rects, two more members). The file compiles since a DirectInput-5 simInputDevice.h was added today.') },
  { tag: 'bp2', phase: 'Back-ports', effort: 'high', body: bpBody('simPlanet', '18 functions exact, 6 to fix (9.4 KB to fix)', 'No recon copy yet.') },
  { tag: 'bp3', phase: 'Back-ports', effort: 'high', body: bpBody('simVolumetric', '35 functions exact, 5 to fix (5.7 KB to fix); recon copy exists (recon/common/code/simVolumetric.cpp)', 'Lead: the stack frames of the differing functions are 0x74 larger in ours: probably an inline function that the retail header version did not have inline (or the reverse).') },
  { tag: 'bp4', phase: 'Back-ports', effort: 'high', body: bpBody('ts_shadow', '23 functions exact, 5 to fix (8.2 KB), 8 unplaced', 'No recon copy yet. baseShadowRenderImage depends on its retail API.') },
  { tag: 'pl', phase: 'Events', effort: 'high', body: eventBody('pl', 'the tail of the file: PreLoadEvent and what follows it', '0x42286c-0x424090', '0x42286c 8 PreLoadEvent getClass\n0x422874-0x423d24: 28 functions credited to PreLoadEvent, among them 0x422974 (1,384 B) which builds the Persistent::TaggedClass<...> t objects (0x6b7720 ...), i.e. the file\'s static initializer\n0x423d24-0x423f74: the events\' deleting destructors (communal copies)\n0x423f74-0x424090: CDAudio (2 functions)', 'FIRST map the range (blockmap, retdis on the small ones) and write the map to work/uc/pl_map.txt (addr size role). Then reconstruct only what is self-contained (PreLoadEvent\'s own getClass/pack/unpack/ctor run), leaving the static initializer and the destructors alone.') },
  { tag: 'pmt', phase: 'PlayerManager', effort: 'high', body: pmBody('pmt', '0x420d6c 116 console listing: "Id Name Team Kills Deaths Ping", "%d %-25s %-25s %3d %3d %3d"\n0x420de0 84\n0x4202f0 100 "sending player info 1 packet"\n0x4201bc 36 calls sendSelectVehicle\n0x4202b0 64 PlayerManager::sendSelectVehicle (uses PlayerSelectVehicleEvent)\n0x4201e0 208\n0x420354 156\n0x4204f0 108, 0x42055c 120, 0x4205d4 108, 0x420640 108, 0x4206ac 100, 0x420710 104: six similar functions using "simCanvas", getDelegate, isServer\n0x4203f0 256 "simCanvas", "GoToShellRes();"\n0x420e34 348') },
  { tag: 'bp5', phase: 'Back-ports', effort: 'high', body: bpBody('simSky', '20 functions exact, 6 to fix (3.3 KB), 1 unplaced', 'recon/include/simSky.h already exists (do not edit it; report needed changes).') },
  { tag: 'bp6', phase: 'Back-ports', effort: 'high', body: bpBody('simInput', '34 functions, 27 exact, 7 to fix; recon copy exists (recon/sim/code/simInput.cpp)', 'Retail uses DirectInput 5 (device types 2, 3, 4), already applied in enumerate().') },
]
log(`${items.length} work items, deadline ${D}`)
const results = await parallel(items.map(it => () =>
  agent(common(it.tag) + it.body, { label: it.tag, phase: it.phase, schema: REPORT, effort: it.effort })
    .then(r => ({ tag: it.tag, ...(r || { leads: 'no report' }) }))))
return results.filter(Boolean)
