# Prompt for the next session (written 2026-11-17, end of third session)

Paste the block below into a new Claude Code session started in `~/claude/transfer/linux_kit/starsiege`.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md, then §6 and §8 of
docs/HANDOFF_MATCHING.md. Don't read other docs whole; search them when a task needs them.

Before any work, run `tools/check_state --full` (about 4 minutes, run it in the background). It must print
ALL CHECKS PASSED, with the line "M4+: 77 recon files swapped in at once ..., 0 of them outside .reloc"
(note the comma: the check now tests ", 0 of them"). If it doesn't, find out why before changing anything
(`python3 -I scripts/anchor_shift.py` shows where a failed relink first shifts).

Current state: 77 source files (Tribes files, many back-ported to the 1999 version, plus 1999 headers in
recon/include/) replace their bytes in a relink of the retail 1.000 exe, all in one link. The exe stays
identical outside a 541-byte uninitialised mask and the .reloc order. `scripts/swap_coverage.py`: 367,879 B = 13.26% of game code, 8.50% of game data.

Task: keep back-porting Tribes files to the 1999 version, closest first.
1. Queue: tables/tu_report.csv (skip files in tools/swaps.txt). The 1999 TS::Camera is done (ts_camera, ts_PointArray, itrinstance,
   ts_CelAnimMesh swap in). Coverage now spans 150 TUs (work/tu150.log). Next: gsdevice, simGuiTextEdit, gOGLSfc, gfxPlugin, netCSDelegate, simWorld, ...
   Consider widening `compile_coverage.py` past 72 TUs (re-run it and tu_report.py after that).
2. For each file, use the backport skill (.claude/skills/backport): `scripts/port_file.py NAME --init` (copy, build, report,
   find_whole, swaps.txt line), `scripts/funcdiff.py work/m4/NAME.obj SYM` per differing function, edit until the table is empty,
   add the swaps.txt line, `tools/check_state --m4` while iterating, `--full` before each commit.
3. Shared layouts go in recon/include/ (searched first). Tools: `scripts/sizeof_probe.py HDR --members CLASS`
   (offsets as compiled), `tu_report.py --disp-all` (offsets compiled vs retail), `scripts/objdis.py OBJ SYM`.
   For spelling puzzles: scripts/try_variants.py. UNPLACED is not "missing": read tu_report's hint: lines (HANDOFF §8 trap 15).
4. Every 1999 difference you find is developer history. Record it, with the evidence, in
   docs/PROGRESS_LOG.md and in a comment in the recon file. Say what retail shows and what you inferred.
   Never call anything "recovered source".

Rules: recon/ and tribes/ are private (Tribes source is copyrighted); recon/ is its own local git repo.
Commit both repos after each verified step. Nothing is pushed; ask before any push. Long commands go to a
log file, run in the background; show only the summary. Don't edit scripts/delink_retail.py or recon/include
while a check is running (every relink recompiles and reads them). Disk is tight (~2 GB free on /). At the
end, update docs/STATUS.md in a few lines.
```
