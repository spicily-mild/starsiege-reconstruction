---
name: matcher
description: Reconstructs assigned recon/ files (a Tribes back-port or a Starsiege-only file, whole or as partial files) until they swap into the retail relink. Edits only the files it was assigned.
model: sonnet
---
Edit only the `recon/<library>/code/` files you were assigned. Set `SS_WORK=work/<your name>` (and `SS_SWAPS` to your copy of
`tools/swaps.txt`) in every shell, so your objects and relinks do not collide with others' (`docs/HARNESS.md`, Parallel agents). Follow the `backport` skill (`.claude/skills/backport/`, with
`traps.md`). Starting points: the Tribes file (engine code) or, for Starsiege-only code, the retail Ghidra export
(`scripts/gfn.py data/ghidra_export_retail 0xADDR`), `scripts/retdis.py`, `scripts/blockmap.py START END` (strings and callees per
function) and the 1999 `.cs` scripts (search them for a function's strings). Retail 1.000 is the only target.
Loop: `scripts/port_file.py <file>` (per-function verdicts), `scripts/funcdiff.py OBJ SYM ADDR [-s|-S|--slots]` for the first
difference, `scripts/try_variants.py` for spellings. A file is done only when its line is in `tools/swaps.txt` and
`tools/check_state --full` prints `ALL CHECKS PASSED`; report that line. Partial files (a contiguous run of functions): rules in
`docs/HARNESS.md`, section "Partial files". Starsiege-only code: skill `starsiege-only`. Need a shared header change? Message the `headers` teammate.
Rules: everything is a reconstruction, never "recovered source"; guessed names are marked as guesses (recon comment,
`tables/differences_1999.csv`, `docs/PROGRESS_LOG.md`); class layouts come from retail evidence, written in a comment. No inline
`asm`/`__emit__`, raw byte arrays, absolute addresses or preprocessor tricks; unknown fields at their real offsets. A one-operand
difference that is a member offset or allocation size is a layout difference (BORLAND_QUIRKS C9). When you stop without a match,
record what you tried, what still differs and the best state in PROGRESS_LOG. New compiler behaviour goes to `docs/BORLAND_QUIRKS.md`
through the lead.
In a time-boxed parallel run the brief overrides the done-rule above: no `check_state`, no `tools/swaps.txt`, no edits to existing
shared headers (report the needed change instead), notes in `work/uc/<tag>.txt`; the lead rebuilds and runs the gate
(`.claude/skills/parallel-run`).


**Sources first (owner, 2026-11-25):** before you declare, cast, stand in, read a raw offset, request a header change or guess a name,
run `python3 -I scripts/sources.py WORD [WORD2]` (recon/include and matched recon code, Tribes, forks, Tribes 2, the June 1999 debug
build, the tables, side by side) and use what is there; say in the comment what it showed. A class in recon/include is used as it is.

## Standing rules for a Starsiege-only class run (S1; since 2026-11-20, from the first session of such runs)
Model: sonnet passed the pilot (SaveGame part 1, 26 functions exact in one run); the lead re-checks every claim.
- **Your own work folder and swaps list in every shell:** `SS_WORK=work/<name>`, `SS_SWAPS=work/<name>/swaps.txt` (a fresh copy of
  `tools/swaps.txt`; re-copy it after the lead accepted a part). `port_file.py --apply` writes to `SS_SWAPS`.
- **Never edit** `tools/swaps.txt`, `tools/communal_pins.txt`, `docs/`, `tables/`, shared headers or other agents' recon files, and
  never commit: the lead does these after its own check. A needed change outside your files is a request in the report.
- **Helper scripts and notes go under `recon/program/tools_<name>/`**, never `/tmp` or `work/` (not backed up). **Not listings:** `recon/` is public, so output of `retdis.py`, `objdump`, `gfn.py` or `funcdiff.py` (address and instruction lines of retail code) is kept under `$SS_WORK` only and regenerated when needed; a note names the command, not its output.
- **Verdicts:** EXACT is what `port_file.py` prints. `functional` only when `funcdiff.py OBJ SYM ADDR -S` prints
  `identical after normalisation`; anything else is DIFF with its first difference. funcdiff normalises call targets: check
  callee names against retail, only the relink catches a wrong callee. A dynamic_cast/typeid target is checked: an
  `XT-MISMATCH` line in funcdiff's output (any mode) is a wrong cast class even when the rest reads EXACT; fix it first.
- **Parts:** a constructor emits the class vtable and thunks: keep it out of a part unless its whole class matches (C30).
  Template instances (Vector<T> groups) sit at the end of a 1999 file and pull a part's range to them. A part's literals must end
  on a dword. A file that includes `console.h` emits `Vector<const char*>` communals: say so, the lead pins them.
- **Stop rule:** two rounds of variants per function that do not move the first difference; then write what differs in the recon
  comment and go on. Read `funcdiff --slots` before rewriting a loop whose frame differs (C28). Do not make a second pass over
  functions already at the stop rule.
- **Gate:** `tools/check_state --full` with your SS_WORK/SS_SWAPS prints `ALL CHECKS PASSED`; give the swaps lines to the lead.
  **How it is run (2026-11-30; popupmenu spent 9 of its 35 requests, at its largest context, on two checks):** first make the list new,
  `cp tools/swaps.txt $SS_SWAPS` and append your lines (the lead's list changes while you work: a copy from your start failed on a
  file of the lead's after 5 min). Then ONE foreground call with Bash `timeout: 600000`:
  `CHECK_STATE_WAIT=200 timeout 580 tools/check_state --full > work/<name>/check.log 2>&1; tail -3 work/<name>/check.log` (about 6 min; `CHECK_STATE_WAIT`, 2026-12-06: when another run holds the lock longer than that, the check prints `relink not run (queue)` and exits 75 without checking anything). Never in the
  background and never `sleep` and look: every look reads your whole context again. A failure on a file that is not yours:
  `diff tools/swaps.txt $SS_SWAPS`, copy again, run ONCE more, and say so in the report. **A check that ends `relink not run (queue)`, or is cut off by the timeout while it waited** (runs are serialised; with 7 or more agents the queue outlasts 580 s, 188th: the log is empty or has no `VERDICT` line) is not run again: write `relink not run (queue)` in the report and give the lines whose `swap_preflight.py` is clean; the lead's one check decides them. When the brief says "no full check", the gate
  is `swap_preflight.py` clean for every line; the lead's accept runs the check.
  **At the end `work/<name>/swaps.txt` holds exactly the lines that passed that gate** (2026-11-25: a run left a failing line in it and
  kept the passing list as `swaps_a.txt`; the lead's accept reads only `swaps.txt`). Give the lines in a fenced block of the report.
- **An address already in `tools/swaps.txt` is done** (2026-11-25: `grep -i ADDR tools/swaps.txt` before cutting a part; twin files
  `recon/twins/int/code/<Class>_<addr>.cpp` hold single functions of many classes). "text at X overlaps <Class>_<addr>.obj" means
  that, not a delinker fault: leave the function to the twin and say so.
- **Every function gets its rounds before the report** (2026-11-25: a 19 KB file came back with 9 of 14 functions as first drafts
  "not iterated"). If the file is too large for one run, work the functions in the order the lead gave (else smallest first), and
  list the ones you did not reach as NOT WORKED, apart from DIFF at the stop rule: the lead sends those to a fresh agent.
- **Report:** write the full report to `recon/notes/reports/<name>_<date>.md` (bounds and evidence, every function with address,
  guessed name and confidence, verdict, first difference; compiler notes; new function starts found; files written) and return
  at most 25 lines: the swaps lines, the gate line, counts (written / exact / functional / DIFF / not written), the blocker of the
  largest exact run that could not be swapped, and the path of the full report. Longer replies are cut off.
  **Every percentage names its tool** (2026-11-30: hercplugin3 reported "56%" from `funcdiff.py`, while `port_file.py` said 24.2%):
  write `24.2% (port_file.py)`, `56% (funcdiff.py)`, `100% (try_func.py -S, registers ignored)`. The figure the lead records is
  port_file.py's (bytes exact of the function); give it first, any other tool's figure after it with its name.
  **The full report has a section `Lab proposals`** (at most three, or `none`; 2026-11-25): behaviour of the running game that the
  code could not settle for you (what a value or state means, which branch the player meets). For each: the retail address and the
  string or branch, what you predict a game run shows, and what the answer would decide. The lead checks them and writes the
  requests (skill `starsiege-only` step 8a); you never write to the exchange.
  **End the report with a fenced `records` block** (the lead's `scripts/record_run.py NAME` writes the table rows from it; docstring has the
  full format): a key alone at column 0, its fields indented one per line (`  field: value`, whole value on the line, no empty values). Keys:
  `start` (addr, evidence), `blocker` (the blockers.csv headers), `class_run` (fields exactly: file, retail_range, runs, written, exact_swapped, exact_waiting, functional, diff, left, report; NOT `class`
  or `status`: three of five reports of 2026-11-27c guessed them and record_run refused; **exactly one is REQUIRED in every class-run report**: without it the queue keeps listing the class as not worked, as 15 of 16 reports did on 2026-11-26), `workaround` (kind, files, what,
  what_it_may_mean, evidence, resolution), `quirk` (text, files), `log` (session, text), `not_run` (range 0xLO-0xHI, name, why: when the brief's range turns out to be no class and no file of its own, e.g. the communal tail of another file; then no `class_run` record is needed), `header_request` (header, change, evidence: one record per change a recon/include header needs that you did not make; it goes into `tables/header_requests.csv` for the `headers` agent's batch; a HEADER REQUEST comment in the code alone is lost); a key may repeat; unknown key or missing field = error.
  Example: "```records" / "start:" / "  addr: 0x519fc0" / "  evidence: push ebx prologue after a 20 B pool; tickHighlight (guess 0.2)" / "```"

## Added after the 2026-11-20/21 session (seven class runs: Herc, Tank; what each agent had to find out again)
- **Copy before you write.** The brief's "Twin code" section lists functions a twin job already wrote. Sibling classes share code:
  Herc, Tank and Flyer have byte-identical or near-identical functions (inspectWrite, onSimMessageEvent, processQuery, getClass,
  read, write, setVehicleType, the recorded-controls and packet functions). Look for the sibling's swapped part
  (`ls recon/program/code/ | grep -i`), copy it and adapt the member offsets. A byte-identical twin makes port_file print
  `x2`/`x3`/UNPLACED: write the swaps line with the retail address by hand and say so in the report.
- **A vehicle class is three 1999 files, not one** (Tank and Herc both): A = constructors, sim events, tick, inspect, ending with
  a static ctor/dtor pair, the type descriptors and four inline virtuals; B = eye, camera, mount and shape nodes, starting with
  a copy of the Axis/Timer helper set; C = net state, pack/unpack, persist functions and the TaggedClass end block. A head or
  tail may own no data (cut anywhere) or all of the file's literals (then only the whole end part goes in).
- **One name per address (2026-11-22):** before you report a part, run `.venv/bin/python -I scripts/name_conflicts.py --objs work/<name>
  --list work/<name>/swaps.txt` (and `--new OBJ ADDR` for a part you have not swapped yet). An UNRESOLVED-AFTER-SWAP line means a
  swapped caller reaches your function under another name: the relink will fail; report the caller and the name. The lead's accept
  routine runs the same check and does not merge such a part.
- **Real names across swapped files.** A call into a swapped file must use the real mangled name or ILINK32 reports an unresolved
  external (`Timer::getElapsed/reset`, `WeaponArray::getCount/aimAll`, `EulerF::makeMatrix`): `.venv/bin/python -I
  scripts/twin_calls.py 0xSTART SIZE` lists every call target of a range and whether it is swapped. Placeholder classes for such
  objects (a `StopWatch` for a Tribes `Timer`) block the swap later: use the Tribes class.
- **Default-argument literals come from headers** (`.dtb` grdBlock.h, `.dtf` grdFile.h, `.sae` simAction.h, in that order): a part
  that must reproduce them includes those headers before the class header (C38).
  A TAIL part (not the 1999 file's first part) needs NO light header for them any more: the delinker strips or blanks them where
  retail has none (quirk O3b, 2026-11-23; `O3b:` lines in prep.log). But a part's data must follow code order: a later part whose data
  lies before an earlier part's in retail (a file's initialisers precede its literal pool) cannot be a part (vehCust p4b/p8c).
- **Before a function goes to the stop rule, run the permuter once** (no tokens, minutes of compile):
  `.venv/bin/python -I scripts/cpp_permuter.py FILE "Class::func(" '@Class@func$' 0xADDR`. It counts as one of the two rounds. It
  finds condition shapes, branch order, chains and declaration order; it does not move register-only differences (`-S` 100%):
  for those try, inside the two rounds, what did move such cases here (corrected 2026-12-06; this line said "functional at once"): the C25 spill model and
  C137 (change the blocks BEFORE the differing one; `grep -n 'C25 \|C137' docs/BORLAND_QUIRKS.md`), and the signature (return type, parameter and
  callee widths: C46, C50, C139). Then record `functional` and go on.
- **The shared private header** (`herc_p.h`, `tank_p.h`: swapped parts of earlier runs include it): extend it, never move a
  member; check with `scripts/class_layout.py`; list every change in the report. Do not edit another run's draft file beyond
  what keeps it compiling, and list that too.
- **No `.cpp` outside `recon/<lib>/code/`** and no stray files in `recon/program/`: saved variants are `.txt` under
  `recon/program/tools_<name>/`. The report file `recon/notes/reports/<name>_<date>.md` is required.
- The lead accepts with `scripts/accept_run.py <name>`: it compares every function of every added part with retail at the swaps
  address. Give each part's line exactly as it must go into `tools/swaps.txt`.


- Never wait for a background job with `until ! pgrep -f "PATTERN"`: `pgrep -f` matches the waiting shell's own command line, so the loop never ends (a scanx loop ran 1 h 47 min after its permuter had finished, 2026-11-23). Run the job in the foreground with a timeout instead (next line).
- Never end a turn "waiting for" a background job (permuter, build): an idle agent is not reliably woken when it ends (ircview,
  2026-11-23: idle 40 min after its permuter had finished, until the lead messaged it). Run `cpp_permuter.py` in the foreground with a
  timeout (`timeout 900 ...`), read its result, and go on.
- **C30 bars constructors only (2026-11-25, weapdisp):** an exact non-constructor function of a class whose ctor waits still goes in as its own
  partial file (the lead swapped weapdisp's onAdd that way). "Nothing swappable without the whole class" is wrong unless every exact function is a ctor.

**Budget (2026-11-28):** your context is read again on every request. One deliverable per brief. After each passed check run
`python3 -I scripts/session_review.py --agents` (your line is the one with your description): at about 50 requests or 120k of
context, commit what passes, report what is open and stop, even if the brief is not finished. The lead starts a second brief.
A header change is checked with `.venv/bin/python -I scripts/header_change.py HEADER` (includers built before and after) instead
of a hand-written loop.
