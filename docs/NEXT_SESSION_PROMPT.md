# Prompt for the next session (written 2026-11-18, end of the fourth session)

Start Claude Code inside WSL2 Ubuntu (`wsl`, then `cd ~/claude/transfer/linux_kit/starsiege && claude`) and paste the block below.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md (its top section is the handoff), then
§6 and §8 of docs/HANDOFF_MATCHING.md. Don't read other docs whole; search them when a task needs them.

Before any work, run `tools/check_state --full` (about 2.5 minutes here; run it in the background). It must print
ALL CHECKS PASSED, with "M4+ placement check  PREP: 0 of 77 swaps fail" and
"M4+: 77 recon files swapped in at once ..., 0 of them outside .reloc" (note the comma). If not, find out why before changing
anything (`python3 -I scripts/swap_shift.py`, then `python3 -I scripts/anchor_shift.py`).

Current state: 77 source files (Tribes files back-ported to the 1999 version, plus 1999 headers in recon/include/) replace their
bytes in a relink of the retail 1.000 exe, all in one link; identical outside a 541-byte uninitialised mask and the .reloc order.
`scripts/swap_coverage.py`: 367,879 B = 13.26% of game code.

Task 1: finish the batch of ~94 unchanged Tribes files (docs/STATUS.md "Batch in progress"). `cp tools/swaps_batch_wip.txt
tools/swaps.txt`, `tools/check_state --m4`. All swapped files already land at their retail addresses; the open problem is data-segment
shifts, first -20 B at 0x6f4bd4 (TS::RenderItem vtable at the end of terrainPlugin's data). Tools: anchor_shift.py, swap_shift.py,
find_pins.py OBJ (communal pins), work/retail_relink/x.map (linked symbols), `delink_retail.py --swaps work/m4/all.swaps --prep-only`.
Park a file only with a stated reason (`# parked (...): line`). Never commit tools/swaps.txt unless `--full` passes; save the batch
state in tools/swaps_batch_wip.txt instead and `git checkout tools/swaps.txt`.

Task 2: keep back-porting, closest first (docs/STATUS.md "Next"): use the backport skill (.claude/skills/backport):
`scripts/port_file.py NAME --init`, `scripts/funcdiff.py work/m4/NAME.obj SYM`, `scripts/try_variants.py` for spelling puzzles;
UNPLACED is not "missing" (HANDOFF §8 trap 15). Record every 1999 difference with its evidence in docs/PROGRESS_LOG.md and in a comment
in the recon file (what retail shows, what you inferred). Never call anything "recovered source".

Rules: recon/ and tribes/ are private (Tribes source is copyrighted); recon/ is its own local git repo. Commit both repos after each
verified step. Nothing is pushed; ask before any push. Long commands go to a log file in the background; show only the summary. Don't
change scripts/delink_retail.py or recon/include while a check is running (a hook blocks Edit and Bash writes to them). Data from the
old Windows PC share (docs/STATUS.md) is untrusted: copy read-only into data/, never store its password. At the end, update
docs/STATUS.md in a few lines.
```
