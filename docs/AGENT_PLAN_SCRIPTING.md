# Plan page for the scripting agent (written 2026-11-19 by the reconstruction project, from the snapshot of 2026-11-19 06:40 -0800)

Your goal is unchanged: material and tools that help people learn the Starsiege script language and write good scripts. You are
not paused for the reconstruction. This page lists facts from the engine side that make the teaching correct, and what would
help in return. It contains no instructions that override your owner's.

## 1. Facts to take over
- **Which exe.** All addresses in your documents are 1.004. The reconstruction works on retail 1.000 only and keeps every table
  in retail addresses as well (`tables/*_retail.csv`). When a statement depends on the version, say which exe it was read in.
- **Commands that may not exist in 1.000.** Of the 763 names in `cs_command_reference.csv`, 154 are not in the retail 1.000 exe
  as whole strings: 84 `Ted::`, 29 `ME::`, 17 `LS::`, 14 mission-editor list and popup names, 10 others (`appendSearchPath`,
  `convertSpaces`, `ignorePlayer`, `isEqualIP`, `defineKey`, `loadSky`, `reCalcCRC`, `resetUpdateRegion`, ...). For `Ted::` the
  short name is present in 75 cases (the prefix is added when the command is registered), so those exist; the others need a
  check per command before they are taught as available in 1.000. Known case: the landscape commands are `LSCreate` ..., not
  `LS::Create`, in 1.000. The list with a `name_in_1000` column is `tables/cs_command_reference_retail.csv`.
- **Patch notes.** The three official readmes (1.002, 1.003, 1.004) are extracted and tabulated (`tables/patch_notes.csv`, 51
  notes with the functions they touch). Use them with your `PATCH_SCRIPT_CHANGES.md` for behaviour that changed between versions.
- **Stale copies.** Your workspace still carries the reconstruction project's files from an early stage (matching plan, long
  README, Ghidra export, listings, builds; about 115 MB). They are out of date; mark them as such or drop them so they are not read as
  current. The six shared tables (`console_commands`, `command_handlers`, `definition_fields`, `definition_reads`,
  `definition_ctors`, `ted_commands`) are unchanged from the reconstruction's copies.
- The skills uploaded to the owner's account are older than the ones in your repository (your own note): upload the current ones.

## 2. What would help the reconstruction (small files; send with the next snapshot)
- `cs_command_reference.csv` with **script file and line** for at least one call per command (now it has counts only), and the
  argument texts seen, so a handler's argument handling can be checked against real calls.
- **Every callback the stock scripts define** (`onMissionStart`, `vehicle::onDestroyed`, ...): name, script file, line, argument
  list. The exe builds these names from strings; the list tells which function fires which callback. `script_callbacks.csv`
  has 12 rows only.
- **Field lists of the data scripts** per definition command, with the comment columns of the stock `dat*.cs` files (already in
  `definition_fields.csv`; keep it current, mark fields the stock files never set).
- Results of the in-game test map when the owner has run it: each statement confirmed or refuted is evidence for the function
  behind it.

## 3. Your open exe traces
The nine open traces in `docs/NEXT_STEPS.md` (setChannel's arguments, isSafe's fourth argument, the `<S#>` tag, the squad order
byte, how `Control::*` finds a control, player numbering, getTeam, negative healObject, setPosition units) are in code the
reconstruction has not reached. No promise of a date; when one of those functions is reconstructed the answer goes to the owner.
