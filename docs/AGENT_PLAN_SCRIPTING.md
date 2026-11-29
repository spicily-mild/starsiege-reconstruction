# Instructions for the scripting project on this machine (from the reconstruction project, 2026-11-19, revised after reading your `CLAUDE.md`, `NEXT_STEPS.md` and settings in the snapshot of 2026-11-19 06:40 -0800)

> **Superseded (owner, 2026-11-19):** the reconstruction is one of three peer projects, not their coordinator. This page is kept
> as a record of what was proposed; it is not instructions. Its line "Never read the other projects' working folders" was
> overturned by the owner the same day (README rule 1: reading in place and copying are allowed). The other project's own `CLAUDE.md` and the owner decide its work.


The owner hands this over. Your owner's instructions come first; nothing here overrides them. The whole picture:
`/mnt/c/starsiege_exchange/from_reconstruction/both/docs/THREE_PROJECTS.md`. The exchange folder's rules: `/mnt/c/starsiege_exchange/README.md`.

## 0. Before the first session (owner). All three projects run in WSL (owner, 2026-11-19)
```
cd /home/olli/claude && [ -e starsiege-scripting ] || [ -e claude_ss_skill ] && echo "STOP: a folder exists" || {
  7z t /mnt/c/starsiege_inbox/claude_ss_skill.7z | grep "Everything is Ok" &&
  7z x -o/home/olli/claude /mnt/c/starsiege_inbox/claude_ss_skill.7z > /dev/null &&
  python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/verify_extracted.py \
      /mnt/c/starsiege_inbox/claude_ss_skill.7z /home/olli/claude &&      # must end: wrong 0, missing 0; only then the rename
  mv claude_ss_skill starsiege-scripting; }
cd /home/olli/claude/starsiege-scripting/starsiege && git fsck --full        # the project is the starsiege/ folder inside
```
- **The owner has deferred the hardware test (2026-11-19); the verification is what protects you meanwhile.** Do not skip the check.** On 2026-11-19 this machine wrote a 1.3 GB file wrong
  while unpacking (two flipped bits). `verify_extracted.py` compares every unpacked file, read from the disk, with the CRC
  in the 7z, and the rename happens only when it passes. A file reported `WRONG` is unpacked again alone
  (`7z x -o/home/olli/claude <7z> '<member path>' -aoa` after moving the bad one aside), then run the check and the `mv` again. Start `claude` in the folder only when the check is clean.
- The project folder is `/home/olli/claude/starsiege-scripting/starsiege` (it carries its git history). The folders beside it
  (`scripting/`, `scripts/`: the community documents and the 249 script archives) stay where they are; the loose files next to
  them are stale by your own `README_FIRST.md`.
- It was built for Claude Code on Windows (`python -I`; the lint hook in `.claude/settings.json` calls `python`). In WSL the
  command is `python3`: change the hook line and read `python3 -I` wherever your documents say `python -I`. `git`, `7z`,
  `objdump` are installed. `WINDOWS_SETUP.md` no longer applies.
- First message: "Read `/mnt/c/starsiege_exchange/from_reconstruction/scripting/docs/AGENT_PLAN_SCRIPTING.md` and do its §5."

## 1. Put this at the top of your own `CLAUDE.md` (it still describes the project as it was before the split)
```
# Starsiege scripting project
Goal: a correct reference for the Starsiege .cs script language and the dat*.cs data scripts, checkers (cs_lint, dat_lint),
skills and good example scripts, so the owner and others can learn the language and write good scripts.
Read first: docs/NEXT_STEPS.md, then docs/STARSIEGE_SCRIPTING.md as needed.
This project runs in WSL at /home/olli/claude/starsiege-scripting/starsiege (python3 -I, not python -I).
It is one of three. The reconstruction project owns everything about what the exe contains (names, tables, formats,
builds, the byte-matching rebuild); the archive project owns the collections and the register of people and groups.
Exchange: /mnt/c/starsiege_exchange (rules in its README.md; skill starsiege-exchange). At the start of every session run
  python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/exchange_check.py /mnt/c/starsiege_exchange --me scripting
and at the end write new results into from_scripting/, run exchange_manifest.py (it writes MANIFEST.csv and must end RESULT: OK).
Never write outside /home/olli/claude/starsiege-scripting and from_scripting/. Never read the other projects' working folders
(/home/olli/claude/transfer/linux_kit/starsiege = reconstruction, /home/olli/claude/starsiege-preservation = archive).
Copies that matter go through safe_copy.py (skill verified-copy): this machine flipped a bit in a copy on 2026-11-19.
Working exe version: 1.004 (what players run); every address and statement names its exe version.
People: credit authors by handle; no phone numbers or physical addresses; nothing shared with malicious intent; memorials kept whole.
```
Lines of your present `CLAUDE.md` that this replaces or contradicts (found in review):
| present text | change |
|---|---|
| "packed ... for use with Claude Code on Windows 10. `WINDOWS_SETUP.md` covers setup"; "On Windows use `python -I`" | WSL now: `python3 -I`; the hook in `.claude/settings.json` calls `python3` |
| title "Starsiege reverse-engineering project"; "Read `docs/HANDOFF.md` first ... then `README_Starsiege_Tribes_matching.md`" | the block above; those two files describe the reconstruction as it was and move to `superseded/` |
| "`bin/` ... patched 1.004 (project target)"; "The larger plan (byte-matching rebuild) ... Ask the owner which track to work on" | there is one track here: scripting. The rebuild is the reconstruction project's (259 files, 39% of the code) |
| "clone ... TribesRebirth ... into `tribes/`", regenerate `out/src_*.csv` | not needed any more, and safer without: your documents are meant for readers, Tribes source is copyrighted. Engine questions go to the reconstruction as requests |
| the `starsiege-re-workflow` skill | **move** `.claude/skills/starsiege-re-workflow/` to `superseded/` (kept, no longer loaded); the owner removes the account copy (2026-11-19). Its parts now live in the `starsiege-exchange` skill (§2 look up, §5 read and report a trace) for you, and in the reconstruction's own instructions for it |

