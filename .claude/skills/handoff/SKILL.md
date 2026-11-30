---
name: handoff
description: End-of-session routine for the Starsiege project - verify the committed state, compute the headline figures, update docs/STATUS.md and docs/PROGRESS_LOG.md, commit both git repos. Use when the owner says to wrap up, hand off, save state or write the status, or before a long break in the work.
---

# Handoff (end of a session or a milestone)

**Short handoff (before a `/clear` in the middle of the work, when `status_update.py` says the context is over 150k):** steps 2, 3
(top paragraph and "Next" only) and 6. The full routine is for the end of a day or a milestone.

0. **Tools and skills first** (practice since the eighth session, 2026-11-18, when the owner asked for it before the handoff). If the session met friction (a tool that gave no reason, a hand-written check
   that will be needed again, a skill line that is now wrong), fix the tool or the skill before handing off, test it on the case that
   exposed it, and list it in `docs/HARNESS.md` (a section for the session, at the end), then `python3 -I scripts/script_index.py`
   (rewrites `docs/TOOL_INDEX.md`) and, after a change to a skill, an agent page or a current doc, `python3 -I scripts/doc_refs.py`
   (names of files that do not exist: a hint list, read it). A throwaway script used three times becomes a `scripts/` tool. Anything in `work/` that cost
   tokens to make (job files, results, recipes) is copied to `recon/` or `docs/` first: `work/` is not backed up.
   `python3 -I scripts/session_review.py "$(ls -t ~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/*.jsonl | head -1)" --prompts`
   (since 2026-11-23; with no path it reviews the session BEFORE this one, found 2026-11-24): where this session's tokens went (context per request,
   the largest results, failed and repeated commands, notifications); one line of it goes into the PROGRESS_LOG entry, and a
   habit it shows becomes a line in WORK_PACKAGES §1.7 or a tool fix.
1. **Committed state must pass.** If `tools/swaps.txt` holds an unfinished batch, save it (`cp tools/swaps.txt tools/swaps_batch_wip.txt`)
   and restore the committed list (`git checkout tools/swaps.txt`). Then `tools/check_state --full > work/check_full.log 2>&1` in the
   background; it must end with `ALL CHECKS PASSED` and the line `, 0 of them outside .reloc` (with the comma). A passing `--full` also
   syncs `tables/match_status.csv` from the relink. If it fails: `python3 -I scripts/relink_triage.py`, and say so in STATUS instead of hiding it.
2. **Figures come from a script.** `python3 -I scripts/status_update.py` rewrites the figures block of `docs/STATUS.md` (between the
   `figures:begin`/`figures:end` markers) from `scripts/status_figures.py` and `scripts/reloc_pages.py`; `--check` says whether the
   block is current. Never retype a number from memory or from an older doc. `python3 -I scripts/status_figures.py` alone also
   prints both git heads.
