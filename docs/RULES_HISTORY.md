# Rules: the long form and its history

This is `CLAUDE.md` word for word as it stood on 2026-11-30 (17,427 bytes), before it was shortened to its operative rules
(review of the 118th session: the fixed start of every session was 53.5k tokens, read again on every request). Nothing was
removed from the rules; this file keeps the reasons, dates, measurements and the owner's full words. When `CLAUDE.md` gains or
changes a rule, the long form with its date and reason goes here, under the same heading.

---

# Starsiege reconstruction project

Reverse engineering of *Starsiege* (Dynamix, 1999; Borland C++ 5.0x, Win32). The long-term goal is
C++ that compiles with the original toolchain to a **byte-identical** retail exe
(`docs/MATCHING_BUILD_PLAN.md`). The owner's wider goal: get as close as possible to the original
source, to preserve the developers' work. Prefer work that recovers developer intent and names.

Start a session by reading only `docs/STATUS.md` (short: last result, the figures, and the "Next" list, which is the only
order of work) and doing its "Session start" line: ONE run of `scripts/session_start.py` into a log that is read whole (not a
second run in another form: the double run was 16% of a session's tool output, 2026-11-28). Then open `docs/WORK_PACKAGES.md` for the package you are about
to work (§3: its gate and stop rule; §1: how every package is worked; §4a: the cheap list). Open other docs only for the section the task needs: `docs/MATCHING_BUILD_PLAN.md` (the plan,
§0a first), `docs/HANDOFF_MATCHING.md` §6 (how a file is done) and §8 (traps), `docs/HANDOFF.md` §3 (rebuild
steps) and §5 (cheat sheet). `docs/COLLABORATION.md` (working with the three other projects, scripting, archive and lab: who is asked what, places, protocol, tools, skills; reasons and history in `docs/THREE_PROJECTS.md`). `docs/PRESERVATION_PLAN.md` (the owner's goals for the three projects, the plan for the token budget). `docs/README_Starsiege_Tribes_matching.md` (64 KB) is a reference: search
it, don't read it whole. Project skills (`.claude/skills/`): `backport` (port a Tribes file, diagnose a
failed relink), `starsiege-only` (a class or file with no Tribes source: queue, brief, file bounds, partial swaps, twins), `evidence-intake` (a new build or archive), `handoff` (end of a session), `inbox-intake` (new files in `C:\starsiege_inbox`, the exchange with the three other projects: `docs/COLLABORATION.md`), `verified-copy` (any copy, move or backup that matters; a file reported as changed), `parallel-run` (a time-boxed multi-agent run: workflow `starsiege-timebox`, wrap-up with `scripts/parallel_wrap.py`). The account skills `starsiege-cs-scripting`, `starsiege-data-scripts` and `starsiege-re-workflow` belong to the scripting project (older snapshots, 1.004 addresses): do not use `starsiege-re-workflow` for this repo.

## Keeping token use down
- **The context is the cost (measured 2026-11-23, `scripts/session_review.py`):** every request reads the whole conversation again;
  the five long sessions before this rule ran to 260k-540k tokens of context, reading it again was 61% to 81% of their cost, and a
  `/clear` at each 150k would have saved 26% to 54% of that. `status_update.py` prints
  the context after each result: over 150k, tell the owner that a `/clear` pays now (STATUS is the memory). A self-contained job of
  more than about 30 requests goes to ONE agent with a fresh context. An agent's context costs the same way (2026-11-28: one
  headers agent ran 95 requests to 198k, and the two agents of that session cost 1.9 times the lead): a brief holds ONE
  deliverable and tells the agent to stop and report at about 50 requests or 120k of context (`session_review.py --agents`
  prints its line); a job with two separable halves is two briefs, one after the other. A two-minute check runs in the foreground unless there is
  real work meanwhile; never end a turn only to wait (`docs/WORK_PACKAGES.md` §1.7).
- Never read big files whole (`tables/*.csv`, `work/*.asm`, `data/ghidra_export`). Query them
  with a short `python3 -I` filter, `scripts/func_summary.py` or `scripts/gfn.py <dir> 0xADDR`.
