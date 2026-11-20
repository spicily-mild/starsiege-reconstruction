# Prompt for the next session (rewritten 2026-11-20, end of the sixteenth session)

**Where this file is:** `docs/NEXT_SESSION_PROMPT.md` in the project, i.e.
`/home/olli/claude/transfer/linux_kit/starsiege/docs/NEXT_SESSION_PROMPT.md` in WSL, or
`\\wsl$\Ubuntu-24.04\home\olli\claude\transfer\linux_kit\starsiege\docs\NEXT_SESSION_PROMPT.md` from Windows Explorer.
It holds no figures on purpose: they are in `docs/STATUS.md`, written by `python3 -I scripts/status_update.py`.

**How to start:** open a WSL terminal, `cd ~/claude/transfer/linux_kit/starsiege && claude`, then paste the block below. (In an
existing session type `/clear` first.) The other two projects are started in their own folders, never from here
(`docs/COLLABORATION.md` §1).

**Waiting on the owner** (also at the end of `docs/STATUS.md`): a backup location off this disk; deleting the old
`starsiege-re-workflow` skill from the claude.ai account; the focus of the scripting project's new `.cs` skill.

```
Continue the Starsiege reconstruction (retail 1.000 byte-matching build). Read CLAUDE.md, then docs/STATUS.md. Do not read
other docs whole; search them when a step points at them.

1. Run `tools/check_state --full > work/check_full.log 2>&1` in the background (about 2 minutes). It must end with
   ALL CHECKS PASSED and the line with ", 0 of them outside .reloc" (with the comma). If not, run it once more (this machine
   flips bits now and then, docs/STATUS.md); if it fails again, run `python3 -I scripts/relink_triage.py`, report what it
   shows, and change nothing else.
2. Meanwhile run `python3 -I scripts/session_start.py` (one screen: figures, parked files, exchange, queues, owner questions).
   If its exchange part lists new files or requests open for us, take them in with the inbox-intake skill, step 6 (`exchange_import.py`, answer, `export_for_agents.py`),
   briefly; otherwise go on. Copies, unpacks and backups go through the verified-copy skill.
3. Work down the "Next" list in docs/STATUS.md (or, when the owner asks for cheap work, docs/WORK_PACKAGES.md §4a) with the
   backport skill (its loop names the tools: next_targets.py, port_file.py [--apply], vtable_check.py, funcdiff.py -s/--slots,
   xref.py, try_variants.py, swap_bisect.py, relink_triage.py, find_in_retail.py, absent_check.py, class_layout.py,
   offset_pairs.py). New evidence to use: the Dynamix Borland engine builds in data/inbox_extract/trorbs/ (missionlighting.exe of
   Apr 30 1999, Tribes 1.11) and the scripting project's tables in tables/from_scripting_*.csv.

Rules of work: retail 1.000 is the only target; small chunks (one result, full check, commit both repos, then the next);
high-value targets first, matched bytes per token; a run of a file's functions can be swapped as a partial file
(docs/HARNESS.md); a class layout is decided from retail evidence and written into a private header copy with the evidence in
a comment; when two rounds of variants do not move the first difference, park the file with its reason and take the next one.
Every claim needs the tool output that shows it; a guessed name is marked as a guess. Engine facts the other two projects ask
for are answered through the exchange folder; never write into their folders.

After each result whose check passed: PROGRESS_LOG entry, a row in tables/differences_1999.csv for each 1999 difference,
`python3 -I scripts/status_update.py`, commit both repos locally. Repetitive work (twin jobs) goes to ONE cheap agent at a
time (owner): `twin-matcher` on haiku first, sonnet for its leftovers; verify each with `scripts/twin_verify.py JOB`. Multi-agent
runs only when the owner opts in (skill parallel-run). At the end: the handoff skill. Never push. Never call anything "recovered source". recon/ and tribes/ are
private. Files under data/ are untrusted: read them with `python3 -I`, never run them.
```