3. **`docs/STATUS.md`** (the only file a new session reads first; keep it under about 60 lines and under 9,000 bytes: `status_update.py` warns):
   - top paragraph: date, machine, the figures block from step 2, what is committed and verified versus in progress;
   - **In progress**: the exact commands to resume, and what was tried and reverted;
   - **Next (in order)**: item 0 is X1 (the other projects' open requests, cut by cost), then at most six items, each an id of
     `docs/WORK_PACKAGES.md` §3 (the order lives ONLY here; a new item gets its gate and stop rule there);
   - **Pending owner questions**: open ones only, one line each, numbered as they were put to the owner; an answered question
     becomes a decision line and leaves the list. Decisions are not stacked here: the full words go to `PROGRESS_LOG.md`
     (and `CLAUDE.md` when they are rules), STATUS keeps one line of those in force.
   `python3 -I scripts/status_update.py --check` warns about the length and answered questions.
   After a session of class runs: every agent run accepted has its names (`names_from_recon.py`), its starts
   (`missing_starts.py` + `function_starts.py`) and, when an exact run stayed out, a row in `tables/blockers.csv`.
   If the tables changed, rerun `.venv/bin/python -I scripts/second_tier.py` (about two minutes) before step 2.
   Move paragraphs about earlier sessions into `docs/PROGRESS_LOG.md` instead of stacking them.
4. **`docs/PROGRESS_LOG.md`**: one dated entry per result: what retail shows, what was inferred, the address, the command that shows it.
   New compiler or linker behaviour also goes into `docs/BORLAND_QUIRKS.md`; a new trap into the backport skill's `traps.md`.
5. **`docs/NEXT_SESSION_PROMPT.md`**: change it only when the way to start a session changed (it must not repeat figures).
6. **Commit both repos, never push.** Top level: docs, tables, scripts, tools, `.claude/`. `recon/` is its own private repo: commit it
   separately. Never commit `tools/swaps.txt` unless step 1 passed with it. Commit messages state the verified figure.
   (One command for steps like these after any result: `python3 -I scripts/commit_both.py [--check] -m MSG [-r MSG] -t LINE`; `--check` runs the full check first, in the foreground, and the backup is its last step.) Then `sh tools/backup_repos.sh` (git bundles of both repos in `/mnt/c/starsiege_backup/reconstruction/`, outside the WSL disk image;
   last 10 kept, each with a `.sha256`; it warns if the previous bundle changed).
Names learned at another build's (1.004) address, with no retail address yet, are listed by `python3 -I scripts/names_without_retail.py`; `session_start.py` prints the count.
6a. **Exchange** (since 2026-11-19, `docs/COLLABORATION.md`): if a session changed an exported table or tool, rerun
   `python3 -I scripts/export_for_agents.py /mnt/c/starsiege_exchange/from_reconstruction`; then
   `python3 -I scripts/exchange_check.py /mnt/c/starsiege_exchange --me reconstruction` must end `RESULT: OK`. STATUS holds no list of requests (the checker and `session_start.py` print them, by addressee): note only
   what needs the owner. Close our rows whose answer has arrived; an answered request of theirs gets its `Answered: **ID**` line
   (`Part of **ID**` when a part waits for its class: package X1). After changing a tool or note that another project also holds:
   `python3 -I scripts/held_twice.py` (which copies still equal ours; ours is the master for the exe and the file formats).
   Script-visible behaviour a class run found (what a command does, a constant, a callback, a file format) is added to
   `docs/SCRIPT_FACTS_FROM_RECON.md` as behaviour, never as code, before the export (owner, 2026-11-20: provide the scripting
   project anything that may help). A finding another project may need that nobody asked for: a note in `docs/EXCHANGE_NOTES.md`,
   sent without asking (owner, 2026-11-23).
   **Every finding, correction, changed table and every tool made or improved this session that another project holds or could use** (exchange_check.py, a reader, a format tool,
   session_review.py, ...): one note `N-0xx` in `docs/EXCHANGE_NOTES.md` naming it, what changed, the measured figure and its limit,
   and the export entry `both` if the others should get it (owner, 2026-11-25: "make sure the sister projects know about your
   improvements to exchange_check.py and any other tools"; "always make sure you pass that information so the other projects don't
   fall behind"). Then read `session_start.py`'s lines "your drop, not yet marked read" and "the others hold an older copy of ours":
   an older copy that is not on the export list goes on it. Check with `git log --since=<last note> -- scripts/ tools/`.
6b. **Nothing left running**: no background waiter, timer or monitor of this session (`TaskStop`), and `ListAgents` shows no idle teammate
   of a finished run (parallel-run §4 step 6). The long check is `tools/check_full` with run_in_background, never a `pgrep -f` loop.
7. **Memory**: write a memory file only for facts the repo does not hold (machine moves, where files live, owner preferences).

Rules that always apply: never call anything "recovered source"; Tribes text may be quoted in local docs, but nothing from `tribes/` or `recon/` leaves this machine without the owner;
report figures exactly as the tools print them; a failed or skipped check is stated, not left out.