- Long-running or noisy commands write to a log file; show only the summary (`| tail -20`).
- When a sweep or experiment repeats, write a script that runs all of it and prints one table,
  instead of many separate tool calls. Every existing tool has one line in `docs/TOOL_INDEX.md` (generated: `grep -i WORD` it before
  writing a new one; details by named section in `docs/HARNESS.md`). New tools go there, not into this list. The most used: `scripts/next_targets.py` (which file
  next), `vtable_check.py`, `funcdiff.py -s/--slots`, `xref.py`, `objdis.py`, `status_update.py`, `port_file.py --apply`, `swap_bisect.py`,
  `relink_triage.py`, `obj_data.py`, `retdis.py`/`retdata.py` (raw retail code/data), `blockmap.py` (strings and callees per function of a range),
  `variant_sim.py`, `parallel_wrap.py`, `retail_tables.py`, `class_history.py`, `find_in_retail.py` (where a function really is),
  `absent_check.py` (strings not in the 1.000 exe), `sources.py` (all our sources side by side for a name: the first step of a decision), `class_layout.py`, `offset_pairs.py`; experiment harnesses in `scripts/probes/`.
- At the end of a task, update `docs/STATUS.md` in a few lines so the next session needn't re-read.

## Rules (set by the owner; keep them)
- **Never call anything "recovered source".** Everything here is a reconstruction (names,
  structure, behaviour, or newly written C++ that compiles to the same bytes). Non-`verified` names
  are guesses with a confidence number. A guessed name needs no owner answer (owner, 2026-11-18): mark it as a guess in the
  recon comment, `tables/differences_1999.csv` (names column) and `docs/PROGRESS_LOG.md`, and carry on.
- **Tribes is the main reference for developer intent** (owner, 2026-11-18): Tribes and Starsiege were developed at the
  same time on the shared engine, and some Starsiege-only files were lost. Read it, compile it locally, base reconstruction
  files on it inside `recon/`, and quote it in local `docs/` and `tables/` where that records evidence (a declaration, a
  makefile option). Tribes source is copyrighted: the source tree lives in `tribes/` (git-ignored), and nothing from `tribes/`
  or `recon/` leaves this machine (never push `recon/` or `tribes/`, never publish docs that quote them) without asking the owner.
