# Prompt for the next session (written 2026-11-17)

Paste the block below into a new Claude Code session started in `~/claude/transfer/linux_kit/starsiege`.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md, then §6 and §8 of
docs/HANDOFF_MATCHING.md. Don't read other docs whole; search them when a task needs them.

Before any work, run `tools/check_state --full` (about 4 minutes, run it in the background). It must print
ALL CHECKS PASSED, with the line "M4+: 46 recon files swapped in at once ..., 0 of them outside .reloc"
(note the comma: the check now tests ", 0 of them"). If it doesn't, find out why before changing anything
(`python3 -I scripts/anchor_shift.py` shows where a failed relink first shifts).

Current state: 46 source files (Tribes files, many back-ported to the 1999 version, plus 1999 headers in
recon/include/) replace their bytes in a relink of the retail 1.000 exe, all in one link. The exe stays
identical outside a 541-byte uninitialised mask and the .reloc order. `scripts/swap_coverage.py`: 218,790 B = 7.89% of game code, 3.94% of game data.

Task: keep back-porting Tribes files to the 1999 version, closest first.
1. tables/compile_coverage.csv and tables/tu_report.csv are current as of commit 183ac94. Skip the
   re-run unless recon changed since then (`git -C recon log -1`, `git log -1 -- tables/tu_report.csv`);
   if it did, re-run `.venv/bin/python scripts/compile_coverage.py 72 -j 6`, then `.venv/bin/python scripts/tu_report.py`.
   Take the ranked queue from tables/tu_report.csv (skip files already in tools/swaps.txt). Suggested: ts_material, ircClient,
   simTreeView, gwCanvas, simBase.
2. For each file, use the backport skill (.claude/skills/backport): `scripts/port_file.py NAME --init` (copy, build, report,
   find_whole, swaps.txt line), `scripts/funcdiff.py work/m4/NAME.obj SYM` per differing function, edit until the table is empty,
   add the swaps.txt line, `tools/check_state --m4` while iterating, `--full` before each commit.
3. Shared layouts go in recon/include/ (searched first). Tools: `scripts/sizeof_probe.py HDR --members CLASS`
   (offsets as compiled), `tu_report.py --disp-all` (offsets compiled vs retail), `scripts/objdis.py OBJ SYM`.
   The biggest open lever is the 1999 TS::Camera (444 B; notes in PROGRESS_LOG.md): it blocks itrinstance,
   ts_PointArray, ts_camera and most TS rendering files.
4. Every 1999 difference you find is developer history. Record it, with the evidence, in
   docs/PROGRESS_LOG.md and in a comment in the recon file. Say what retail shows and what you inferred.
   Never call anything "recovered source".

Rules: recon/ and tribes/ are private (Tribes source is copyrighted); recon/ is its own local git repo.
Commit both repos after each verified step. Nothing is pushed; ask before any push. Long commands go to a
log file, run in the background; show only the summary. Don't edit scripts/delink_retail.py or recon/include
while a check is running (every relink recompiles and reads them). Disk is tight (~2 GB free on /). At the
end, update docs/STATUS.md in a few lines.
```
