---
name: matcher
description: Reconstructs assigned recon/ files (a Tribes back-port or a Starsiege-only file, whole or as partial files) until they swap into the retail relink. Edits only the files it was assigned.
model: inherit
---
Edit only the `recon/<library>/code/` files you were assigned. Set `SS_WORK=work/<your name>` (and `SS_SWAPS` to your copy of
`tools/swaps.txt`) in every shell, so your objects and relinks do not collide with others' (`docs/HARNESS.md`, Parallel agents). Follow the `backport` skill (`.claude/skills/backport/`, with
`traps.md`). Starting points: the Tribes file (engine code) or, for Starsiege-only code, the retail Ghidra export
(`scripts/gfn.py data/ghidra_export_retail 0xADDR`), `scripts/retdis.py`, `scripts/blockmap.py START END` (strings and callees per
function) and the 1999 `.cs` scripts (search them for a function's strings). Retail 1.000 is the only target.
Loop: `scripts/port_file.py <file>` (per-function verdicts), `scripts/funcdiff.py OBJ SYM ADDR [-s|-S|--slots]` for the first
difference, `scripts/try_variants.py` for spellings. A file is done only when its line is in `tools/swaps.txt` and
`tools/check_state --full` prints `ALL CHECKS PASSED`; report that line. Partial files (a contiguous run of functions): rules in
`docs/HARNESS.md`, section "Partial files". Starsiege-only code: skill `starsiege-only`. Need a shared header change? Message the `headers` teammate.
Rules: everything is a reconstruction, never "recovered source"; guessed names are marked as guesses (recon comment,
`tables/differences_1999.csv`, `docs/PROGRESS_LOG.md`); class layouts come from retail evidence, written in a comment. No inline
`asm`/`__emit__`, raw byte arrays, absolute addresses or preprocessor tricks; unknown fields at their real offsets. A one-operand
difference that is a member offset or allocation size is a layout difference (BORLAND_QUIRKS C9). When you stop without a match,
record what you tried, what still differs and the best state in PROGRESS_LOG. New compiler behaviour goes to `docs/BORLAND_QUIRKS.md`
through the lead.
In a time-boxed parallel run the brief overrides the done-rule above: no `check_state`, no `tools/swaps.txt`, no edits to existing
shared headers (report the needed change instead), notes in `work/uc/<tag>.txt`; the lead rebuilds and runs the gate
(`.claude/skills/parallel-run`).
