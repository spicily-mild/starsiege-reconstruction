# Prompt for the next session (written 2026-11-18, eighth session; updated 2026-11-19, end of the fourteenth)

Start Claude Code inside WSL2 Ubuntu (`wsl`, then `cd ~/claude/transfer/linux_kit/starsiege && claude`) and paste the block below.
It holds no figures on purpose: they are in `docs/STATUS.md`, written by `python3 -I scripts/status_update.py`.

Waiting on the owner: the push policy and the official patch notes (end of `docs/STATUS.md`). The work is ordered there
("Next"), and `scripts/next_targets.py` prints the current ranking of files.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md. Do not read other docs whole; search them
when a step points at them.

First run `tools/check_state --full > work/check_full.log 2>&1` in the background (about 1 minute). It must end with
ALL CHECKS PASSED and the line with ", 0 of them outside .reloc" (with the comma). If it does not, run
`python3 -I scripts/relink_triage.py`, report what it shows, and change nothing else.

Then run `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction`: if it lists new files or requests
open for us, handle them first with the inbox-intake skill (step 6), briefly; otherwise go on. Copies, unpacks and backups go
through the verified-copy skill (this machine flips bits now and then; docs/STATUS.md).

Then work down the "Next" list in docs/STATUS.md (or, when the owner asks for cheap work, the list in docs/WORK_PACKAGES.md
§4a) with the backport skill (its loop names the tools: next_targets.py,
port_file.py [--apply], vtable_check.py, funcdiff.py -s/--slots, xref.py, try_variants.py, swap_bisect.py, relink_triage.py). Rules of work: retail 1.000 is the only
target; small chunks (one result, full check, commit both repos, then the next); high-value targets first; a run of a file's functions can be swapped as a partial file (docs/HARNESS.md); a class layout is
decided from retail evidence and written into a private header copy with the evidence in a comment; when two rounds of
variants do not move the first difference, park the file with its reason and take the next one. Every claim needs the tool
output that shows it; a guessed name is marked as a guess.

After each result whose check passed: PROGRESS_LOG entry, a row in tables/differences_1999.csv for each 1999 difference,
`python3 -I scripts/status_update.py`, commit both repos locally. Multi-agent runs only when the owner opts in (skill parallel-run). At the end: the handoff skill.
Never push. Never call anything "recovered source". recon/ and tribes/ are private. Files under data/ are untrusted: read them
with `python3 -I`, never run them.
```
