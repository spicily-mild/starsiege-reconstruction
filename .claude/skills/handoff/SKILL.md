---
name: handoff
description: Session-edge routine for the Starsiege project - the session's PROGRESS_LOG heading, run records, docs/STATUS.md, the exchange step, then the one commit command. Use before every /clear, when the owner says to wrap up, hand off, save state or write the status, or before a long break in the work.
---

# Handoff (before every `/clear`, and at the end of a session)

Cut down on 2026-12-02 (owner: "All", proposal 3 of the 145th review) to what `scripts/commit_both.py` does not do. The full check, the
figures block, the table lint, the STATUS size rule, both commits and the backup are that ONE command (step 7): do not run them by hand.
The long form of before: `git log -p -- .claude/skills/handoff/SKILL.md`.

1. **The session's heading in `docs/PROGRESS_LOG.md`**: `## DATE (Nth): what went in`, also when the session only ran agents or repaired
   records (14 sessions between the 119th and the 144th had none). Under it one entry per result: what retail shows, what was inferred,
   the address, the command that shows it. New compiler or linker behaviour: `docs/BORLAND_QUIRKS.md`; a new trap: the backport skill's `traps.md`.
2. **Run records** (after an agent or a wave): `python3 -I scripts/work_coverage.py --reports` prints 0 reports without a
   `tables/class_runs.csv` row (`python3 -I scripts/record_run.py NAME` writes the row, the blocker row and the log line; `accept_run.py`'s
   `--post` step the names and starts); every workflow run has its rows in `tables/swarm_runs.csv` (`scripts/swarm_cost.py`); an exact part
   that stayed out has a `tables/blockers.csv` row. If those tables changed: `.venv/bin/python -I scripts/second_tier.py` (two minutes).
3. **Nothing that cost tokens stays only in `work/`** (not backed up): job files, results and recipes go to `recon/notes/` or `docs/`.
4. **`docs/STATUS.md`** (the only file a new session reads first; under 9,000 bytes): the State line (what is committed and verified; what is
   in progress, with the command to resume and what was tried and reverted); the Next list (OPEN work only, ONE numbering, each item with
   its skill; the order of work lives only there); the line `**Skill to load:**` with the skill of the first work of the next session
   (`session_start.py` prints it last); open owner questions, numbered as they were put. An answered question becomes a decision: full
   words to PROGRESS_LOG (and `CLAUDE.md` / `docs/RULES_HISTORY.md` when it is a rule). Earlier sessions' paragraphs move to PROGRESS_LOG.
5. **Exchange** (`docs/COLLABORATION.md`): every finding, correction, changed table and new or improved tool another project holds or could
   use is one note `N-0xx` in `docs/EXCHANGE_NOTES.md` (what changed, the measured figure, its limit), sent unprompted. If an exported
   table or tool changed: `python3 -I scripts/export_for_agents.py /mnt/c/starsiege_exchange/from_reconstruction`. Then
   `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction` must end `RESULT: OK`. Close our rows whose answer
   arrived; an answered request of theirs gets its `Answered: **ID**` line. Script-visible behaviour a class run found goes to
   `docs/SCRIPT_FACTS_FROM_RECON.md` (behaviour, never code). Unread drops of the others (`session_start.py` counts them): skill
   `inbox-intake`, within a day. Nothing from `recon/` or `tribes/` goes out.
6. **Friction met this session** (a tool that gave no reason, a hand check that will be needed again, a skill line that is wrong): ONE line
   in `docs/WORK_PACKAGES.md` §4a. It is built only when the item in hand is blocked on it (owner, 2026-12-02), not before a handoff.
7. **Commit, then push both** (public since 2026-12-03, owner; before the push `python3 -I scripts/probes/listing_scan.py recon` prints 0 flagged): `git push origin main` and `git -C recon -c credential.helper=$PWD/tools/git_credential_gcm.sh push https://github.com/spicily-mild/starsiege-reconstruction.git HEAD:refs/heads/recon`. The commit: `python3 -I scripts/commit_both.py --check -m MSG -t LINE` (timeout 600000; without `--check` when no recon source
   and no swaps line changed since the last passing check). An unfinished batch in `tools/swaps.txt` is saved first
   (`cp tools/swaps.txt tools/swaps_batch_wip.txt; git checkout tools/swaps.txt`). If the check fails: `python3 -I scripts/relink_triage.py`,
   revert or park the line, never leave it failing, and say so in STATUS instead of hiding it.
8. **Nothing left running:** no background task, timer or agent of this session (`TaskStop`, `ListAgents`).
9. **Memory:** a memory file only for facts the repo does not hold (owner preferences, machine moves, where files live).

Rules that always apply: never call anything "recovered source"; Tribes text may be quoted in local docs, but nothing from `tribes/`
leaves this machine, and no exe, game data, compiler, retail bytes, listing of retail code or `.obj` is pushed (`recon/` itself is public as branch `recon`); report figures exactly as the tools print them; a failed or skipped check is stated, not left out.
