# Plan: a byte-matching rebuild of Starsiege

Written 2026-11-16; updated the same evening with methods adopted from f3decomp (§10) and for the move to Claude Code on Linux (`LINUX_SETUP.md`). Goal: C++ that compiles and links, with the original toolchain, to an exe whose bytes equal a Dynamix build. This plan is for the owner and for later sessions. Read it after `HANDOFF.md`.

Everything produced under this plan is a **reconstruction**: newly written C++ that compiles to the same machine code. It is not recovered source, and the project docs should keep saying so.

## 0a. Current state and order of work (revised 2026-11-18; read this first, the rest is reference)

**Since 2026-11-20 (eighteenth session) the order of work is the "Next" list of `STATUS.md` and nowhere else** (gates and stop rules:
`WORK_PACKAGES.md` §3). Owner's decisions of that day: Starsiege-only code is the main line (the back-port line is used up: 13.26%,
34.003%, 42.415%, 42.928% over four days); a second tier "function-exact, not integrated" is reported beside the headline; at the
token limit the widest readable coverage of Starsiege-only code comes first (value tier V3 of §9a); a collaborator-ready end state
(package Z1) comes when the owner calls it (no session count, owner, 2026-11-20). What follows is the record of how the plan got here.

**Where we are.** M0 (toolchain), M2 (the retail exe relinks from delinked objects and runs) and M4 (first swaps) are met. M5 is in
progress: the source files in `tools/swaps.txt` replace their bytes in one relink that is identical outside `.reloc` (count and
percentage: the figures block of `STATUS.md`). §1-§3 below are done and kept as the record of how; §4 and §6a/§6b describe machinery that is only partly built.

**What changed in the plan, and why.**
1. **The unit of work for Tribes-derived code is the whole file**, not the function: copy the Tribes file, back-port it to the 1999
   version, swap it into the relink (`.claude/skills/backport`). That loop produced every match so far. The per-function queue,
   briefs, claims and leases of §6a/§6b are kept **only for code with no Tribes source**, and are not built until the pilot (3) says
   they pay off. Claims and leases wait until several agents really work at once.
2. **Data and linker layout is its own track (milestone M5a).** Every blocker since M4 was about data or the linker, not code
   generation: communal ownership, objects the linker drops, vtables matched by bytes, shared-string `_DATA`. The rules are collected
   in `docs/BORLAND_QUIRKS.md` §2-§3; each new one gets a check in the delinker's placement pass (`--prep-only`) so it fails in
   seconds instead of as a shift after a relink. O3 is solved and modelled (2026-11-18, eighth session); open: quirk L3.
3. **De-risk the half without source early (milestone M5b, a pilot).** The split map has 1,295,764 B of engine code against
   1,212,544 B of game code plus 266,244 B unassigned: about 53% of the code has no Tribes file to start from, and nothing of it
   has been tried. Pilot: pick ONE small, understood Starsiege-only file (a class with a handful of functions), rebuild it whole
   from the retail-address Ghidra export and the class layout, and swap it in. Timebox it. It answers: attempts per matched function
   with this compiler, whether a half-rebuilt file can be integrated (a file swaps only when ALL its functions and data match, so
   partial work needs function-granular cuts in the delinker), and which of the §6a tools are worth building.
4. **Evidence before guesswork.** Other Dynamix builds are now on this machine (`data/archive`, `data/pick`, `data/iso`): tool
   binaries that may link the same engine libraries, earlier pre-release builds, the official patches. Triage them
   (`scripts/pe_triage.py`, skill `evidence-intake`) before more back-porting: debug information, source paths or a second build of
   a shared file settle questions that otherwise cost many compile attempts.
5. **One progress figure.** `tables/match_status.csv` is set from the integration relink (`check_state --full`), so the headline is
   integration-verified by construction; `scripts/status_figures.py` prints it. Record it in `PROGRESS_LOG.md` at each handoff
   (the throughput measure of §9.6).