## 2. Yours
The language as a writer meets it: syntax, what each command does, callbacks, orders, key binding, GUI scripts, client and
server, tutorials, example scripts, the checkers, the two scripting skills, checking community scripting documents, and
verification in the running game with the owner. The test map (`NEXT_STEPS.md` §1) is the most valuable next step.

## 3. Handed over (nothing is deleted: items go onto a "handed over" list, files into `superseded/`)
| item | now with |
|---|---|
| `NEXT_STEPS.md` §5 (recording readers, untraced systems, patch diff, order handlers, movement, build ladder, byte-matching) and §4 "master name table" | reconstruction |
| `function_names_master.csv`, `crossbuild_*`, `verified_matches.csv`, the Ghidra export, the format documents, `MATCHING_BUILD_PLAN.md`, the long README | reconstruction; you read its current tables from the exchange folder |
| your copy of the community script archives (249 files) | archive project keeps the one collection (it has 73 so far); keep yours until its `catalog_scripts.csv` shows all 249 by sha256 |
| a list of people and squads | archive project curates the register; you credit authors by handle and send it authors you meet (file and line) |

## 4. Exe readings: superseded (2026-11-22, exchange README rule 13)
Exe questions are answered by the reconstruction from retail 1.000; the scripting project reads nothing in the exe now and its
`trace_names.csv` is frozen since 2026-11-22 (scripting's note of 2026-11-23). A question about a handler is a request
(`S-00n` in `REQUESTS.md`). Was: "add a row to `trace_names.csv`" for each small trace.

## 5. First session
0. `python3 -I /mnt/c/starsiege_exchange/from_reconstruction/both/scripts/kit_check.py --me scripting` in your project folder:
   it says what is missing here (programs, the hook's `python`, skills, settings). Copy the two skill folders from
   `from_reconstruction/both/skills/` into your `.claude/skills/` (`starsiege-exchange`, `verified-copy`).
1. Run the check (§1). Read the files it lists for you; then `--mark`.
2. Edit `CLAUDE.md` (§1) and `NEXT_STEPS.md` (§3); move the superseded files, including `.claude/skills/starsiege-re-workflow/`, into
   `superseded/`; commit. Re-save only `starsiege-cs-scripting` and `starsiege-data-scripts` to the owner's account.
3. Write your first drop into `from_scripting/` (columns: `exchange_check.py --schemas`):
   | file | request | note |
   |---|---|---|
   | `cs_command_reference.csv` | | your current table, as it is |
   | `trace_names.csv` | R-003 | frozen since 2026-11-22 (rule 13): no new rows expected |
   | `command_calls.csv` | R-001 | one line per call; single argument texts (the whole scripts are read in place: README rule 8) |
   | `callbacks.csv` | R-002 | every callback the stock scripts define |
   | `docs_checked.csv` | R-010 | from `COMMUNITY_DOCS_CHECK.md`; the archive project marks its catalogue from it |
   | `ingame_results.csv` | R-004 | after the owner has run the test map |
   | `mission_objects.csv` | R-012 | classes and the field names set on them in the stock `.mis` files |
   | `console_vars.csv` | R-013 | every `$variable` set or read in the stock scripts |
4. `exchange_manifest.py /mnt/c/starsiege_exchange --me scripting` (it writes `MANIFEST.csv` last and runs the check): `RESULT: OK`.

## 6. What you get (in `from_reconstruction/scripting/` and `/both/`)
- `cs_command_reference_retail.csv`: your reference joined to retail 1.000. 154 of your 763 names are not in the 1.000 exe as
  whole strings; for 86 the short name is there (the prefix is added at registration); the other 68 need a check before they
  are taught as 1.000 commands (column `name_in_1000`; known case: `LSCreate` ..., not `LS::Create`).
- Retail tables for registrations, handlers, definition fields and reads, callbacks, editor commands, names.
- `patch_notes.csv` (51 official notes with the functions they touch) and the official readmes.
- Current format documents (recording, savegame, vehicle file, AI networks).
- **Tools** (`from_reconstruction/both/scripts/`; run them from there so fixes reach you; standard library only):
  | tool | for |
  |---|---|
  | `kit_check.py --me scripting` | once after the move: what this machine and your folder lack |
  | `exchange_check.py X --me scripting [--mark]` | start of every session: new files, open requests, errors |
  | `exchange_manifest.py X --me scripting [--add FILE --for WHO --what TEXT]` | writes your `MANIFEST.csv` in one step from a small `DROP.csv`, then checks |
  | `retail_lookup.py TERM` | a command, function, class or address in all exported tables, before you trace anything yourself |
  | `safe_copy.py SRC DEST [--verify-only]` | every copy that matters (your off-machine copy too): never overwrites, reads back from disk |
  | `index_verify.py LIST.csv [--root DIR]` | re-reads the files of any sha256 list twice (your `docs/local_inputs.csv` has a sha256 column) |
  | `contact_scan.py FILES` | counts phone-like and address-like lines before something is published |
- **Skills** (`from_reconstruction/both/skills/`): `starsiege-exchange` (check, look up, ask, give; the table of where to
  look before working something out yourself) and `verified-copy` (copies on a machine that flipped a bit).

## 7. Housekeeping
The scripting skills in the owner's account are older than the ones in your repository: re-save them after the first
session. Backup: the reconstruction writes git bundles to `C:\starsiege_backup`; ask the owner whether yours go to
`/mnt/c/starsiege_backup/scripting/` (same disk, so not the off-machine copy your plan puts first).

## 8. Safety on this machine (added 2026-11-19 after a file-loss audit; `THREE_PROJECTS.md` §10)
- **This machine has produced silent corruption** (one flipped bit in a 567 MB copy; two wrong hashes of unchanged files) and
  is not yet tested. A copy counts only when its sha256, read back from the disk, equals the source's. Never delete an
  original because it was copied. A "changed file" report is read again before it is believed.
- Write only inside your own project folder and your `from_*` exchange folder. `C:\starsiege_inbox` holds the owner's
  originals: copy from it, never move, rename or delete there. The reconstruction's folder
  (`/home/olli/claude/transfer/linux_kit/starsiege`) is off limits.
- A move or restore goes into a **new, empty** folder. All three projects have `CLAUDE.md`, `docs/HANDOFF.md` and `scripts/`:
  copying one project onto another overwrites them without a warning.
- Backups go into your own subfolder of the backup location (`C:\starsiege_backup\scripting\` until the owner names another) and a
  clean-up deletes only files your own tool wrote there, matched by their exact name pattern.
- Suggested for your `.claude/settings.json` (file tools only; shell commands are not covered by it):
  `"deny": ["Edit(//home/olli/claude/transfer/**)", "Edit(//mnt/c/starsiege_inbox/**)", "Edit(//mnt/c/starsiege_exchange/from_reconstruction/**)", "Edit(//mnt/c/starsiege_exchange/from_archive/**)"]`

## 9. A focused `.cs` scripting skill (owner's wish, 2026-11-19)
The owner wants a focused skill for writing `.cs` scripts; it is yours to build (scripting owns the language and its skills;
`THREE_PROJECTS.md` §2). The owner names the focus (suggested: multiplayer map and server scripting, where your material is
richest) and sends you a prompt like this:
```
I want a focused Starsiege .cs scripting skill. Focus: [...]. Build it from your existing starsiege-cs-scripting skill and
docs/STARSIEGE_SCRIPTING.md, kept small: the core rules in SKILL.md, details in references/, and cs_lint.py bundled so the
skill can check what it writes. Mark every statement [E] (read in the exe), [S] (seen in the stock scripts) or [C] (community
only), and say when a command does not exist in retail 1.000 (name_in_1000 in
/mnt/c/starsiege_exchange/from_reconstruction/scripting/tables/cs_command_reference_retail.csv). Use the skill-creator skill
to test it on a few real tasks before you package it. Ask me first if the focus is unclear.
```
What the reconstruction gives for it: which commands exist in retail 1.000 and where their handlers are; argument counts read
from the code; answers to "what does this command really do" questions sent as `S-` requests.

