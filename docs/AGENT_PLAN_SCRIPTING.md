# Task page for the scripting agent (reconstruction project, 2026-11-19; from your snapshot of 2026-11-19 06:40 -0800)

For the owner to hand over. It proposes how your work and the two other projects fit together (`THREE_PROJECTS.md` in the
reconstruction repo has the whole picture). Your owner's instructions come first; nothing here overrides them.

## 1. Yours
The script language as a writer meets it: syntax, what each command does, callbacks, orders, key binding and GUI scripts,
client and server, tutorials, example scripts, the checkers (`cs_lint.py`, `dat_lint.py`), the skills, and checking community
scripting documents. Verification in the running game with the owner (your test map, `NEXT_STEPS.md` §1) is yours and is the
most valuable next step: nothing has been run yet and about 70 statements rest on community documents only.

## 2. Not yours any more (so the work is not done twice)
| drop from your plan | who does it |
|---|---|
| `NEXT_STEPS.md` §5: recording readers, untraced systems, the 1.004 patch diff, order handlers, movement, build-ladder matching, the byte-matching rebuild; §4 "master name table" | the reconstruction project (it is at 259 files, 39% of the code, with the compiler working) |
| keeping `function_names_master.csv`, `crossbuild_*`, `verified_matches.csv`, the Ghidra export, the format documents, `MATCHING_BUILD_PLAN.md`, the long README (about 115 MB copied from an early stage of the reconstruction) | the reconstruction project; once you read the exchange tables, move them to a `superseded/` folder (nothing is deleted) |
| the `starsiege-re-workflow` skill | freeze as it is (keep the files); the routine lives in the reconstruction repo |
| your own copy of the community script archives (`scripts/`, the same 249 files as the owner's collection) | the archive agent holds the one collection; read it there, and keep your copy until its manifest shows all 249 by sha256 (it has 73 so far) |
| a register of people and squads | the archive agent curates the one register; credit script and tool authors by their handle as before, cite its entries, and send it authors you meet in script headers (file and line) instead of keeping a list of your own |

Nothing is deleted by this table (owner, 2026-11-19): items leave your plan onto a "handed over" list, files move to
`superseded/`, and the decisions will be reviewed with the owner.

## 3. Small exe readings stay with you, with one rule
The traces in `NEXT_STEPS.md` §2 (setChannel, isSafe, `<S#>`, the squad order byte, `Control::*`, player numbering, getTeam,
healObject, setPosition) are yours: look the function up in the exchange tables first, read the handler, then write one row per
finding (address, exe version, proposed name, confidence, evidence) into your exchange folder. The reconstruction imports them
(11 of your names are in already). Say in every statement which exe it was read in. Your working version can stay 1.004, since
that is what your readers run; the reconstruction supplies the 1.000 side.

## 4. What you get (in `C:\starsiege_exchange\from_reconstruction\`; rules in the folder's `README.md`; you write only into `from_scripting\`)
- `cs_command_reference_retail.csv`: your reference joined to retail 1.000 (handler addresses, `name_in_1000`). 154 of your 763
  names are not in the 1.000 exe as whole strings (84 `Ted::`, 29 `ME::`, 17 `LS::`, 14 mission-editor list and popup names, 10
  others); for 86 of them the short name is there (the prefix is added at registration). The other 68 need a check before
  they are taught as 1.000 commands; known case: `LSCreate` ..., not `LS::Create`.
- Retail tables for registrations, handlers, definition fields and reads, callbacks, editor commands, names.
- `patch_notes.csv` (51 official notes with the functions they touch) and the three official readmes, for your
  `PATCH_SCRIPT_CHANGES.md`.
- Current format documents (recording, savegame, vehicle file, AI networks): yours are older copies.

## 5. What the reconstruction asks of you (CSV rows in your exchange folder)
1. The command reference with **script file and line** for at least one call per command, and the argument texts seen.
2. **Every callback the stock scripts define**: name, file, line, arguments (`script_callbacks.csv` has 12 rows).
3. Definition field lists per data-script command kept current; mark fields the stock files never set.
4. The test-map results: each statement confirmed or refuted, with the command it concerns.
5. Checked community documents: which document, which claim, right or wrong (the archive agent marks its catalogue from it).

## 6. Housekeeping from the snapshot
The skills in the owner's account are older than the ones in your repository; the loose files beside `starsiege/` are stale by
your own README; make the off-machine copy your `NEXT_STEPS.md` puts first.
