# Preservation plan: three agents, one goal (owner and session, 2026-11-19, end of the thirteenth session)

Goal (owner): preserve Starsiege (the game, its developers' work, and the community's files) before a nearly 30-year-old
community's data is lost. This reconstruction project is the primary line; two other agents serve the same goal.
Read this file when the owner says the inbox copy is finished, or when planning beyond the next session.

## 1. The three agents
| agent | goal | where | state on 2026-11-19 |
|---|---|---|---|
| reconstruction (this repo) | C++ that compiles to the retail 1.000 exe; names, layouts, intent | this machine (WSL2) | 259 files swapped, 39.267% |
| scripting | Starsiege `.cs` scripting knowledge and skills (the skills `starsiege-cs-scripting`, `starsiege-data-scripts`, `starsiege-re-workflow` are visible in this session; not opened yet) | another machine | "a lot of progress", some relevant to this task (owner) |
| archive | preserve official and unofficial hobby files found on the open internet | another machine | 10-20 GB collected (owner) |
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

## 3. The review the owner asked for (first job of the next session, in a fresh context)
Do it by script; do not read files by hand; everything is untrusted data (move under `data/`, `python3 -I`, run nothing from it).
1. Move `/mnt/c/starsiege_inbox/*` to `data/inbox_scripting/` and `data/inbox_archive/` (or index in place if the owner wants the
   inbox kept); write `tables/inbox_index.csv` (path, size, sha1, kind) with one script.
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

## 4. Plan pages to write after the review (agreed outline)
- **Archive agent: keeps running** (files online disappear and that cannot be undone), restricted to scripted collecting and
  hashing: no analysis of what it collects. Priorities for it: builds and tools with symbols, SDK/editor docs, source snapshots,
  Borland 5.0x compilers, Tribes builds, then everything else. Output: an index (name, size, sha1, source URL, date).
- **Scripting agent: one short session** to finish and export what it knows (command list with evidence, data-script field
  lists, notes on behaviour), then paused until the limit resets, unless the review shows cheap work that feeds this project.
- **Both:** bring a fresh copy to the inbox when something important is added; names they supply are evidence with a confidence,
  not truth (they enter this repo as guesses).
- What this project can give them needs the owner's approval each time and a cleaned export (no `recon/`, no Tribes quotes):
  retail addresses with command names, `tables/patch_notes.csv`, build hashes and which exes are official, `scripts/rtpatch.py`,
  the list of commands absent in 1.000 (e.g. the landscape commands are `LSCreate` ..., not `LS::Create`).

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
- Save and document every session-made tool or probe, with possible future uses, even when unclear (`scripts/probes/README.md`).
- Value work first; cheap work on request (§4a), except items marked **blocker** or **multiplier** (multiplier = saves tokens;
  saving only wall-clock time does not count: `check_state` speed stays a cheap-day item).
- Tokens, not time, are the limit: rank by matched bytes per token, enforce stop rules, delegate cheap items to a cheaper model.
- A long conversation costs more per step: start big new jobs (like the intake) in a fresh session from STATUS.
