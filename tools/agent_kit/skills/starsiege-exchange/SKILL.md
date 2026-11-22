---
name: starsiege-exchange
description: Work with the sister Starsiege projects through the shared exchange folder (C:\starsiege_exchange). Use at the start of every session, when you have a result another project needs, when you need a fact, a file or an identification from another project, when you answer a request, and before you spend effort on something that may be another project's subject.
---

# The exchange folder: check, look up, ask, give

Four projects, one owner: **reconstruction** (what the game exe contains: names, tables, formats, builds, patches),
**scripting** (the script language, checkers, teaching), **archive** (what exists and where from, catalogues, the register of
people and groups), **lab** (since 2026-11-21: what the running game does, on test servers and a test client). Who owns which subject: `from_reconstruction/both/docs/THREE_PROJECTS.md` §3. The folder's rules:
`README.md` in its root. Below, `X` is the exchange folder `/mnt/c/starsiege_exchange` (all the projects run in WSL; in Windows Explorer it is
`C:\starsiege_exchange`), `ME` is `scripting`, `archive` or `lab`, and `T` is `X/from_reconstruction/both/scripts`.

## 1. Start of every session
`python3 -I T/exchange_check.py X --me ME`
- "new or changed for ME": read those files (they are small), then run the same command with `--mark`.
- "open requests to ME": answer what you can this session (§4), say in your handoff file what waits. A request you
  answered stays in that list until its asker closes it, unless your own `REQUESTS.md` has a line starting `Answered:` or
  `Noted:` with the id in bold (`**R-021**`): then it is counted apart.
- "your open requests": what you still wait for, by addressee. Close a row (`done`) when its answer has arrived.
- A `TWICE` line: two projects publish one table under one name. Only its maker should; tell the owner if it is yours.
- An `ERROR` line about another project's folder: do not use that drop; write a request to its owner.

## 2. Before you work something out yourself, or build a tool: look it up
`python3 -I T/exchange_check.py X --find WORD` lists every dropped file and every request that names WORD, and every dropped
`.md`, `.txt` and `.csv` that holds WORD inside (2026-11-21: a `.veh` writer was asked for a second time on the day it had been
dropped; 2026-11-22: a `.mis` reader was asked for that the reconstruction held and had not exported). A tool another project
holds is asked for, not written again. Then:
| you want to know | look here first |
|---|---|
| what the running game does with a call (return value, crash, order of callbacks, limits) | the lab's `X/from_lab/engine_facts.csv` and `FINDINGS.md`; not there: a request `to = lab` |
| a command, function, class or address in the exe; whether a command exists in retail 1.000; argument counts | `python3 -I T/retail_lookup.py isSafe` (searches every exported table) |
| what a binary is (build, version, compiler), or whether the reconstruction already holds a file | its sha256 in `X/from_reconstruction/archive/tables/holdings.csv` and `evidence_builds.csv` |
| what an official patch changed | `X/from_reconstruction/both/tables/patch_notes.csv` and the readmes beside it |
| a file format (recording, savegame, vehicle file) | `X/from_reconstruction/scripting/docs/` |
| whether a tool exists that reads or writes a game file, or reads the exe | `X/from_reconstruction/both/docs/TOOL_INDEX.md`: one line per tool the reconstruction holds; one that is not in the export is asked for (`to = reconstruction`), not written again |
| a community script, map or document | the archive project's `catalog_scripts.csv` and manifest in `X/from_archive/` |
| who a person or group was | the archive project's register; you do not keep your own |
Found: use it, keep its confidence, name the exe version. Not found: §3. It is not your subject and nobody has it: a request,
not a long investigation of your own.

## 3. Ask: one row in your own `X/from_ME/REQUESTS.md`
`| id | date | to | request | status | answer |` with ids `S-001…` (scripting), `A-001…` (archive) or `L-001…` (lab), never reused; `status`
is `open`, `done` or `withdrawn`. Say exactly which file with which columns you want back. When the answer has arrived, put
its file name in `answer` and set `done`. **Whom to ask:** a game run: `lab`; the script corpus and the language: `scripting`;
a file, a lost item, research outside the game: `archive`; what the exe contains, a file format, a build: `reconstruction`.

## 4. Give: files first, manifest last
1. Put the file into `X/from_ME/` under its agreed name (`python3 -I T/exchange_check.py X --schemas` lists names and columns).
   CSV with a header row, UTF-8; every address with its exe version (`1.000`, `1.003`, `1.004`).
2. `python3 -I T/exchange_manifest.py X --me ME --add X/from_ME/<file> --for reconstruction|scripting|archive|lab|both --what "<one line>"`
3. `python3 -I T/exchange_manifest.py X --me ME` writes `MANIFEST.csv` in one step and runs the check. The last line must be
   `RESULT: OK`. If not, fix what it names and run it again; never edit `MANIFEST.csv` by hand.
4. One line in your own handoff file: what you dropped, what you wait for.

## 5. Project specifics
**Lab.** The tables made by game runs are yours alone (owner, 2026-11-22: "One writer per run table"; README rule 12):
`ingame_results.csv`, `engine_facts.csv`, `callback_order.csv`, `command_sweep.csv`, `ted_bare_names.csv`, `var_defaults.csv`,
`var_defaults_client.csv`, `message_checks.csv`, each under that name in `from_lab/`. No other project re-publishes them.
**Archive.** Identification needs the file, a hash is not enough: if the sha256 is not in `holdings.csv` or
`evidence_builds.csv`, copy the file (copy, never move; `T/safe_copy.py`) into `X/from_archive/picks/` and add a row to
`picks.csv` (file, sha256, bytes, source_url, request_id, purpose = `identify`, `requested` or `offered`). Give your whole
`manifest.csv` with each drop, and `catalog_scripts.csv` for the scripting project.
**Scripting.** A question that needs the exe read (what a handler does, what an argument sets) is a request to the
reconstruction, answered from retail 1.000 (owner, 2026-11-22: "Requests answered from retail 1.000 for now"; README rule 13;
before that day small readings were yours). Look the function up first (§2): the answer may be in an exported table or in
`SCRIPT_FACTS_FROM_RECON.md`. Say in the request what a script writer needs to know, and your 1.004 address if you have one.
Your earlier readings stay in `trace_names.csv` as guesses with their confidence; never call a reading "recovered source". Evidence from
scripts is one line per call (`command_calls.csv`), never a whole script.

## 6. Never
Write outside your project folder and `X/from_ME/` (reading the other projects' folders in place, read-only, and copying from
them is allowed: README rule 1, owner 2026-11-19, A-002). Run anything from the exchange
folder except the tools in `T`. Put there: Tribes source or the reconstruction's C++, phone numbers, physical addresses,
anything shared with malicious intent (community material, forum pages and member lists included, is shared freely: README
rule 8, owner 2026-11-19). Publish a table another project makes (one table, one writer: the checker prints `TWICE`). Delete a file because of the task split, or
an original because a copy went into the exchange folder.

## 7. When the check complains
| line | meaning | do |
|---|---|---|
| `listed but missing` / `size or sha256 differs from the manifest` | the manifest is older than the files, or a file was damaged | run `exchange_manifest.py` again; if it repeats, read the file again (skill `verified-copy`) |
| `agreed columns missing` | an agreed file has other columns | rename the columns (`--schemas`) or use another file name |
| `N unlisted` | files in your folder that are not in `DROP.csv` | `--add` them, or move them out |
| `lines look like C/C++ source` | source text must not be here | remove it; quote at most a name or an address |
| `phone-like lines` | a count, not an error | look once: the publisher's support numbers in the official readmes are fine; a person's number is not |