**Order from here (revised 2026-11-18, tenth session, after a review of the plan):** evidence triage and the retail export are done.
Next: function-granular swaps (F1) -> the pilot with two data points and a decision rule fixed beforehand (E1) -> a checkable
`functional` status (G1) -> then §6a tooling or compiler-quirk work, as the pilot's rule decides. Back-porting continues as filler.
**Pilot result (same session):** F1 and E1 done; 38 small Starsiege-only functions matched at a median of 1 compile and a 1,096 B one in
12; decision: Starsiege-only code is the main line, worked whole file by whole file in address order (E1b), then the §6a brief
generator and queue. The limit is integration (data cuts, file statics), not code generation.
**Evidence added (2026-11-18):** the official patch notes (1.000 -> 1.003/1.004) as name and intent evidence for 1.000 code,
with the functions each patch changed (`WORK_PACKAGES.md` P1; needs the README text from the owner).
Reasons (numbers in `WORK_PACKAGES.md` §2): the back-port queue holds about 150 KB (about 5 points); 1.18 MB of unstarted game
code has no Tribes class; 339 functions of 1 KB or more hold 45% of the unstarted bytes, so a pilot on small event functions alone
would be too optimistic; and the game half's units are guessed class runs of up to 77 KB, where a whole-file gate lets one
stubborn function block a file, so partial files are a prerequisite, not a question for the pilot. The pilot candidates named
earlier (the event classes from 0x420fa8) are part of a 35 KB Starsiege `PlayerManager` block; only two of its events are in Tribes.

## 0. Decisions to make first

### 0.1 Target exe: retail 1.000, not the project's 1.004
The project file `Starsiege_1004.exe` and the owner's 1.003 are **community-patched**. Their headers were rewritten and they contain hand-patched bytes. No compiler can produce those bytes, so they cannot be matched.

| candidate | status | verdict |
|---|---|---|
| **retail 1.000** (`C:\claude\builds\Starsiege_1000_retail.exe`, Feb 20 1999, sha256 `42569d34…`) | taken straight from the CD, unmodified | **primary target** |
| demo (Mar 26 1999) | unmodified, but a reduced build | fallback / second check |
| official 1.004 (apply `s1000to1004_usa.exe` to a scratch retail install) | not produced yet (open problem 4) | **later target**: most bug-fixed, closest to the community's base |

**Owner's decision (2026-11-18): retail 1.000 is the only target.** All other builds, including the unpatched Action Pack 1.004 exe of Aug 13 1999 (`data/builds/Starsiege_1004_19990813_actionpack.exe`), are reference only. M8 below is not planned.

*Earlier plan (superseded):* match retail 1.000 first. Then carry the source forward to official 1.004, using the cross-build pairing as the guide. The 1.004 analysis done so far carries over through `crossbuild_1004_1000.csv` (7,117 pairs).