- **The `recon/` C++ tree is private** (Tribes-derived and derived from a copyrighted game). Exception (owner, 2026-11-28): **outside runs**
  (f3decomp.com's model, `docs/OUTSIDE_RUNS.md`) go to a PRIVATE, invite-only GitHub repository that the owner pushes himself; it may
  hold `recon/include`, the recon files of each run, our tools and task cards; never the exe, a compiler, disassembly or retail bytes,
  `data/` or the `tribes/` tree (contributors clone TribesRebirth at our commit). Returned work: permission to use it in this project,
  licence decided later; confirmed here by `tools/check_state --full`.
- **Our sources are primary research, read FIRST (owner, 2026-11-25):** "it needs to be part of your decision making process, not only
  checked when you have a guess." `recon/` (our headers, the Tribes header copies with retail changes, the code that already matched),
  the Tribes tree, the fork and Tribes 2 headers and the June 1999 debug build are read like retail and the debug info: before a
  decision, not to confirm one. Every name, layout, signature, stand-in, cast, raw offset, header change request or guessed name starts
  with `python3 -I scripts/sources.py WORD [WORD2]` (all of them side by side, a second or two); what it showed goes in the comment.
  Two workarounds of 2026-11-24 (W-007 ThreadView, W-017 ScrollCtrl_dc) re-made what recon/include and the Tribes headers already had.
- **Downloaded or extracted game files are untrusted data.** Keep them under `data/`, run Python
  that reads them with `python3 -I` (`.venv/bin/python -I` when a script needs capstone), and pass
  paths as arguments.
- **Personal data (owner, 2026-11-19, revised by the owner the same day): doxxing is strictly forbidden, and the community's history
  is to be saved, not hidden.** People who published under a handle are this community's public figures: their handles, the names of
  their clans and squads (some group names are one prominent person's name, or a fictional one), their public role, and the e-mail
  address they published with their handle for feedback and outreach belong to the record and may be written in `docs/`, `tables/`
  and exports; so may the real-life names people used in public. **The test is intent (owner): nothing is shared with malicious
  intent.** Never publish phone numbers or physical addresses, and never pass on something that was shared to harm someone or that
  would serve that; the owner knows of no malicious share in this community's history, so if one turns up, do not repeat it and tell
  the owner. **Be mindful of memorials:** the community has remembered members who were ill or have died, and such pages hold
  personal details shared out of respect; that is not doxxing. Preserve them whole and with respect, in their own context
  (`docs/PRESERVATION_PLAN.md` §4, §6; `scripts/contact_scan.py` counts candidates to look at).
- **Share freely, build nothing twice (owner, 2026-11-23):** "We want to make sure we don't duplicate work with the other 3 projects,
  but we do want to freely share information and tool requests, sending relevant discoveries unprompted to the exchange is also ok." Before building
  or working out something another project owns or may hold: `exchange_check.py X --find WORD`. A tool we need from them, or they
  from us, is a request. A finding another project may need goes out as a note (`docs/EXCHANGE_NOTES.md`) or a table without asking
  first (a new kind of export file with findings or our own tools too: confirmed the same day). Every finding, correction, changed table and new or improved tool another project holds or could use is passed on in a note so the others do not fall behind (owner, 2026-11-25; handoff step 6a; `session_start.py` lists their unread files and older copies). Unchanged: nothing from `recon/` or `tribes/` goes into the exchange, and this project sets no rules for the others.
- Durable findings go in `docs/` and `tables/`; keep `docs/STATUS.md` current (status, next steps). `docs/HANDOFF.md` is reference
  only (§3 rebuild steps, §5 cheat sheet) and is no longer kept current (owner, 2026-11-20).
- **One order of work (owner, 2026-11-20):** the order of work lives only in the "Next" list of `docs/STATUS.md`. Other documents
  (`WORK_PACKAGES.md`, the plans, the session prompt) explain, and give gates and stop rules; they never hold a second order.
- **Nothing that cost tokens lives only in `work/` (owner, 2026-11-20):** `work/` is git-ignored and in no backup. Job files, results
  logs and recipes go to `recon/` (private) or to `docs/`/`tables/` before the session ends.
- **Tools have a gate and a stop rule too (owner, 2026-11-20):** a new analysis tool is scored against the swapped files (or another
  known truth) before anything relies on it, the score goes in its docstring, and it gets two rounds at most. A tool that misses its
  gate is kept with its measurement (e.g. `scripts/file_bounds.py`: a hint, not the file).
- **Cheapest model that works (owner, 2026-11-19; written here 2026-11-20):** repetitive work (twin jobs, per-function matching,
  table checks) goes to the cheapest agent model that passed a pilot on that kind of work, ONE agent at a time, no swarm; every
  claim of an agent is re-checked with the tools before it is committed. Multi-agent runs only on the owner's opt-in.
- **Budget (owner, 2026-11-20; session counter removed by the owner the same day):** tokens, not time, are the limit. There is no
  session count; the end state (`WORK_PACKAGES.md` Z1) starts when the owner says so.
- **How to work (owner, 2026-11-18):** small chunks (one result, `tools/check_state --full`, commit both repos, then the
  next); high-value targets first (`scripts/next_targets.py`); a class layout is decided from retail evidence, with the
  evidence in a comment, and needs no owner answer. A 1999 difference also gets a row in `tables/differences_1999.csv`.
- **Cheap work (owner, 2026-11-18):** high-value targets are the default, but when the owner asks for cheap or low-token work,
  take items from `docs/WORK_PACKAGES.md` §4a (cheap work list) instead, and keep each one small; add new cheap items there.
  Exception (owner, 2026-11-19): a cheap item marked **blocker** or **multiplier** in §4a (it stops or misleads value work, or
  makes every package cheaper) is done as soon as the value work needs it, without waiting to be asked; mark new ones when found.
- **After the reconstruction (owner, 2026-11-22):** "we will want to make improvements to the binary to make it run better, more
  efficiently, or with less bugs after our reconstruction is complete." Until then such things are only collected: a bug, a community
  fix, a limit or a slow path met on the way gets a line in `docs/AFTER_RECONSTRUCTION.md` (the community `mem.dll` patch sites by
  retail function: `tables/memstar_sites_retail.csv`), and the work carries on. No fix goes into `recon/` now: it would make the exe
  differ from retail 1.000.
- **Compilers may be run (owner, 2026-11-22):** "You can run whatever compilers you keed as needed, ask for any compiler you dont
  have if you ever need another". A compiler or build tool (a Borland release, TASM, a linker) may be downloaded and run under Wine
  without asking again; it is installed beside `C:\BC5`, never over it, and its source and hash go in `docs/TOOLCHAIN.md`. Every
  other downloaded program stays untrusted data that is never run.
- Never run the code-only exe (`work/bin/*.codeonly.exe`); it is for analysis only.

## Layout
```
docs/       findings and formats (markdown)          tables/  CSV results
scripts/    Python analysis tools (stdlib only)      scripts/pc_windows/  old Windows batch helpers
tools/      bcc32/ilink32/tasm32/tlink32 wrappers for Wine, setup   recon/   private C++ reconstruction (own git repo)
data/       builds, recordings, archives (git-ignored; see docs/LINUX_SETUP.md)
tribes/     TribesRebirth clone @ 1105fd0890c19c13f816b91e51b9cf0658ffc63c (git-ignored)
work/       bin/ out/ and listings, regenerated by the pipeline (git-ignored, NOT backed up: keep nothing here that cost tokens)
ghidra/     Ghidra 12.2, projects proj_retail (1.000, use this) and proj (1.004, reference); exports in data/ghidra_export*, read with scripts/gfn.py
```
Scripts expect to run from `work/` with `bin/` and `out/` beside them (see `docs/HANDOFF.md` §3).

## Toolchain
- Target exe: `data/builds/Starsiege_1000_retail.exe` (unmodified CD build). **Retail 1.000 is the only target**
  (owner, 2026-11-18). Every other build (1.003, 1.004, the Action Pack exe, demos, pre-releases, tools) is reference only:
  use it for names and evidence, never as something to match. New tools default to retail addresses.
- **Terms:** "retail 1.000" is what the target exe shows; that is the evidence for every difference we record. Do not write "1999"
  for it: 1.003, 1.004 and the Aug 1999 Action Pack build are 1999 too and some already differ. `tables/differences_1999.csv`
  (name kept) column `retail_1000` is what 1.000 shows, `tribes` the Tribes form, `in_1004` whether the unpatched 1.004 still shows
  the 1.000 form (`scripts/diff_1004.py`; evidence only, 1.004 work paused until 1.000 is complete), `history` the class size per build (`scripts/class_history.py`; retail is not always
  between the pre-releases and 1.004: ScrollCtrl and Control lost and regained members around it). "The 1999 file/scripts" means the original Starsiege source or data, which is fine. "Absent in 1.000" = a function or command whose
  strings are not in the retail 1.000 exe (`scripts/absent_check.py`); it is removed from the recon copy with a `// retail 1.000:` note.
- Compiler: Borland C++ 5.02 under Wine via `tools/bcc32`; assembler **TASM32 5.2** via `tools/tasm32` (byte-identical for 26
  Tribes `.asm` segments, `docs/TOOLCHAIN.md`); linker **ILINK32** via `tools/ilink32` (calibrated:
  `docs/TOOLCHAIN.md`; the plan's TLINK32 assumption was wrong, see there).
- Disassembly: `objdump -d -M intel`; decompilation: `data/ghidra_export_retail` (retail 1.000 addresses, made by
  `tools/ghidra_export`, read with `scripts/gfn.py`); `data/ghidra_export` is the older export with 1.004 addresses.
- Borland `__fastcall`: args in eax, edx, ecx. Cheat sheet: `docs/HANDOFF.md` §5.

## Working with agent teams
Teammates each own a separate set of files (one TU, one tool, or one doc). Only the `headers`
owner edits shared headers in `recon/include/`; others send it change requests. A file is done when
it is in `tools/swaps.txt` and `tools/check_state --full` prints `ALL CHECKS PASSED` (the relinked
exe is identical outside `.reloc`), not when the code compiles or a per-function diff says EXACT.
**A Starsiege-only class (no Tribes file) is closed (owner, 2026-11-20)** when every function is exact, `functional` (the rule in
`docs/WORK_PACKAGES.md` S1, list `tables/functional.csv`) or at its stop rule (two rounds of variants that do not move the first
difference); do not hold a class open for its last stubborn functions. The headline still counts only what is in the relink; exact
functions outside it are the second tier (`scripts/second_tier.py`), reported apart.
Per-function figures come from `scripts/port_file.py` / `scripts/tu_report.py`; the headline figure
from `tools/ssdiff status` (synced from the relink, `docs/HARNESS.md`); after a failed relink run
`python3 -I scripts/relink_triage.py`. Report figures exactly.

## 2026-12-02: four decisions after the review of the sessions since the 120th (owner: "All.")
The owner's question (145th): "Our sessions, beginning around session 120 have seemed to me to be a lot different. We attempted to refine our
plan, tools, skills, and docs since, but did we make a larger mistake somewhere? We need to get back to competent tool use, record keeping,
and skill use." The measurement and the lead's reading: `docs/PROGRESS_LOG.md`, 145th (`scripts/probes/session_trend.py`): no single bad
change at the 120th; the yield fell on 2026-11-29 when back-ports and whole files ran out, and it was answered by adding rules, tools and
doc text (1.15 MB of docs, 83 KB of skills, 278 scripts), while the slips were at a session's edges (the `handoff` skill not loaded in 76
sessions, `inbox-intake` not since 11-29, 14 sessions without a log heading, five waves without cost rows). Five proposals were put; the
fifth (context switches in `.claude/settings.json`) was answered "All" the same day. On 2026-12-02 the owner answered the other four with
"All." (read as: 1 to 4 accepted). Their words as put:
1. **Stop adding for now.** A session reconstructs. Friction gets one line in the cheap list and is built only when the item in hand is
   blocked on it. A review returns at most two changes, each naming what it removes. On "pick a multiplier or blocker" take a blocker with
   bytes behind it, not a new tool. (Replaces "tools first" of the old handoff step 0 and "multipliers first" of 2026-11-30 as a session's
   opening; a §4a item marked blocker or multiplier is still done when the value work needs it.)
2. **STATUS back to a plain status.** One Next list in one numbering (it had letters A-C on top of numbers 0-6), each item naming its
   skill. Standing rules that `CLAUDE.md` already holds leave it. The lead drafts; the owner approves before it replaces the current one
   (draft: `docs/STATUS_DRAFT.md`, 2026-12-02). **In force 2026-12-02 (147th):** the owner left it to the lead ("Do the status draft thing if you think it's wise"); the draft, with the 147th's State line, replaced `docs/STATUS.md`; the draft file is removed (git history).
3. **Make the session edges mechanical.** `session_start.py` prints the skill to load as its last line (from the STATUS line
   `**Skill to load:**`). The handoff skill is cut down to what `commit_both.py` does not already do (the session's log heading, wave cost
   rows, the exchange step) and runs before every `/clear`. The only tool change.
4. **Pause class-run waves.** One agent with a full budget on items whose pairing is known. (Waves of 2026-12-01: 35 agents, 17,280 B,
   0.58 B per 1,000 units, 16 gates failed; 2026-11-27: 30 agents, 65,952 B, 1.14, 4 failed.)
Not changed: the model and effort of the main thread, the `/clear` line at 150k, no further full review round.

## 2026-12-05: one agent rule; listings off the public branch (owner: "Do as yiu recommended last session")
Review of the plans (173rd, run wf_10244493-18d, `recon/notes/reports/plan_review_2026-12-05.md`) put three questions to the owner
with one recommendation each (STATUS questions 6-8). He answered in the 174th session with the words above; read as "all three as
recommended" (he accepts recommendations wholesale: 2026-11-22 twice, 2026-12-02 "All").

**6. The agent rule.** It stood in at least eight places in two forms that excluded each other: `CLAUDE.md` ("ONE agent at a time,
no swarm", "only on the owner's opt-in", "class-run waves are paused (owner, 2026-12-02)"), decision 4 of 2026-12-02 above, STATUS
("opt-in stands", "opted in 2026-11-24", "waves are paused"), `WORK_PACKAGES` 1.7 (only on his words in the same session), the
parallel-run skill, the memory note of 2026-11-19. The owner's words after the pause, none of which had reached a rule file (local
time, -0500; transcripts of the sessions named in the review):
- 2026-12-02 23:24-23:46, eighteen hours after the pause: "Any ai related functions, go ahead and run subagents, as many as you need
  for the ai work"; "We need to solve as much as we can in the next 30 minutes, run agents now"; "Start a clasa run too"; "More
  agents. Start more agents. Idc if you start 100, do work now"; "Blow through tokens, you have alot of tokens and only like 18
  minites to use them" (one time-boxed use of an allowance about to reset).
- 2026-12-03 13:52: "Lets do more swarm style runs". 2026-12-03 22:47: "Dont be afraid to do awave". 2026-12-04 02:15: "Swarm".
- 2026-12-05 00:15: "I like having multiple agents when appropriate, but I don't always know when thst is the case".
He never said "standing"; "opt-in stands" in STATUS was the lead's wording, and ten runs of the 164th-172nd started on "Continue".
**The rule now (the wording he accepted):** the lead picks the mode per task, says it in one line before the run with the reason,
and reports after it what it brought per cost unit. The test, from our own records: agents suit independent items with their own
gate (2026-11-27: 30 agents, 65,952 B, 4 gates failed), a round of spellings on ONE stuck function (172nd: 8 Sonnet agents, three
functions exact), a self-contained job of more than about 30 requests, a second reader for a result; they do not suit items that
share a header or a file, a puzzle that needs accumulated context (the guiPersTags linker order: six sessions of the lead), a queue
of hard leftovers only (2026-12-01: 35 agents, 17,280 B, 16 gates failed: what he paused), a handful of tool calls. The test also
applies with ultracode on (the harness then asks for a workflow on every substantive task; the project rule decides). A burn of
spare allowance before a reset stays his call. Every agent's model is named, never inherited (the review's own ten agents and 13
earlier ones ran on the session model by omission; the 2026-11-27 pilot had rejected Opus for class runs).
What the measurements say so far (review, about +-30%): part-matcher waves since 2026-12-03 made 0.74 to 0.80 B per 1,000 agent
units, the band of the paused waves (0.58, 1.14); whole files led by the lead, probe-model-apply and small spelling rounds paid
best; the two consoleCallbacks hold 29.9M units and 0 banked bytes (they count only whole).

**7. The Next list goes where the bytes are.** 697,292 B of the 780,800 unstarted lay in ranges of class runs already recorded and
no Next item owned them; item 3, "the main line", pointed at a queue of 20,448 B. The list is ranked by bytes left with a known
next step (survey run wf_30e6c81f-bf8 of the 174th: per function what is unwritten, stuck or exact but not in the relink), ids
are plain 1..N, and DatPlugin's consoleCallback is back in.

**8. Listings of retail code leave the public `recon` branch.** The review found three by hand; `scripts/probes/listing_scan.py`
found 15 (22,324 lines of address and mnemonic, none with raw bytes; the oldest from 2026-11-22, before the branch was public),
saved by agents into `recon/program/tools_<name>/` as their brief told them to keep helper files there. They are untracked and
ignored, with six cached `.pyc`; the working copies stay for the run tools and are regenerable (`scripts/retdis.py`). They remain
in the branch's history: rewriting it needs a force-push, which is done only on the owner's word (STATUS question).

## 2026-12-05: "prepare" a run starts no agents (owner: "I said prepare the swarms not start them")
187th session. The owner's request after a `/clear` was "Prepare more swarm runs", with ultracode on. The lead built the unit lists
and the launch files for waves 6-9 and the header chain, and on the way started two workflows of its own: a second survey (run
wf_7d414440-3af, 20 Sonnet agents, 3,528k cost units) and a check of the finished items (wf_a21ffc88-26a, 6 Sonnet agents, 874k units).
No matcher wave and no header run was launched, and both runs were read-only. The owner's words on the summary: "I said prepare the
swarms not start them".
- The rule (one clause in `CLAUDE.md` "Agents"): a request to prepare a run starts no agent workflow, a read-only survey, verifier or
  check included; the lead prepares inline with the tools, and a survey that seems needed is proposed with its estimated cost first.
- The lead's reading that led to the mistake, kept for the record: that finding the items was part of preparing, and that the
  ultracode switch covered read-only runs. The agent rule of the same day already said that this switch does not pick the mode.
- What the two runs left, since the units are spent: `recon/notes/reports/open_ranges_survey2_2026-12-05.csv` and the checked wave
  files (`recon/notes/swarm_prep_2026-12-05.md`).

## 2026-12-06 (189th): a review of outside work asks three things (owner's correction)
- The owner asked: "Check this site out for improvements to our workflow or tooling" (library.hashemlabs.com/toolsets), then sent the f4d toolset zip.
  The lead briefed ten readers on ten named costs only and reported two cost savers. The owner: "It shouldn't just be about cutting costs, but
  also things we may have got wrong or methods to solve problems we didn't know about yet."
- What the cost brief had missed: it labelled whole parts "does not transfer", left one section of their notes unread, and asked nobody to compare
  their experience with our rules. The second pass (three kinds of finding, a cite on both sides, a refuting verifier, the cheapest test on our own
  data, one finder starting from OUR open problems) found that `starsiege-only/SKILL.md` and `matcher.md` still carried the register-only line of
  2026-11-21 that WORK_PACKAGES S3 had corrected on 2026-12-04, and five doubts or methods that stand untested (PROGRESS_LOG 189th, T2-T6).
- The rule in CLAUDE.md ("No additions for now"): the limit of two changes stays for what a review asks to BUILD; what it looks for is all three.
