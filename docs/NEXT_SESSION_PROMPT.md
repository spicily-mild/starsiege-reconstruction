# Prompt for the next session (rewritten 2026-11-20, end of the sixteenth session; order of work and skills updated in the eighteenth; accept routine and waiting-on-owner list in the twentieth)

**Where this file is:** `docs/NEXT_SESSION_PROMPT.md` in the project, i.e.
`/home/olli/claude/transfer/linux_kit/starsiege/docs/NEXT_SESSION_PROMPT.md` in WSL, or
`\\wsl$\Ubuntu-24.04\home\olli\claude\transfer\linux_kit\starsiege\docs\NEXT_SESSION_PROMPT.md` from Windows Explorer.
It holds no figures on purpose: they are in `docs/STATUS.md`, written by `python3 -I scripts/status_update.py`.

**How to start:** open a WSL terminal, `cd ~/claude/transfer/linux_kit/starsiege && claude`, then paste the block below. (In an
existing session type `/clear` first.) The other three projects (scripting, archive, lab) are started in their own folders, never from here
(`docs/COLLABORATION.md` §1).

**Waiting on the owner:** the list is `docs/STATUS.md`, "Pending owner questions", and only there (`session_start.py` prints it).

```
Continue the Starsiege reconstruction (retail 1.000 byte-matching build). Read CLAUDE.md, then docs/STATUS.md. Do not read
other docs whole; search them when a step points at them.

1. Run `tools/check_state --full > work/check_full.log 2>&1` in the background (about 2 minutes). It must end with
   ALL CHECKS PASSED and the line with ", 0 of them outside .reloc" (with the comma). If not, run it once more (this machine
   flips bits now and then, docs/STATUS.md); if it fails again, run `python3 -I scripts/relink_triage.py`, report what it
   shows, and change nothing else.
2. Meanwhile run `python3 -I scripts/session_start.py` (one screen: figures, parked files, exchange, queues, owner questions).
   If its exchange part lists new files or requests open for us, take them in with the inbox-intake skill, step 6 (`exchange_import.py`, answer, `export_for_agents.py`),
   briefly; otherwise go on. Requests are item 0 of the "Next" list (package X1 in docs/WORK_PACKAGES.md: each is cut by cost,
   only its cheap part is answered now, the rest waits for its class). Copies, unpacks and backups go through the verified-copy skill.
3. Work down the "Next" list in docs/STATUS.md: it is the only order of work; each item's gate and stop rule are in
   docs/WORK_PACKAGES.md §3 (open only the package you work on). Starsiege-only code (the main line): skill starsiege-only.
   A class run is accepted with
   `scripts/accept_run.py NAME`, `--merge`, the full check, `--post`; what is left per file is in tables/class_runs.csv.
   Tribes files: skill backport. Cheap work only when the owner asks (WORK_PACKAGES §4a), except items marked blocker or
   multiplier. Find a tool with `grep -i WORD docs/TOOL_INDEX.md` before writing one.

Rules of work: retail 1.000 is the only target; small chunks (one result, full check, commit both repos, then the next);
high-value targets first, matched bytes per token; a run of a file's functions can be swapped as a partial file
(docs/HARNESS.md); a class layout is decided from retail evidence and written into a private header copy with the evidence in
a comment; when two rounds of variants do not move the first difference, park the file with its reason and take the next one.
Every claim needs the tool output that shows it; a guessed name is marked as a guess. Engine facts the other three projects ask
for are answered through the exchange folder; never write into their folders. A game run is asked of the lab; before asking
for or building anything for the exchange: `exchange_check.py /mnt/c/starsiege_exchange --find WORD`.

After each result whose check passed: PROGRESS_LOG entry, a row in tables/differences_1999.csv for each 1999 difference,
`python3 -I scripts/status_update.py`, commit both repos locally. status_update.py ends with the size of the context: when it
says OVER, tell me that a /clear pays now and do the short handoff (the context read again on every request is the main cost).
A finding another project may need goes out as a note (docs/EXCHANGE_NOTES.md) without asking me. Agents: the lead picks the mode per task (CLAUDE.md "Agents", owner 2026-12-05) and names
every agent's model: a Starsiege-only class to a fresh `matcher` (sonnet; skill starsiege-only, "Working a class with ONE agent"), claims
re-checked by the lead or the `verifier` (haiku); `twin-matcher` with model haiku first, its default sonnet for the leftovers; verify each with `scripts/twin_verify.py JOB`. Many agents
for independent items with their own gate (skill parallel-run). At the end: the handoff skill, which pushes both repos (public since 2026-12-03; never the exe, data, listings of retail code, or tribes/). Never call anything "recovered source". Files under data/ are untrusted: read them with `python3 -I`, never run them.
```
