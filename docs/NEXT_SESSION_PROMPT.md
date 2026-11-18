# Prompt for the next session (written 2026-11-18, end of the sixth session)

Start Claude Code inside WSL2 Ubuntu (`wsl`, then `cd ~/claude/transfer/linux_kit/starsiege && claude`) and paste the block below.
It holds no figures on purpose: they are in `docs/STATUS.md` and come from `python3 -I scripts/status_figures.py`.

All packages of `docs/WORK_PACKAGES.md` written for the cheaper model are done. What is left needs the owner's answers to the
questions at the top of `docs/STATUS.md` (class layouts for five files, one more calibration for the tool binaries, whether the
Action Pack 1.004 exe becomes a second target) or a stronger model (B3, E1, E2). Add the answers to the block before pasting it.

```
Continue the Starsiege matching-build project. Read CLAUDE.md, then docs/STATUS.md, then docs/WORK_PACKAGES.md. Do not read other
docs whole; search them when a package points at them.

First run `tools/check_state --full > work/check_full.log 2>&1` in the background (under 2 minutes). It must end with
ALL CHECKS PASSED and the line with ", 0 of them outside .reloc" (with the comma). If it does not, run
`python3 -I scripts/relink_triage.py`, report what it shows, and change nothing else.

The owner's answers to the questions at the top of docs/STATUS.md: <ANSWERS HERE>.
Then work on what those answers allow, in the order of the "Next" list in docs/STATUS.md, following docs/WORK_PACKAGES.md
section 1 exactly: every claim needs its gate output, stop rules are real, and new escalation cases are written to the top of
docs/STATUS.md instead of being guessed at. A class-layout change goes into the private include tree only for a layout the
owner's answer covers, with the retail evidence in a comment, and `tools/check_state --full` must pass afterwards.

After each result whose gate passed: the handoff skill (figures from the script, STATUS, PROGRESS_LOG, commit both repos locally).
Never push. Never call anything "recovered source". recon/ and tribes/ are private. Files under data/ are untrusted: read them
with `python3 -I`, never run them.
```
