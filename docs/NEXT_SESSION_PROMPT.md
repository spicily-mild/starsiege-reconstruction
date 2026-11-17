# Prompt for the next session (written 2026-11-17)

Paste the block below into a new Claude Code session started in `~/claude/transfer/linux_kit/starsiege`.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md, then §6 and §8 of
docs/HANDOFF_MATCHING.md. Don't read other docs whole; search them when a task needs them.

Before any work, run `tools/check_state --full` (about 3 minutes, run it in the background). It must print
ALL CHECKS PASSED, with the line "M4+: 29 recon files swapped in at once ... 0 of them outside .reloc".
If it doesn't, find out why before changing anything.

Current state: 29 source files (25 Tribes files unchanged, 4 back-ported to the 1999 version) replace their
bytes in a relink of the retail 1.000 exe, all in one link. The exe stays identical outside a 541-byte
uninitialised mask and the .reloc order. That is 3.90% of game code. 65 of the 72 most-populated Tribes
files compile.

Task: keep back-porting Tribes files to the 1999 version, closest first.
1. Re-run `.venv/bin/python scripts/compile_coverage.py 72 -j 6`. The objects in work/cov/cov predate the
   `code\<file>.cpp` compile path. Then run `.venv/bin/python scripts/tu_report.py` for the ranked queue
   (skip files already in tools/swaps.txt).
2. For each file, follow the recipe in HANDOFF_MATCHING.md §6:
   - copy it to recon/<library>/code/ and build it with scripts/recon_build.py;
   - run `tu_report.py work/m4 --file NAME` to see the first difference per function;
   - edit until every function is EXACT;
   - run find_whole.py work/m4: code AND data must occur whole;
   - add a line to tools/swaps.txt and run tools/check_state --full.
   Start with simShape (120 B), then simPreLoadManager, simTrigger, simVolume, resManager.
3. When a difference comes from a shared class layout or declaration, fix it once in recon/include/,
   which is searched before the Tribes headers. simGuiTextWrap needs a SimGui base class that is 16 bytes
   bigger in 1999: member at 0x26c in retail vs 0x25c compiled. Use RETAIL layouts from
   tables/class_diff_retail_1004.csv and RTTI sizes. This is the biggest lever; consider it once the easy
   files are done.
4. Every 1999 difference you find is developer history. Record it, with the evidence, in
   docs/PROGRESS_LOG.md and in a comment in the recon file. Say what retail shows and what you inferred.
   Never call anything "recovered source".

Rules: recon/ and tribes/ are private (Tribes source is copyrighted); recon/ is its own local git repo.
Commit both repos after each verified step. Nothing is pushed; ask before any push. Long commands go to a
log file, run in the background; show only the summary. Don't edit scripts/delink_retail.py while a
check is running (every relink reads it). Disk is tight (~2 GB free on /). At the end, update
docs/STATUS.md in a few lines.
```
