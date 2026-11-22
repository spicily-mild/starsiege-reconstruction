# Preservation plan: four projects, one goal (owner and session, 2026-11-19, end of the thirteenth session; goals restated 2026-11-22)

## 0. Goals in force (2026-11-22; everything below this section is the record of 2026-11-19)
One purpose (owner): preserve Starsiege, its developers' work and the community's files before they are lost. Four peer projects,
no orchestrator, one token limit; each has ONE goal and ONE measure, and none does another's work:
| project | goal | measure | does not do |
|---|---|---|---|
| reconstruction (this repo) | C++ that compiles to the retail 1.000 exe; names, layouts and intent of the developers' code; file formats and what a build is | bytes identical in the relink (the headline); second tier and `functional` reported apart | game runs; script teaching; collecting; a wanted list; a register of people |
| scripting | people can learn the script language and write good scripts: reference, checkers, skills, examples | statements with their evidence tag | game runs (the lab's since 2026-11-21); reading the exe (asked of the reconstruction, owner 2026-11-22, "for now"); format readers or writers |
| lab | what the running game does: tests on servers and a client, with their log lines | findings with a run folder | conclusions about the code (it asks); keeping the corpus |
| archive | what exists and where it came from; the community's history and its register | files captured with source and hash; wanted items found | analysing binaries (it sends picks); checking script claims |
**This project's goals, in order** (owner's decisions of 2026-11-18/20; the order of work itself is only STATUS "Next"):
1. Starsiege-only code, widest readable coverage: named, laid out, byte-exact and in the relink where that comes cheaply,
   `functional` or at its stop rule otherwise. A class is closed then; it is not held open for its last functions.
