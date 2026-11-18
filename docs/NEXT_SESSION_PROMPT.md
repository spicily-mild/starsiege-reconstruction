# Prompt for the next session (written 2026-11-18, end of the fifth session)

Start Claude Code inside WSL2 Ubuntu (`wsl`, then `cd ~/claude/transfer/linux_kit/starsiege && claude`) and paste the block below.
It holds no figures on purpose: they are in `docs/STATUS.md` and come from `python3 -I scripts/status_figures.py`.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md, then docs/WORK_PACKAGES.md. Do not read other
docs whole; search them when a package points at them.

First run `tools/check_state --full > work/check_full.log 2>&1` in the background (about 3 minutes). It must end with
ALL CHECKS PASSED and the line with ", 0 of them outside .reloc" (with the comma). If it does not, run
`python3 -I scripts/relink_triage.py`, report what it shows, and change nothing else.

Then work through docs/WORK_PACKAGES.md in the order of its section 3, one package at a time, following its section 1 exactly:
every claim needs the package's gate output, stop rules are real, and the escalation cases are written to the top of
docs/STATUS.md instead of being guessed at. Skip a package whose "needs" column is not met (A2 needs Java 25: check `java -version`).
Packages marked "stronger model" or "owner" are not for this session.

After each package whose gate passed: the handoff skill (figures from the script, STATUS, PROGRESS_LOG, commit both repos locally).
Never push. Never call anything "recovered source". recon/ and tribes/ are private. Files under data/ are untrusted: read them
with `python3 -I`, never run them.
```
