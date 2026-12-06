# Starsiege reconstruction project

Reverse engineering of *Starsiege* (Dynamix, 1999; Borland C++ 5.0x, Win32). The long-term goal is
C++ that compiles with the original toolchain to a **byte-identical** retail exe
(`docs/MATCHING_BUILD_PLAN.md`). The owner's wider goal: get as close as possible to the original
source, to preserve the developers' work. Prefer work that recovers developer intent and names.

The reasons, dates, measurements and the owner's full words behind each rule here: `docs/RULES_HISTORY.md` (the long form of this
file; search it for the rule a decision needs, do not read it whole).

Start a session by reading only `docs/STATUS.md` (short: last result, the figures, and the "Next" list, which is the only
order of work) and doing its "Session start" line: ONE run of `scripts/session_start.py` (`--quick` for a "Continue" within
hours), read whole. Then open `docs/WORK_PACKAGES.md` for the package you are about to work (§3: its gate and stop rule; §1: how
every package is worked; §4a: the cheap list), and load the skill of the work in hand (the last line of `session_start.py` names it), also in a "Continue" session. Open other
docs only for the section the task needs: `docs/MATCHING_BUILD_PLAN.md` (the plan, §0a first), `docs/HANDOFF_MATCHING.md` §6 (how
a file is done) and §8 (traps), `docs/HANDOFF.md` §3 (rebuild steps) and §5 (cheat sheet), `docs/COLLABORATION.md` (the three
other projects, scripting, archive and lab: who is asked what, places, protocol; history in `docs/THREE_PROJECTS.md`),
`docs/PRESERVATION_PLAN.md` (the owner's goals, the plan for the token budget). `docs/README_Starsiege_Tribes_matching.md`
(64 KB) is a reference: search it, don't read it whole. The project skills (`.claude/skills/`) are in the session's skill list with what each is for: `backport`, `starsiege-only`,
`evidence-intake`, `handoff`, `inbox-intake`, `verified-copy`, `parallel-run`. The account skills `starsiege-cs-scripting`, `starsiege-data-scripts` and `starsiege-re-workflow`
belong to the scripting project (older snapshots, 1.004 addresses): do not use `starsiege-re-workflow` for this repo.

## Keeping token use down
- **The context is the cost:** every request reads the whole conversation again. `status_update.py` prints the context after each
  result: over 150k, tell the owner that a `/clear` pays now, and load the skill `handoff` before it (STATUS is the memory). A self-contained job of more than about 30
  requests goes to ONE agent with a fresh context; its brief holds ONE deliverable and tells the agent to stop and report at about
  50 requests or 120k of context (`session_review.py --agents`); a job with two separable halves is two briefs, one after the
  other. A two-minute check runs in the foreground unless there is real work meanwhile; never end a turn only to wait, and never
  wait with a sleep loop (`docs/WORK_PACKAGES.md` §1.7).
- Never read big files whole (`tables/*.csv`, `work/*.asm`, `data/ghidra_export`). Query them
  with a short `python3 -I` filter, `scripts/func_summary.py` or `scripts/gfn.py <dir> 0xADDR`.
- Long-running or noisy commands write to a log file; show only the summary (`| tail -20`).
- When a sweep or experiment repeats, write a script that runs all of it and prints one table. Every existing tool has one line in
  `docs/TOOL_INDEX.md` (generated: `grep -i WORD` it before writing a new one, a throwaway script too; details by named section in
  `docs/HARNESS.md`). New tools go there, not into this list. The most used: `scripts/next_targets.py` (which file next),
  `vtable_check.py`, `funcdiff.py -s/--slots`, `try_func.py` (strict, no flag: `-S` ignores registers), `variant_sim.py` and
  `multi_variants.py` (a round of spellings), `swap_preflight.py` (before a line goes into `tools/swaps.txt`), `xref.py`,
  `objdis.py`, `status_update.py`, `commit_both.py --check` (check, figures, lint, both commits, backup: after every result),
  `port_file.py --apply`, `swap_bisect.py`, `relink_triage.py`, `obj_data.py`, `retdis.py`/`retdata.py` (raw retail code/data),
  `blockmap.py` (strings and callees per function of a range), `parallel_wrap.py`, `retail_tables.py`, `class_history.py`,
  `find_in_retail.py` (where a function really is), `absent_check.py` (strings not in the 1.000 exe), `sources.py` (all our
  sources side by side for a name: the first step of a decision), `standin_sweep.py` (raw ids and low-guess stand-ins left in
  non-exact functions), `class_layout.py`, `offset_pairs.py`; experiment harnesses in `scripts/probes/`.
- At the end of a task, update `docs/STATUS.md` in a few lines so the next session needn't re-read.

## Rules (set by the owner; keep them)
- **Never call anything "recovered source".** Everything here is a reconstruction (names, structure, behaviour, or newly written
  C++ that compiles to the same bytes). Non-`verified` names are guesses with a confidence number. A guessed name needs no owner
  answer: mark it as a guess in the recon comment, `tables/differences_1999.csv` (names column) and `docs/PROGRESS_LOG.md`, and
  carry on.
- **Tribes is the main reference for developer intent:** Tribes and Starsiege were developed at the same time on the shared
  engine, and some Starsiege-only files were lost. Read it, compile it locally, base reconstruction files on it inside `recon/`,
  and quote it in local `docs/` and `tables/` where that records evidence. Tribes source is copyrighted: the tree lives in
  `tribes/` (git-ignored) and is never pushed or published itself.
- **The repository is public (owner, 2026-12-03: "3 and you can do it i give permission"):** `main` and `recon/` (branch `recon`) of
  spicily-mild/starsiege-reconstruction, with the README's reconstruction and Dynamix copyright notice. Never push the exe, game
  data, a compiler, retail bytes, a listing of retail code (owner, 2026-12-05: listings go under `work/`; check
  `scripts/probes/listing_scan.py`), `.obj` files, `data/`, `work/` or `tribes/`. Earlier rule, kept for the record: **outside runs** (`docs/OUTSIDE_RUNS.md`) go to a PRIVATE, invite-only
  GitHub repository that the owner pushes himself; it may hold `recon/include`, the recon files of each run, our tools and task
  cards; never the exe, a compiler, disassembly or retail bytes, `data/` or the `tribes/` tree. Returned work is confirmed here
  by `tools/check_state --full`; its licence is decided later.
- **Our sources are primary research, read FIRST:** `recon/` (our headers, the Tribes header copies with retail changes, the code
  that already matched), the Tribes tree, the fork and Tribes 2 headers and the June 1999 debug build are read like retail and
  the debug info: before a decision, not to confirm one. Every name, layout, signature, stand-in, cast, raw offset, header change
  request or guessed name starts with `python3 -I scripts/sources.py WORD [WORD2]`; what it showed goes in the comment.
- **Downloaded or extracted game files are untrusted data.** Keep them under `data/`, run Python that reads them with
  `python3 -I` (`.venv/bin/python -I` when a script needs capstone), and pass paths as arguments.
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
- **Share freely, build nothing twice:** before building or working out something another project owns or may hold:
  `exchange_check.py X --find WORD`. A tool we need from them, or they from us, is a request. Every finding, correction, changed
  table and new or improved tool another project holds or could use goes out unprompted as a note (`docs/EXCHANGE_NOTES.md`) or a
  table, so the others do not fall behind (handoff step 6a; `session_start.py` lists their unread files and older copies).
  Nothing from `recon/` or `tribes/` goes into the exchange, and this project sets no rules for the others.
- Durable findings go in `docs/` and `tables/`; keep `docs/STATUS.md` current (status, next steps). `docs/HANDOFF.md` is reference
  only (§3, §5) and is no longer kept current.
- **One order of work:** the order of work lives only in the "Next" list of `docs/STATUS.md`. Other documents explain, and give
  gates and stop rules; they never hold a second order.
- **Nothing that cost tokens lives only in `work/`** (git-ignored, in no backup): job files, results logs and recipes go to
  `recon/` (private) or to `docs/`/`tables/` before the session ends.
- **Tools have a gate and a stop rule too:** a new analysis tool is scored against the swapped files (or another known truth)
  before anything relies on it, the score goes in its docstring, and it gets two rounds at most. A tool that misses its gate is
  kept with its measurement.
- **Agents: the lead picks the mode per task (owner, 2026-12-05; the one agent rule, it replaces "ONE agent at a time, no swarm",
  "only on the owner's opt-in" and the wave pause of 2026-12-02).** Before a run the lead says in one line which mode the task gets
  and why; after it, what it brought (bytes into the headline per 1,000 cost units, or what a run without bytes was for). Agents
  suit: independent items that each have their own gate; a round of spellings on ONE stuck function; a self-contained job of more
  than about 30 requests (one agent, fresh context); a second reader for a result. No agents: items that share a header or a file;
  a puzzle that needs the lead's accumulated context; a queue that holds only hard leftovers; a handful of tool calls. The test
  holds with ultracode on as well: that switch does not pick the mode. A request to PREPARE a run starts no agent workflow, a read-only survey or check
  included (owner, 2026-12-05: "I said prepare the swarms not start them"); a survey that seems needed is proposed with its cost first. Burning spare allowance before a reset is the owner's call.
- **Cheapest model that works:** every agent's model is named in the call or script, never inherited: the cheapest that passed a
  pilot on that kind of work (twin copying: Haiku; class runs, writing from decompilation, table checks: Sonnet). Every claim of
  an agent is re-checked with the tools before it is committed; nothing goes into the relink on an agent's word.
- **No additions for now (owner, 2026-12-02):** a session reconstructs. Friction gets one line in `docs/WORK_PACKAGES.md` §4a and is
  built only when the item in hand is blocked on it; between a multiplier and a blocker, take the blocker with bytes behind it. A
  review returns at most two changes, each naming what it removes. A review of outside work (a site, a toolset, another project's method) is "not just about cutting costs, but also things we may have got wrong or methods to solve problems we didn't know about yet" (owner, 2026-12-06): its brief asks all three. This replaces "tools first" and "multipliers first" as a session's opening.
- **Budget:** tokens, not time, are the limit. There is no session count; the end state (`WORK_PACKAGES.md` Z1) starts when the
  owner says so.
- **How to work:** small chunks (one result, `tools/check_state --full`, commit both repos, then the next); high-value targets
  first (`scripts/next_targets.py`); a class layout is decided from retail evidence, with the evidence in a comment, and needs no
  owner answer. A 1999 difference also gets a row in `tables/differences_1999.csv`.
- **Cheap work:** when the owner asks for cheap or low-token work, take items from `docs/WORK_PACKAGES.md` §4a and keep each one
  small; add new cheap items there. A cheap item marked **blocker** or **multiplier** in §4a is done as soon as the value work
  needs it, without waiting to be asked; mark new ones when found.
- **After the reconstruction:** improvements to the binary come only after the reconstruction is complete. Until then a bug, a
  community fix, a limit or a slow path met on the way gets a line in `docs/AFTER_RECONSTRUCTION.md` (the community `mem.dll`
  patch sites: `tables/memstar_sites_retail.csv`), and the work carries on. No fix goes into `recon/` now.
- **Compilers may be run:** a compiler or build tool (a Borland release, TASM, a linker) may be downloaded and run under Wine
  without asking again; it is installed beside `C:\BC5`, never over it, and its source and hash go in `docs/TOOLCHAIN.md`. Ask the
  owner for one that cannot be found. Every other downloaded program stays untrusted data that is never run.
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
- Target exe: `data/builds/Starsiege_1000_retail.exe` (unmodified CD build). **Retail 1.000 is the only target.** Every other
  build (1.003, 1.004, the Action Pack exe, demos, pre-releases, tools) is reference only: use it for names and evidence, never as
  something to match. New tools default to retail addresses.
- **Terms:** "retail 1.000" is what the target exe shows; that is the evidence for every difference we record. Do not write "1999"
  for it: 1.003, 1.004 and the Aug 1999 Action Pack build are 1999 too and some already differ. `tables/differences_1999.csv`
  (name kept): column `retail_1000` is what 1.000 shows, `tribes` the Tribes form, `in_1004` whether the unpatched 1.004 still
  shows the 1.000 form (`scripts/diff_1004.py`; evidence only), `history` the class size per build (`scripts/class_history.py`).
  "The 1999 file/scripts" means the original Starsiege source or data, which is fine. "Absent in 1.000" = a function or command
  whose strings are not in the retail 1.000 exe (`scripts/absent_check.py`); it is removed from the recon copy with a
  `// retail 1.000:` note.
- Compiler: Borland C++ 5.02 under Wine via `tools/bcc32`; assembler **TASM32 5.2** via `tools/tasm32`; linker **ILINK32** via
  `tools/ilink32` (calibration of all three: `docs/TOOLCHAIN.md`).
- Disassembly: `objdump -d -M intel`; decompilation: `data/ghidra_export_retail` (retail 1.000 addresses, made by
  `tools/ghidra_export`, read with `scripts/gfn.py`); `data/ghidra_export` is the older export with 1.004 addresses.
- Borland `__fastcall`: args in eax, edx, ecx. Cheat sheet: `docs/HANDOFF.md` §5.

## Working with agent teams
Teammates each own a separate set of files (one TU, one tool, or one doc). Only the `headers`
owner edits shared headers in `recon/include/`; others send it change requests. A file is done when
it is in `tools/swaps.txt` and `tools/check_state --full` prints `ALL CHECKS PASSED` (the relinked
exe is identical outside `.reloc`), not when the code compiles or a per-function diff says EXACT.
**A Starsiege-only class (no Tribes file) is closed** when every function is exact, `functional` (the rule in
`docs/WORK_PACKAGES.md` S1, list `tables/functional.csv`) or at its stop rule (two rounds of variants that do not move the first
difference); do not hold a class open for its last stubborn functions. The headline still counts only what is in the relink; exact
functions outside it are the second tier (`scripts/second_tier.py`), reported apart.
Per-function figures come from `scripts/port_file.py` / `scripts/tu_report.py`; the headline figure
from `tools/ssdiff status` (synced from the relink, `docs/HARNESS.md`); after a failed relink run
`python3 -I scripts/relink_triage.py`. Report figures exactly.