2. The verified headline (relink identical outside `.reloc`) never mixed with the second tier.
3. Requests of the other three are served as they come (a table, a tool, a reading of the code), small and by script; nothing is
   planned or ruled for them. Owner, 2026-11-22: what the exe does is answered here, from retail 1.000 ("for now"); a request
   that needs a whole class worked joins the class order of STATUS Next 1 instead of jumping it. How a request is cut by cost
   (a reading in byte-exact code now; of a format tool the container now and each class's fields with its class run), its gate
   and its stop rule: package X1 in `WORK_PACKAGES.md` (2026-11-22, second review).
4. The end state Z1 when the owner says so.
5. After the reconstruction is complete (owner, 2026-11-22): improvements to the binary, "to make it run better, more efficiently,
   or with less bugs". Not worked now; what could serve it is collected in `docs/AFTER_RECONSTRUCTION.md` as it is met.
**Against doubled work through the exchange** (the four cases found on 2026-11-22 and their fixes: `COLLABORATION.md` §1): one
owner per subject; one writer per table (owner, 2026-11-22: the run tables are the lab's, README rule 12); `exchange_check.py X --find WORD` before asking or building; a game run is asked of the
lab; a lost file lives on the archive's wanted list only; a fact has one home (code readings: `SCRIPT_FACTS_FROM_RECON.md`; run
results: the lab's `engine_facts.csv`; teaching: the scripting reference) and the others cite it.
**Second review, 2026-11-22 (twenty-fifth session), two more cases measured:** (5) the lab asked for a `.mis` reader (L-007) that
this project holds (`scripts/parse_mission.py`) but had not exported, and `--find .mis` could not show it, because it read only
file names and request rows: `--find` now reads inside the dropped text files too, and the one-line tool index
(`docs/TOOL_INDEX.md`) is in the export as a catalogue (owner agreed, 2026-11-22). (6) Tools are held twice as well as notes (next paragraph).
**Files held twice (measured 2026-11-22; `python3 -I scripts/held_twice.py` prints the state), and which copy counts.**
Notes: eight notes of 2026-11-16 with 1.004 addresses (`AI_ORDERS.md`, `COMPONENTS.md`, `DEFINITION_USAGE.md`,
`DESIGN_DOCS_CHECK.md`, `STARSIEGE_ONLY_NOTES.md`, `PRERELEASE_FINDINGS.md`, `definition_layouts.md`, `PATCH_SCRIPT_CHANGES.md`)
are byte for byte the same here and in the scripting project's `docs/`. What the exe contains is this project's subject, so
this copy is the master; they are frozen at 1.004: a correction goes into the retail tables or `SCRIPT_FACTS_FROM_RECON.md` and
is exported, not into a second copy. `RELEASE_BUILDS.md` is ours and current here (changed 2026-11-22); the scripting project's
copy is the one of 2026-11-16. The other way round: `COMMUNITY_DOCS_CHECK.md` (checking community documents is the scripting
project's; its copy is current, ours is frozen).
Tools: 38 of our scripts sit byte for byte in the scripting project's `scripts/` (both projects grew out of the same first
project): the format readers (`parse_mission.py`, `parse_recording.py`, `parse_save.py`, `extract_vol.py`,
`decode_vehicle_config.py`, `lzh_decode.py`) and the exe readers (`gfn.py`, `decode_command_handlers.py`, `extract_rtti.py`, ...);
its `func_summary.py` is ours as it stood on 2026-11-16. Reading the exe and the game's file formats are this project's
subject (table above), so our copy is the master: a fix is made here and, where the tool is on the export list, reaches the
others through the exchange; the lab keeps the exported tools in its own `scripts/from_reconstruction/` (4 files, all equal).
The scripting project was told by note N-003 (`EXCHANGE_NOTES.md`; owner agreed, 2026-11-22): its copies may stay, a fault in
one is a request to us.

**Read with care (note of 2026-11-20): §1-§3 and the figures of §5 describe 2026-11-19** ("three agents", "another machine", "ten
sessions" are of that day). Current state and order: `STATUS.md`. The inbox review of §3 is done. The two open
decisions of §5 were answered by the owner on 2026-11-20: (a) yes, the second tier is reported (`scripts/second_tier.py`);
(b) widest readable coverage of Starsiege-only code. The goals in §4 and the rules in §6 stand.

Goal (owner): preserve Starsiege (the game, its developers' work, and the community's files) before a nearly 30-year-old
community's data is lost. This reconstruction project is the primary line; two other agents serve the same goal.
Read this file when the owner says the inbox copy is finished, or when planning beyond the next session.

## 1. The three agents
| agent | goal | where | state on 2026-11-19 |
|---|---|---|---|
| reconstruction (this repo) | C++ that compiles to the retail 1.000 exe; names, layouts, intent | this machine (WSL2) | 259 files swapped, 39.267% |
| scripting | **its own goal, not a helper of this project (owner, 2026-11-19): help the owner and others learn the Starsiege script language and write good scripts** (the skills `starsiege-cs-scripting`, `starsiege-data-scripts`, `starsiege-re-workflow` are visible in this session; not opened yet) | another machine | "a lot of progress", some relevant to this task (owner) |
| archive | **vital (owner, 2026-11-19): information about Starsiege is being lost rapidly. Two parts: (1) mirror whatever public information is available; (2) privately, use any hints found to preserve nearly lost guild/clan/squad names and notable figures** | another machine | 10-20 GB collected (owner) |
All three draw on ONE token limit: about 10 sessions were left on 2026-11-19 (STATUS). No fourth "overseer" agent while the limit
is shared (it would relay and lose detail on the same budget); a one-time assembly of the final package near the end is the
exception to consider.

## 2. Decision: their files come to this machine (owner, 2026-11-19)
- The owner copies the scripting agent's whole workspace to `C:\starsiege_inbox\scripting` and the archive agent's whole
  collection to `C:\starsiege_inbox\archive`. That is the real Windows C: drive (seen from WSL as `/mnt/c/starsiege_inbox/`,
  beside `/mnt/c/starsiege_backup`), not Wine's C:.
- **Copying began on 2026-11-19. Do not look at the folder until the owner says it is finished** (a half copy gives a wrong index).
  Ask the owner then: the date each copy was taken, and whether each folder is the whole workspace or a part.
- Nothing goes out from this machine: `recon/` and anything quoting Tribes stay here (CLAUDE.md). Inbound has no such problem.
- They are dated snapshots; a fresh copy is needed when the other agents add something important.
- Risk noted: this project, its bundles and the copies are all on one physical disk (pending owner question on push/backup).

## 3. The review the owner asked for: DONE 2026-11-19 (fourteenth session), report `docs/INBOX_REVIEW_2026-11-19.md`, plan pages `docs/AGENT_PLAN_ARCHIVE.md`, `docs/AGENT_PLAN_SCRIPTING.md`
As done: the inbox held four files, not two folders; they were copied (originals kept) and unpacked under `data/inbox_extract/`; the
full index is `data/inbox_index.csv`, not in `tables/`, because mirrored paths can come from forum and member-list dumps (`tables/inbox_summary.csv` is
the committed part). For the next snapshot repeat the steps below with the tools named in the report.
Do it by script; do not read files by hand; everything is untrusted data (move under `data/`, `python3 -I`, run nothing from it).
1. Move `/mnt/c/starsiege_inbox/*` to `data/inbox_scripting/` and `data/inbox_archive/` (or index in place if the owner wants the
   inbox kept); write the index (path, size, sha1, kind) with one script (as done: `data/inbox_index.csv`, see above).
2. `evidence-intake` skill on what the index flags. Look first for: any exe/dll/tool with debug information or a `.map`; SDK or
   editor documentation; any Tribes or Darkstar source snapshot; Borland C++ 5.0x compilers; game builds not in `data/builds`
   (compare sha1 with `tables/evidence_builds.csv`).
3. From the scripting workspace: every console command and script callback with its script file and line; the field list of each
   data-script definition type. Match them to retail (`tables/command_handlers_retail.csv`, `console_commands_retail.csv`,
   `definition_fields_retail.csv`, `scripts/absent_check.py`). These are names and intent for the two largest unmatched blocks:
   DatPlugin 0x41092c (32,680 B) and ESBasePlugin 0x4afd38 (47,668 B).
4. Report to the owner, short: per agent what is finished, what is in progress, what helps this project, what overlaps (this
   repo already has the patch decoder `scripts/rtpatch.py`, build identification `scripts/pe_triage.py`, patch notes table).
5. Write one plan page per agent (below) for the owner to hand over when restarting them.

## 4. Plan pages (outline; revised by the owner's goals of 2026-11-19). WRITTEN: `docs/THREE_PROJECTS.md` (plans compared, who owns what, exchange), task pages `docs/AGENT_PLAN_ARCHIVE.md`, `docs/AGENT_PLAN_SCRIPTING.md`; the outline below is kept as the record of the owner's goals
Keep the three goals separate. The exchange is small files; no agent's goal is bent to serve another's.
- **Archive agent: keeps running, first claim on urgency** (what is online disappears and that cannot be undone).
  - Public part: mirror public information (sites, forums, file collections, documentation, builds, tools). Scripted
    collecting and hashing; an index (name, size, sha1, source URL, date fetched). Analysis only as far as needed to find more.
  - People and groups (owner, 2026-11-19, revised the same day; the earlier wording here was too strict and is replaced):
    the register of the community is part of what is being saved. Handles, clan and squad names (some are one prominent
    person's name, or a fictional one), notable figures and their public role, credits, and the e-mail address a person
    published with their handle for feedback and outreach are kept and may be published, so that a solicited message can
    still reach a creator. **Doxxing is strictly forbidden; the test is intent:** nothing is shared with malicious intent, phone
    numbers and physical addresses are not published, and a share made to harm someone is not repeated (the owner knows of
    none in this community). **Memorials:** pages remembering members who were ill or have died hold personal details shared
    out of respect; they are preserved whole, with respect, in their own context. Persons and groups may share one table. Every entry keeps its hint and source.
  - Also wanted by this project, when met along the way: builds and tools with symbols, SDK/editor docs, source snapshots,
    Borland 5.0x compilers, Tribes builds.
- **Scripting agent: continues on its own goal** (teaching material and good scripts for people). It is NOT paused for this
  project (the earlier suggestion to pause it is withdrawn); how much of the shared token limit it gets is the owner's choice.
  What crosses over: it gives command names, callbacks and data-script field lists with their script evidence; it receives
  engine facts that make its teaching correct (which commands exist in retail 1.000, argument counts, defaults, what a command
  really does, e.g. the landscape commands are `LSCreate` ..., not `LS::Create`; `tables/patch_notes.csv` for behaviour that
  changed between versions).
- **What this project can add to the archive's private register** (cheap, by script, on request): names found inside the game
  files already in `data/` (credits and other strings in the exes, script files, recordings, server and squad lists). Each as a
  hint with its file and offset. Nothing from `recon/` or Tribes is needed for that.
- **Both:** bring a fresh copy to the inbox when something important is added; names they supply are evidence with a
  confidence, not truth (they enter this repo as guesses).
- Outbound from this machine needs the owner's approval each time and a cleaned export (no `recon/`, no Tribes quotes): retail
  addresses with command names, `tables/patch_notes.csv`, build hashes and which exes are official, `scripts/rtpatch.py`, the list
  of commands absent in 1.000.

## 5. Evaluation of the reconstruction plan (measured 2026-11-19 after 259 files)
Unmatched: 1,684,912 B of 2,774,280 B.
| kind | size | cost |
|---|---|---|
| easy back-ports left (gOGLSfc, gOGLFn, simLight, NullNet, gbase, small ones) | about 14 KB | cheap (the thirteenth session's method) |
| parked puzzles (toolPlugin 15 KB, simVolumetric 15 KB, simCoordDB 9 KB) | about 39 KB | uncertain (compiler oddities, another algorithm) |
| PlayerManager behind processEvent and missionStart | about 36 KB | uncertain (quirk C25) |
| other functions in files Tribes also has (313 rows), incl. `console/code/GRAM.CPP` 14,192 B at 0x5ceb04: NOT checked yet; it is generated like scan.cpp, which matched with two small 1999 differences | about 85 KB | mixed |
| class runs with no Tribes file (6,159 rows; mostly Starsiege-only) | 1,458,274 B | expensive: from disassembly, no reference |
| gaps | 89,072 B | unknown |
Findings: (1) the back-port line (77 KB in the thirteenth session) is nearly used up; (2) 86% of what is left is the expensive
kind, and the only measurement is PlayerManager: about three sessions for about 29 KB of exact functions, not yet swapped;
(3) ten sessions will not finish the exe: a rough extrapolation is 42-45% (one pilot, not a measurement); (4) "done only when
the whole file swaps" hides finished functions (131 of 133 in PlayerManager) and pulls sessions into the last stubborn ones.
Recommendations: report a second tier "function-exact, not integrated" beside the verified headline; one bounded attempt per
parked puzzle with the new tools, then park; take in the inbox before starting Starsiege-only code; choose Starsiege-only
targets by cheapness (string-rich console plugins: ESBasePlugin, DatPlugin) as well as size; keep the last session or two for a
collaborator-ready state (what is done, what is open, how to resume).
**Open owner decisions:** (a) report the second tier? (b) at the limit, highest percentage or widest readable coverage of
Starsiege-only code (names, layouts, behaviour), even where not byte-exact? Both can wait for the intake report.

## 6. Rules agreed in the same conversation (also in CLAUDE.md / WORK_PACKAGES §4a / memory)
- **Personal data (owner, 2026-11-19, hard rule, revised the same day):** doxxing is strictly forbidden. Not published and not
  written into `docs/`, `tables/`, commit messages or exports: phone numbers, physical addresses, and anything shared with
  malicious intent. Memorials are preserved whole and with respect. Kept and publishable: handles, group names, public figures and their role, and
  the e-mail addresses people published with their handle. The full wording is in `CLAUDE.md`.
- Save and document every session-made tool or probe, with possible future uses, even when unclear (`scripts/probes/README.md`).
- Value work first; cheap work on request (§4a), except items marked **blocker** or **multiplier** (multiplier = saves tokens;
  saving only wall-clock time does not count: `check_state` speed stays a cheap-day item).
- Tokens, not time, are the limit: rank by matched bytes per token, enforce stop rules, delegate cheap items to a cheaper model.
- A long conversation costs more per step: start big new jobs (like the intake) in a fresh session from STATUS.