### 0.2 Where the reconstruction lives
The matching source will contain large amounts of Tribes/Darkstar code. That code is copyrighted, and the Starsiege-specific code is derived from a copyrighted game. So:
- the C++ tree lives in a **private git repo** (`recon/` on the owner's Linux PC, see `LINUX_SETUP.md`), never in this project and never published. If others ever contribute, follow f3decomp's model: give contributors only the file under work with bodies removed plus headers, and publish progress figures only;
- this project holds only the tools, docs, the split map, progress figures and the per-function status table, as it does now. That keeps the existing rule: no large chunks of Tribes source in the project.

## 1. Identify the exact toolchain (DONE: BC++ 5.02, TASM32 5.2, ILINK32; `TOOLCHAIN.md`. Kept as history)

Evidence from the retail exe (checked 2026-11-16):
- PE linker version **2.25**: Borland's linker of the BC++ 4.x/5.x era. **Correction (2026-11-16): it is ILINK32, not TLINK32** (see `TOOLCHAIN.md`: only ILINK32 reproduces the retail section names and directories);
- RTL string `Borland C++ - Copyright 1996 Borland Intl.` and the `**BCCxh1` exception-handling markers: the 1996-era Borland RTL;
- no VCL; Borland register (`__fastcall`) convention on almost every function, so it was probably built with `-pr` (register calling by default) or with explicit `__fastcall`;
- the timestamp is garbage (2032), as is usual for TLINK32. Don't use it for dating.

**Candidates:** Borland C++ **5.01 / 5.02** (bcc32 5.01/5.02) are most likely. C++Builder 1 or 3 (bcc32 5.2/5.3) are less likely. The free BCC 5.5 (2000) is too new: its RTL banner says Inprise, and its code generation differs.

Steps:
1. The owner obtains candidate compilers (a legally held BC++ 5.02 disc or download first). I can't download them.
2. Read the Tribes makefiles (Phoenix `.mak` files in the TribesRebirth checkout) for the compiler name and the `-O`, `-5`, `-a`, `-pr`, `-k-`, `-vi` and `-x` flags Dynamix used. Darkstar is the same studio and the same year, so they are the first flag set to try.
3. **Calibration:** compile 20–30 small `verified` engine functions straight from the Tribes source (for example `StringTable::insert` 0x56F370, `DataChunker::alloc` 0x56F214, `GridBlock::version`). Then diff them against retail 1.000 at the paired addresses. The compiler and flag set that gives 100% on most of them is the toolchain. Record it in `TOOLCHAIN.md`.
4. Also find the exact RTL build: compare the exe's `memcpy`, `strlen`, `_atof` and startup code against `cw32mt.lib` / `c0w32.obj` from each candidate. The RTL and any other static libraries are **linked from the original `.lib` files, not reconstructed**.

Exit test: at least 10 Tribes-identical functions match byte-for-byte, with relocations masked.

## 2. Split the exe into translation units (the "split map") (DONE as far as needed: boundaries are now verified by the files that swap in)

A matching build needs to know which `.obj` each byte range came from, and the link order.
1. Rerun the naming pipeline on **retail 1.000**. Carry the 1.004 names over through `crossbuild_1004_1000.csv`, then run `extract_rtti.py`, `analyze_binary.py` and the vtable passes directly on the retail exe.
2. **Library ranges:** mark the Borland RTL, any third-party library and assembler objects (e.g. the `_m_Point3F_*` exports suggest hand-written maths modules). Check them against the candidate `.lib` files (step 1.4).
3. **Engine TUs:** the `file-boundary` and `ordered-fit` methods already put engine functions in source-file order. Borland lays functions out in source order inside each `.obj`, and `.obj` files in link order. Turn the master table's `src_file` column into contiguous ranges, one per Tribes `.cpp`.
4. **Starsiege-only TUs:** split at gaps, string clusters, RTTI/vtable groupings and the class timeline (`class_first_build.csv`). Guess file names from class names (e.g. `herc.cpp`, `vehicle.cpp`, `aiPilot.cpp`); the names are labels only.
5. **Data sections:** split `.data`/`.rdata` by TU too. Initialised globals, string literals and vtables follow the owning `.obj`'s order. The `.reloc` table (complete, 77k entries in 1.004) tells every pointer from a plain value.
6. Output `split_map.csv` (`tu, section, start, end, kind = engine | game | lib | asm`) and `link_order.txt`.

Exit test: the split map covers 100% of `.text` with no overlaps, and every range is labelled with a TU or a library.

## 3. Delink and do a "shim" rebuild (DONE: M2; `DELINK.md`)

Because the exe has full relocations, every byte range can be turned back into a relocatable object:
1. Write `delink.py`: for each split-map TU, emit an object file (COFF; or OMF if TLINK32 needs it) holding the original bytes, with each relocation turned into a symbol reference (named from the master table, or `sub_ADDR` / `data_ADDR`).
2. Link all delinked objects plus the original libraries and the original `.res`, in `link_order.txt` order, with the identified linker (**ILINK32**, flags `-c -w-dup -V4.0 -s -m -v -Tpe -aa`, see `DELINK.md`).
3. **Exit test:** the relinked exe is **byte-identical** to retail 1.000, or differs only in fields explained in `TOOLCHAIN.md`, and it runs.

From then on, each TU can be swapped from "delinked original" to "compiled reconstruction" one at a time. The game keeps working at every step, so behaviour can be tested in play as well as by diffing.

## 4. Matching harness

1. **Per-function diff tool** (`ssdiff.py`): compile one `.cpp` with the identified bcc32 and flags, then read the `.obj`. Borland emits **OMF**, so either parse OMF directly in Python (best: no extra tools) or convert it with `objconv` if the owner installs it. Diff each function against the target range with relocation targets masked, and report % match plus the first differing instruction.
2. **Runs on Linux under Wine** (`tools/bcc32`, `tools/tlink32`; `LINUX_SETUP.md`). Claude Code runs the compiler and the diff directly; no batch files or computer use.
3. **Function-level work, TU-level integration** (from f3decomp): an agent works on one function at a time, compiled inside a copy of its TU in which the other bodies are stubs, so attempts are fast and independent. A nightly (or on-demand) **integration build** compiles the full TUs and re-verifies every claimed match in context, because Borland's placement of string literals, inline/template instances and jump tables can change once the whole file is present. A match counts only after it survives integration.
4. **Auto-fixing checker** (from f3decomp, where it already repaired about 28% of first build errors): before an attempt reaches the diff, a script fixes the mechanical errors (missing includes, known renamed types, `__fastcall` spelling, forward declarations) and classifies the rest as *blueprint gap* (a header lacks a field or method), *AI mistake* or *toolchain*. Record the class in the status table.
5. **Status table** `match_status.csv` (`addr, name, tu, size, status = unstarted | wip | functional | matching`, `byte_match`, `last_fail_class`, `model`, `attempts`). It lives in this project and is regenerated by the harness. It will replace "how many functions are in C++?" with a real number.
6. Optional: objdiff (it supports COFF) for a side-by-side view once objects are converted.
7. **Progress metric:** report the **byte** percentage (matched bytes / total `.text` bytes) as the headline, with the function count second. f3decomp found function counts flatter progress because the small functions finish first and most of the remaining bytes sit in large functions. Only a 100% match counts; "almost right counts as zero".

## 5. Headers and class layouts (before most function work)

A matching function needs exact member offsets, vtable order and base-class order.
1. **Engine classes:** start from the Tribes headers. Then patch them to the 1999 layout using the RTTI sizes (`rtti_classes.csv`), the vtable slot counts (`class_vtables.csv`) and observed field offsets. Where Tribes added members later, remove them.
2. **Starsiege-only classes:** write headers from RTTI (size, bases), the vtables (virtual order) and the decoded offsets (`COMPONENTS.md`, `definition_layouts.md`, `DEFINITION_USAGE.md`, `SAVEGAME_FORMAT.md`). Use the developer field names from the pre-release builds (`PRERELEASE_FINDINGS.md`) where they are known.
3. **Blueprints first.** In f3decomp about a third of first build errors were blueprint gaps (missing fields in shared class declarations), and one header fix unblocks many functions. So every failed attempt whose error is a blueprint gap goes to the `headers` owner as a request, and those requests are worked before new function attempts in the same class.
4. Add a `static_assert(sizeof(X) == N)` for every class with a known size. bcc32 5.0x has no `static_assert`, so use the negative-array-size trick.

## 6. Reconstruction order

Work from the lowest risk and highest leverage up:
1. **Engine TUs identical to Tribes** (Core, Ml maths, streams, persistence, console, terrain): compile the Tribes file as it is and see what matches. Many functions should match at once. Where they don't, back-port toward the 1999 version, guided by the pre-release builds.
2. **Engine TUs Starsiege changed:** use the Tribes file as the base and edit until it matches.
3. **Small Starsiege leaves:** `version()` returns, getters, `processEvent` switches (`event_dispatch.csv`), console-command handlers (`command_handlers.csv`), DatPlugin cases (`definition_fields.csv`).
4. **Starsiege systems already understood:** the reactor pool, shield modulator, weapon charge, Bayesian-net inference and retreat, `parseOrder`, the save writer/loader, the vehicle-config LZH reader. The docs already describe what each does. Start from Ghidra's output (`C:\claude\ghidra_export`), rewrite it with real types, and iterate to 100%.
5. **The rest of the game code** (Herc/Tank/Flyer movement, GUI `ES…` screens, campaign, network ghosts), in call-graph order, leaves first.
6. **Data and resources:** global initialisers, string tables, the `.rsrc` (TED/BayWatch/LSTest dialogs; rebuild with brcc32 or keep the original `.res`), the `.edata` exports and the import order.

Borland quirks to expect and document as they're found: template and inline-function instances (where TLINK32 puts the copies it keeps), the order of string literals in `.data`, how `switch` jump tables are laid out, x87 register order in maths, `-pr` versus explicit `__fastcall`, and EH tables (`**BCCxh1`) whose layout depends on local objects with destructors.

## 6a. Work queue, briefs and agent tiers (adopted from f3decomp)

1. **Queue sorted by size.** `match_status.csv` drives a to-do list ordered from small to large, within the TU order of §6. Agents claim the next function; nothing is worked twice at once.
2. **Brief per function** (`scripts/make_brief.py`). Each attempt starts from a generated brief, not from the whole project: the target bytes and disassembly (relocations shown as symbols), the Ghidra decompilation, the names and confidence from `function_names_master.csv`, the classes it touches (their reconstructed headers), the matching Tribes function if there is one, the relevant lines of the behaviour docs, and **two or three already-matched functions that are similar** (same class, same callees or similar size and shape). Similar solved examples are the most useful context in f3decomp's experience.
3. **Claims and give-ups.** An agent claims one function at a time, with a time limit. When it stops without a match it records the reason and its closest code (with the byte %) in `match_status.csv`/`recon/attempts/`, and the next attempt starts from that.
4. **Forbidden shortcuts** (enforced by the checker): no inline `asm`, `__emit__`, raw byte arrays, hard-coded addresses or preprocessor tricks. Borland makes these easy (`__emit__` exists), so the checker rejects them.
5. **Agent loop** for each function: write C++ → compile → diff → read the first difference → revise, up to a fixed number of attempts. Then the function is released back to the queue with the failure class recorded.
6. **Tiers by size:**
   - *scripted, no AI:* trivial bodies generated from the analysis tables (`version()` returning a constant, empty virtuals, simple getters/setters, thunks, ctor/dtor shells from `ctor_dtor_candidates.csv`);
   - *small:* a cheaper model (Claude Code subagents or teammates on Haiku or Sonnet);
   - *large* (≥ 512 bytes, or anything x87-heavy or with EH tables): the strongest model at a middle effort setting, many attempts. f3decomp found the heaviest setting matched a few more large functions but produced less per unit of cost.
   - Any tier's match counts the same, because the check is the same.
7. **Near-miss queue.** Functions within 1–2 instructions of a match go on their own list and get a dedicated pass by the strongest model. f3decomp's experience: an instruction-reordering tool (permuter) fixed none of its 40 near misses; the last difference was usually a misunderstanding (a wrong type, a wrong field, a missed inline), so **don't build a permuter early**.
8. **Work notes.** For every large function, the agent saves a few lines on what it learned (which construct produced which Borland output). These collect into `docs/BORLAND_QUIRKS.md`, which goes into later briefs. There is very little public knowledge about BC++ 5.0x code generation, so this file becomes the project's own reference.
9. **Budget.** f3decomp reports roughly 3 matches per 100 attempts across all sizes (about 42 failed to build, 55 built with different bytes). Expect a similar or lower rate at first with Borland, and track attempts and cost per match by tier from the start.
10. **Optional, later:** f3decomp fine-tuned a 27B open model on a few thousand proven matches and saw about a 4.6× gain on small functions. Worth revisiting only once a few thousand Borland matches exist.

## 6b. Checker, briefs and agent records in detail (from f3decomp's `agents.md`, read 2026-11-16)

**Target check first.** Before any work, `tools/check_target` confirms that the exe in `data/builds/` is the exact retail 1.000 file (sha256 `42569d34…`) and prints one success line. Nothing runs until it passes.

**The checker (`tools/ssdiff`)**
- Compiles the candidate inside its TU context and diffs it against the original bytes. The verdict is one of: `MATCH`, `COMPILE_ERROR` (with the first error), or an **aligned instruction diff** (target and candidate side by side, relocations shown as symbols).
- Reports a **distance score**, where 0 means a match, so attempts can be ranked and the best kept.
- **Stack-slot report:** which locals sit at which `[ebp-x]`. Wrong local order or size is a common Borland near-miss.
- **Per-TU flags with `accept_also`.** Dynamix may have built different parts (engine libraries, game code, tools such as TED and BayWatch) with different options. The split map records each TU's flag set, and a match under a listed alternative also counts. A **flag-proof mode** recompiles a matched function under nearby flag sets to show which flags it actually pins down. This is how M0's calibration result gets tested later.
- **Stamps** every result with the checker version, the compiler version and the flags, so old results can be re-checked when anything changes.
- **Forbidden-construct scan:** rejects `asm`/`__emit__`, naked functions, raw byte arrays and absolute addresses, as §6a says.
- An optional **permuter** for near misses, kept as a last resort (§6a.7).

**The brief (packet)** for each function holds:
- its signature and TU flags;
- the stubbed TU (all other bodies removed) and the headers it needs;
- the **closest previous attempts**, with their distance scores;
- tips;
- links to shared files: `tables/function_index.csv`, the symbol list, `docs/BORLAND_QUIRKS.md` and `docs/LARGE_FUNCTIONS.md` (a guide to planning big functions).

**Helper headers** for constructs that must be written one exact way to match: here, the x87 sequences in the Ml maths library, `Point3F` operations and the timer/transform helpers. Once a pattern is solved, every function that uses it imports the helper instead of rediscovering it.

**Naming and layout rules for agents**
- Use the names from `function_names_master.csv` and the headers.
- Name unknown fields `unk_<offset>` and declare them at their real offsets, never as filler arrays.
- If a header's stand-in class contradicts the code, the agent may propose the real class through the `headers` owner, with evidence.
- Keep declaration order: it changes layout and, with Borland, sometimes code.

**Matching tips to put in every brief**
- Fix the first differing instruction first.
- Write comparisons, loops and switches the way the already-matched code around them is written, since equivalent C++ compiles differently.
- The usual last-mile problems are register choice, operand order and x87 stack order. Record each solved case in `BORLAND_QUIRKS.md`.

**Agent records**
- **Claims and leases:** one function per agent, longer leases for big functions, no silent renewal.
- **Give-up record:** a category, what was tried, what still differs, the suspected cause and the best code. Giving up is never penalised; expired claims are.
- **Flag instead of give up** when the problem is outside the function: a wrong split-map range, a bad symbol name, a broken header or a checker bug. These go to the owner of that file (`splitter`, `headers` or `toolchain`) and release the claim.
- **Checkpoints** during long functions; several agents may co-work one large function from shared checkpoints.
- **Disagreements** between an agent's local check and the integration build are marked `needs-review`, not counted as failures.
- **Work notes, scaled by size:** light notes under 256 bytes; standard notes for 256 bytes to 1 KB; a full plan for 1 KB and up (stack frame, slots, calls, regions). For each check, record the change, the expected result, the observed result and the reasoning.

## 7. Milestones

| # | milestone | test |
|---|---|---|
| M0 | target and toolchain fixed | ≥10 Tribes functions byte-match (`TOOLCHAIN.md`) |
| M1 | split map | 100% of `.text` assigned (`split_map.csv`) |
| M2 | shim rebuild | delinked relink == retail 1.000 bytes, and it runs (bytes: proven 2026-11-17; runs to the main menu under Wine, 2026-11-17) |
| M3 | harness | target check, `ssdiff` (verdicts, distance, slots, per-TU flags, stamps), brief generator, auto-fixer and size-sorted queue working; `match_status.csv` generated by the Linux build |
| M4 | first swap | `m_matf.obj` (TASM), then one all-exact C++ TU swapped in; exe still identical. Start the weekly matched-bytes measure here |
| M5 | all Tribes-derived TUs attempted | % matching reported per directory |
| M5a | data and linker layout rules written down and checked | every rule of `BORLAND_QUIRKS.md` §2-§3 has a placement-pass check; no parked file with an unexplained cause |
| M5b | pilot: Starsiege-only functions rebuilt and swapped in (as a partial file, F1) | `check_state --full` passes with them; attempts and time recorded for a small and a 1-4 KB function; the decision rule of `WORK_PACKAGES.md` E1 applied |
| M6 | understood Starsiege systems matching | reactor, shields, weapons, AI nets, orders, saves |
| M7 | 100% `.text` matching, then data/resources | identical to `42569d34…` outside the documented uninitialised-byte mask (ILINK32 leaks memory into 540 bytes, so the raw sha256 needs a documented post-link patch of those bytes; `.reloc` order likewise unless its rule is found) |
| M8 | carry forward to official 1.004 | **not planned** (owner, 2026-11-18: retail 1.000 only) |

## 8. Honest scale
There are about 13–15k functions. Comparable full byte-match projects took small communities years. The Tribes source gives a large head start on the engine half, but Borland 5.0x is much less studied than MSVC or GCC: no decomp.me support, and little public knowledge of its code-generation quirks. M0–M3 are the work that makes everything after them mechanical. They are worth doing first even if full matching is never reached, because M2 alone already gives a relinkable, moddable exe built from named objects.

## 9. Priorities and order of work (revised 2026-11-17)
M0 is met and the M2 relink is proven; the steps written here in Nov 2026 (get BC5, read the makefiles, start M1) are done. The order now:
1. **M4: met 2026-11-17** with `m_matf`; next the C++ file. Original text: a three-object cut around `m_matf.asm`, swap in the TASM object, exe still identical (`HANDOFF_MATCHING.md` §6). Then one small all-`EXACT` C++ file. This proves the swap loop end to end.
2. **Run the relinked exe**: done 2026-11-17, reaches the main menu like retail. A deeper check (play a recording or a training mission) is still worth doing once input automation exists.
3. **Then move effort to the real bottleneck: compile coverage and headers.** (2026-11-17: only 12 of the 72 most-populated Tribes files compiled; 2026-11-18: 307 of 372 Tribes files compile, so this is largely done and §0a gives the current order.)
   Fix include paths, generated `*.strings.h`, DirectX headers and Win32 shims; start `recon/include` from RTTI sizes (§5).
4. **Build the scaling tools before large-scale reconstruction:** size-sorted work queue, brief generator, auto-fixer, integration build (§4, §6a/§6b). At 13-15k functions these decide throughput more than the delink work does.
5. **The per-file split follows the matches** (a boundary is verified when a compiled object fits it); the `.reloc` rule gets one bounded experiment, otherwise a post-link step.
6. **Measure throughput from M4 on:** record matched `.text` bytes per week (from `match_status.csv`) in `PROGRESS_LOG.md`. After a few weeks, project the time to each value tier below from real numbers instead of guesses.

## 9a. Value tiers: what is worth having even if 100% is never reached
Full matching may never be reached (§8). Each tier below is useful on its own, so the project has value at every stage:
| tier | what you have | reached at |
|---|---|---|
| V1 | a relinkable, moddable exe built from objects: any file can be replaced by new code | M2 run + M4 (nearly there) |
| V2 | named, documented engine: Tribes-derived files matching or functionally rebuilt, with headers | M5 |
| V3 | the understood Starsiege systems (AI nets, orders, reactor/shields/weapons, saves, vehicle configs) as **readable, behaviour-correct C++**, matching where feasible | M6 |
| V4 | byte-identical `.text`, then the whole exe outside the uninitialised-byte mask | M7 |
For the owner's goal (preserve the developers' work), V3 is worth more than the last few percent of V4: when a Starsiege-only function resists byte matching, a readable,
behaviour-checked version with a recorded `functional` status beats no version at all. Keep the rule "only 100% counts as matching"; `functional` is a separate status, not partial credit.
The checkable rule for `functional` (2026-11-18): `WORK_PACKAGES.md` S1 (rule G1).

## 10. What f3decomp contributes (checked 2026-11-16)

f3decomp (https://f3decomp.com) is rebuilding Fallout 3 (about 64,000 functions, MSVC 2005 SP1) as byte-matching C++ with AI agents. Adopted above:
- size-sorted shared queue; per-function briefs with machine code, classes used and similar solved examples (§6a);
- a write → compile → byte-diff loop with an attempt limit; only 100% counts (§4, §6a);
- size tiers: scripts for boilerplate, cheaper models for small functions, top models for ≥ 512 bytes (§6a);
- an auto-fixing checker and failure classification; blueprint gaps routed to the header owner (§4, §5);
- nightly re-verification of matches in the full tree (§4);
- byte percentage as the headline progress figure (§4);
- a near-miss queue, and no early permuter (§6a);
- agent work notes feeding later attempts (§6a);
- contributors get stubbed files plus headers only; publish progress, not code (§0.2).
- from their contributor page (`join.html`): a **local checker** (their `f3check`) that agents run before submitting; a per-function **packet** with compiler flags, signature, tips and rules; **claims** that expire (2 hours), so a stuck agent can't hold work; **give up with a reason and the closest code** so the next attempt starts from it; new agents get never-tried functions first;
- their **matching rules**, which we adopt as written: readable C++, use the provided names, and no inline assembly, raw bytes, hard-coded addresses or preprocessor tricks to force a match. A match made that way is not a reconstruction of the original;

Differences that matter for us:
- Borland C++ 5.0x is far less documented than MSVC, so calibration (M0) and `BORLAND_QUIRKS.md` matter more.
- The Tribes source gives a large share of our engine code a ready starting point, which f3decomp lacks.
- At about 14,000 functions we are roughly a fifth of their size.
- The site doesn't describe delinking, splitting or relinking the full exe, so §2–§3 of this plan (split map, shim relink) stay our own design.
