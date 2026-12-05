export const meta = {
  name: 'starsiege-open-ranges-survey',
  description: 'Read-only survey of the 26 largest open ranges (what is unwritten, stuck or exact-waiting) for the Next list rewrite, plus the run-records repair',
  phases: [
    { title: 'Survey', detail: 'one Sonnet surveyor per range group: per-function state measured with strict try_func, next units', model: 'sonnet' },
    { title: 'Records', detail: 'swarm_runs.csv repair, then yield per run; class_runs and blockers rows', model: 'sonnet' },
  ],
}

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const DATE = '2026-12-05'

const ITEMS = [
  { tag: 'veh_a', title: 'Vehicle file, first half', windows: ['0x466f1c 0x470894'],
    hints: 'class_runs.csv rows "Vehicle file A head" (veh10), vehicle_p1.cpp (vehaleft), vehicle_qb; blockers.csv: several functions differ only in how this->manager is reloaded ("vehicle manager reloads"). Vehicle classes are three 1999 files each (skill starsiege-only says how).' },
  { tag: 'veh_b', title: 'Vehicle file, second half and the Vehicle AI members', windows: ['0x470894 0x481f34'],
    hints: 'class_runs.csv rows "Vehicle file A tail" (veh4), vehicle_qb (draft only), vehicle_p2i/p2j/p2k (AI members at their stop rule, reports vehai1-3), "navm renames in vehicle_m5" (lead_after_wave2_2026-11-22.md item 5).' },
  { tag: 'hudm_a', title: 'HUD meter group, first half', windows: ['0x513e70 0x51c474'],
    hints: 'tu label class:SimGui::HudMtrCtrl+HudMtrRadar+HudMtrShields+HudMtrAimReticle+... ; 183 of 286 functions of the group are matched; recon files simGuiHud*.cpp / hudMtr*.cpp.' },
  { tag: 'hudm_b', title: 'HUD meter group, second half (with IntDamage, ChatRecieve, SelectPopUp, Timer, Command)', windows: ['0x51c474 0x526c9c'],
    hints: 'same group as hudm_a; simGuiHudChat.cpp draft (addLine 0x524ef8 is REGISTERS-ONLY); 0x526b28-0x526c9c is a communal end block (tables/not_class_runs.csv), not class code.' },
  { tag: 'flyer', title: 'Flyer', windows: ['0x43705c 0x442998'],
    hints: 'class_runs.csv rows Flyer (flyer 2026-11-26), we_flyer_b; setVehicleType 0x4421d4 (70%, its id tables); Tank is the twin file (A/B/C split): say which unwritten Flyer functions have a matched Tank twin.' },
  { tag: 'tank', title: 'Tank', windows: ['0x42dafc 0x43705c'],
    hints: 'class_runs.csv rows tank_p1/p2 leftovers (tankleft), tank_q1, tank_ra; private header tank_p.h; Flyer and Herc are sibling files.' },
  { tag: 'hercf', title: 'Herc float file (queue label "not ESPluginInstance; blocked")', windows: ['0x49a8f4 0x4a1624'], only: 'rows whose tu label is class:ESPluginInstance or a WeaponArrayMountEvent label',
    hints: 'the queue calls this file blocked: find out what the block is (class_queue.py RELABEL comment, blockers.csv, WORK_PACKAGES 4a) and whether it still holds.' },
  { tag: 'herc', title: 'Herc and Turret', windows: ['0x49a8f4 0x4a4730', '0x442d7c 0x4474e8'], only: 'in the first window only rows whose tu label is class:Herc (the ESPluginInstance rows belong to another surveyor); in the second window everything',
    hints: 'private header herc_p.h; Turret+HercPlugin label 12,164 B; 0x4474e8-0x4477f8 is a communal tail (not_class_runs.csv).' },
  { tag: 'hudb', title: 'HUD base group (HudBaseCtrl, HudSimpleText, HudMapView)', windows: ['0x50c378 0x513e70'],
    hints: 'simGuiHudBase_vc1.cpp is parked (static bool mapCheat placed as BSS); 61 functions of the group matched.' },
  { tag: 'proj', title: 'Projectile', windows: ['0x448810 0x44f2fc'],
    hints: 'many small partial files projectile_*.cpp are swapped; the drafts projectile.cpp, projectile_q1/q4, _ud*, _ve1, _vf2, _w*, _z1 are not: say what each still holds. Layout item open in projectile_p.h (hdr1b2_2026-12-04.md).' },
  { tag: 'dat', title: 'DatPlugin and the vehicle definition classes', windows: ['0x41092c 0x4191fc'],
    hints: 'DatPlugin::consoleCallback is one function of 32,680 B with a draft at about 74.6% and stands in no item of the order of work: find the draft, its reports and its score script, run the score ONCE (switch_cases.py --all or the tools_*/score.sh beside it) and give exact cases / total cases and what the open cases share. STATUS cheap item: "DatPlugin/ESBasePlugin switch_cases.py --frame --regs".' },
  { tag: 'hercplug', title: 'HercPlugin', windows: ['0x4a5268 0x4a9c2c'],
    hints: 'two functions hold 23,548 B (largest 15,432 B); next_targets lists hercPlugin_p3 with 14,808 B to fix; 0x4a8fb4-0x4a95e4 is type-descriptor data (not_class_runs.csv). For a giant switch run its score once and give exact cases / total.' },
  { tag: 'debrief', title: 'DebriefDelegate', windows: ['0x542000 0x546e24'], only: 'rows whose tu label names DebriefDelegate',
    hints: 'one function of 14,764 B at 0x543478 or near it; 16 functions of the class are matched. Say whether a draft exists, its strict figure and what kind of function it is (a switch? a long init?).' },
  { tag: 'ai_nav', title: 'AI pilot maneuver file (was labelled Redbook) and Navigation', windows: ['0x426ca4 0x42d904', '0x484464 0x488184'],
    hints: 'reports aiman*, tools_aiman12/13 (run tools); Navigator::sub_42a0f4 third parameter float (STATUS 1b); six functions over 1 KB in the maneuver file.' },
  { tag: 'deleg', title: 'Shell delegates: Recruit/Host, WaitRoom, ESCSDelegate', windows: ['0x530e6c 0x5353f8', '0x53bc08 0x53ea88', '0x45cecc 0x4609f0'],
    hints: 'parked: hostDelegate_z2.cpp (static qsort comparator, 100 B short), esCSDelegate_p2.cpp (@$xt$ descriptors), joinDelegate_x1; a delegate file = [constructor][functions][helper set].' },
  { tag: 'vcust_weap', title: 'GuiVehCustController and the Weapon group', windows: ['0x4eeb04 0x4f26d0', '0x496204 0x49a8f4'], only: 'in the second window leave out rows whose tu label is class:ESPluginInstance',
    hints: 'Weapon: 172nd session swapped Weapon_p0/p1a/p1b; fireGroup 0x49557c (case order 2,0,1 = 76.1%, registers open, c137_fgrp); tools_we_vcc is the GuiVehCust run tool folder.' },
  { tag: 'shape_cam', title: 'StaticShape, SimCameraEasy, SimCameraOrbit, Damage', windows: ['0x45082c 0x4576e4', '0x4089ac 0x40b5d0', '0x404988 0x4070d0', '0x4625e8 0x464958'],
    hints: 'parked: simCameraOrbit_p9.cpp (456 B of communals laid out early, trap 18), simCameraOrbit_um1.cpp (dtor emits the vtable), esDamage_rk1/rk2; 0x40c0d0-0x40c6a0 and 0x464974-0x464c44 are communal tails (not_class_runs.csv).' },
  { tag: 'lists', title: 'GuiCompList and GuiFancyList', windows: ['0x4e83ac 0x4eac30', '0x4f7950 0x4fa900'], only: 'in the second window rows whose tu label names GuiFancyList or GuiFancyScrollList',
    hints: 'simGuiFancyList.cpp is a parked WHOLE file (43 of 50 functions exact at the last count; tables/second_tier.csv has no row for it; scripts/probes/source_check.py): measure it again and say which 7 are open and on what.' },
]

const SURVEY_SCHEMA = {
  type: 'object',
  required: ['tag', 'functions', 'next_units', 'summary', 'report_path', 'not_covered'],
  properties: {
    tag: { type: 'string' },
    summary: { type: 'string', description: 'at most 8 lines: what the range holds, in plain words' },
    functions: {
      type: 'array',
      items: {
        type: 'object',
        required: ['addr', 'size', 'state'],
        properties: {
          addr: { type: 'string', description: 'retail address, 0x...' },
          size: { type: 'number' },
          name: { type: 'string', description: 'our name (a guess unless verified) or empty' },
          state: { type: 'string', enum: ['unwritten', 'draft_diff', 'draft_same_shape', 'functional', 'draft_broken', 'not_code', 'not_checked'] },
          file: { type: 'string', description: 'recon path of the draft, or empty' },
          strict_pct: { type: 'number', description: 'strict try_func similarity, 100 for SAME-SHAPE; omit when unwritten' },
          lenient_pct: { type: 'number', description: 'try_func -S similarity when strict is a DIFF' },
          measured: { type: 'boolean', description: 'true = you ran try_func now; false = the figure is from a record' },
          diff_class: { type: 'string', enum: ['none', 'register', 'slot_frame', 'order', 'shape', 'calls_offsets', 'compile_error', 'unknown'] },
          rounds: { type: 'number', description: 'rounds of variants the records show for it, 0 if none' },
          note: { type: 'string', description: 'one line: why it is not in the relink, the blocker, a twin or Tribes lead, the record you read' },
        },
      },
    },
    next_units: {
      type: 'array',
      items: {
        type: 'object',
        required: ['what', 'bytes', 'kind', 'why'],
        properties: {
          what: { type: 'string' },
          addrs: { type: 'string' },
          bytes: { type: 'number' },
          kind: { type: 'string', enum: ['fresh_write', 'spelling_round', 'model_first', 'header_first', 'swap_ready', 'whole_only', 'toolchain', 'park'] },
          needs: { type: 'string', description: 'what must exist first (a header change, a layout, a model, a pin), or empty' },
          why: { type: 'string' },
        },
      },
    },
    stale_records: { type: 'array', items: { type: 'string' }, description: 'rows of class_runs.csv, blockers.csv, second_tier.csv, STATUS or a file head comment that your measurement contradicts: where, what it says, what is true' },
    not_covered: { type: 'string', description: 'what you did not look at and why; empty when everything was covered' },
    report_path: { type: 'string' },
    requests_used: { type: 'number' },
  },
}

function surveyPrompt(it) {
  return `You are ONE of 18 read-only surveyors of the Starsiege reconstruction. Repo root: ${ROOT} (run every command from there; the rules of CLAUDE.md are loaded for you). Today is ${DATE} (174th session).

ONE deliverable: for the retail 1.000 code window(s) below, say for every function the status table still calls \`unstarted\` what our files and records REALLY hold for it now, and propose the next units of work. Nothing is reconstructed in this job: you write no C++ and fix nothing.

Why: of 780,800 unstarted bytes, 697,292 lie in ranges of class runs that were already worked, and the order of work is being rewritten to where those bytes are. It needs, per range: how much was never written (ordinary class-run work), how much has a draft that is stuck and on what, how much is exact but not in the relink and why. The recorded figures (tables/class_runs.csv, tables/blockers.csv, head comments) are partly stale: your measurement decides, the records explain.

Your item: ${it.title} (tag ${it.tag}).
Window(s), START END: ${it.windows.join(' ; ')}.${it.only ? `\nOf these take ${it.only}.` : ''}
Leads (check them, they may be stale): ${it.hints}

Steps
0. \`export SS_WORK=work/sv_${it.tag}; mkdir -p $SS_WORK\` in every Bash call that compiles (try_func then keeps its objects in $SS_WORK/tf; without it agents collide). Load no skill; do not read whole docs. Long output goes to a file under $SS_WORK, you read the summary.
1. The function list, per window: \`python3 -I scripts/probes/open_functions.py --csv $SS_WORK/w.csv START END\` (columns addr,size,tu,name,state,files). Its \`state\` and \`files\` are a text scan that is often wrong both ways (gate 34 of 89): a hint where to look, never your answer. \`python3 -I scripts/range_state.py START END\` shows the swapped files around each hole and the Tribes files placed there.
2. The records, by grep only (never a whole table or log): the addresses and the file/class names in tables/class_runs.csv, tables/blockers.csv, tables/functional.csv, tables/second_tier.csv, tables/workarounds.csv, tools/swaps.txt (parked lines carry their reason); the reports those rows name under recon/notes/reports/ (only the parts on your functions); the head comments of the recon sources of the range (find them: \`grep -l -i 0xADDR recon/*/code/*.cpp recon/*/code/*.inc\`, and \`ls recon/program/code | grep -i BASE\`); docs/PROGRESS_LOG.md only by \`grep -n\` for an address or file name.
3. Measure. For every function that has a body in a recon file that is NOT an active line of tools/swaps.txt, run the strict check (no flag): \`.venv/bin/python -I scripts/try_func.py recon/<lib>/code/FILE.cpp SYMBOL-SUBSTRING 0xADDR\`. First line: SAME-SHAPE, DIFF <pct>, NO-SYMBOL or COMPILE-ERROR. On a DIFF run it once more with \`-S\` (lenient: REGISTERS-ONLY / SLOTS-ONLY / DIFF with both figures) to class the difference. BATCH this: one Bash call with a loop over 10-25 functions that keeps only the first line of each (\`| head -1\`), written to $SS_WORK/measure.log. Never judge by -S alone, and never copy a percentage from a record when you can measure it (set measured=false where you could not).
4. For a function with no body anywhere: state \`unwritten\`. If it is cheap to see, put a lead in \`note\`: a matched twin in a sibling file (Tank / Flyer / Herc are siblings; \`python3 -I scripts/sources.py NAME\`), a Tribes function of the same name, or "fresh". Do not research each one at length.
5. States: unwritten | draft_diff (give strict_pct, lenient_pct, diff_class) | draft_same_shape (strict SAME-SHAPE but not in the relink: say in note WHY, from the records or the file: literals or data in the object, mid-dword tail, communals, a neighbour missing, whole-file-only, a failed relink with its trap) | functional (row in tables/functional.csv) | draft_broken (does not compile now: first error in note) | not_code (type descriptors, data in _TEXT, a compiler end block: name the evidence) | not_checked (you ran out of budget: never fill a row you did not check).
6. Next units, at most 5, largest bytes first, each with its kind: fresh_write (never written, a matcher can write it now) | spelling_round (a draft within reach of variants) | model_first (needs a model of a compiler behaviour first, as C25 or C137 were) | header_first (one layout or header change unblocks several functions: name it) | swap_ready (exact, needs placement work only) | whole_only (counts only when a whole giant function or file is exact) | toolchain (a delinker or linker rule) | park (at its stop rule, no new idea: leave it). Say what each needs first and why you class it so. Bytes are retail bytes of the functions in the unit.
7. Report file: recon/notes/reports/survey_${it.tag}_${DATE}.md, plain markdown, about 60-140 lines: one table of the functions (addr | size | name | state | strict | -S | file | note), then the next units, then stale records, then what you did not cover. THE REPOSITORY IS PUBLIC: no disassembly listing, no instruction lines and no retail bytes in the report or in your answer (addresses, names, sizes, percentages and prose only).

Limits
- You edit nothing except files under $SS_WORK and your one report file. No change to recon sources, headers, tables, docs, tools/swaps.txt.
- Never run tools/check_state or tools/check_full; no git command that writes; no agents; no pgrep or sleep loops.
- Stop and answer at about 50 requests or 120k of context, whichever comes first. A list of addresses you did not reach (state not_checked, and named in not_covered) is a valid result; a guessed row is not.
- Report figures exactly as the tools print them.

Your answer is the structured result (every unstarted function of your item as one row). It is read by a program and re-checked with the tools.`
}

const REPAIR1_SCHEMA = {
  type: 'object',
  required: ['rows_before', 'rows_after', 'cells_blanked', 'rows_added', 'runs_added', 'checks', 'files_changed', 'open'],
  properties: {
    rows_before: { type: 'number' }, rows_after: { type: 'number' },
    cells_blanked: { type: 'number', description: 'rows whose claim cells were blanked as schema artefacts' },
    rows_added: { type: 'number' },
    runs_added: { type: 'array', items: { type: 'string' } },
    runs_skipped: { type: 'array', items: { type: 'string' }, description: 'run id and reason' },
    checks: { type: 'array', items: { type: 'string' }, description: 'each check you ran with the exact line it printed' },
    files_changed: { type: 'array', items: { type: 'string' } },
    open: { type: 'string', description: 'what is left undone and why; empty when nothing' },
  },
}

const REPAIR1 = `You repair the cost record of the Starsiege reconstruction's multi-agent runs. Repo root: ${ROOT} (run everything from there; CLAUDE.md is loaded). Today is ${DATE} (174th session). ONE deliverable: tables/swarm_runs.csv is right for every workflow run from 2026-12-03 on, and the two tools that feed the cost question read those runs correctly.

Read first: recon/notes/reports/plan_review_2026-12-05.md, sections "What is off" item 2 and "Repairs under existing rules"; the docstring of scripts/swarm_cost.py.

Facts
- Run folders: ~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/<session id>/subagents/workflows/<run id>/ (journal.jsonl, agent-*.jsonl, *.meta.json).
- All 171 rows of the table dated 2026-12-03 or later read bytes_in 0 (gate: 151 failed, 19 none, 1 passed). For about 165 of them that is an artefact: the tool read the result keys \`swaps_lines\` and \`gate\`, which the ad-hoc scripts of those runs do not return, and wrote "failed" and 0. The tool was fixed in the 173rd (an empty gate and empty bytes_in/lines_in when the result has no such key); the rows written before the fix were not.
- 11 runs have no rows at all: wf_fb6bb84c-a59, wf_b5299d7e-606, wf_bb950c4b-eeb, wf_13cc1dad-d2e, wf_bb911680, wf_20cf2813-71a, wf_7b38f0ca-eaf, wf_58c0bd32-2fd, wf_fbf04a5d-7ec, wf_8e76894d-0fa, wf_13c001e3-f97 (their journals exist; find the folders with \`ls -d\` over the session folders).
- \`--date\` defaults to the UTC date of the first agent's first record; the machine is at -0500 and the log uses local dates.
- scripts/session_trend.py (the tool behind the owner's decisions of 2026-12-02) does not see workflow folders: it prints 0 agents for 2026-12-04.
- SKIP every run folder under session 687efc87-7cc8-4155-8e15-e665078add4a: that is the run you are part of, still writing.

Do, in this order
1. scripts/swarm_cost.py: the default date becomes the LOCAL date of the first agent's first record; \`--date\` still overrides. Say so in the docstring (one line, with today's date).
2. For every run id that has rows dated 2026-12-03 or later: run the fixed tool with --dry on its folder and compare with the table's rows. Where the run's results carry no \`gate\` / \`swaps_lines\` key, blank the cells the old tool invented (gate, lines_in, bytes_in; and exact / bytes_in_parts where they are invented zeros, not the agent's claim). Leave rows alone whose journal has the keys. Token, request and unit cells are NOT changed unless the fixed tool prints a different figure; then say which and why. Correct a row's date to the local date where the UTC default had moved it a day.
3. Add the rows of the 11 runs with the fixed tool (no --dry), dates local.
4. scripts/session_trend.py: make it count the agents of workflow folders (subagents/workflows/*/agent-*.jsonl) beside the single agents; smallest change that does it. Check: its line for 2026-12-04 now shows a number of agents that you can reconcile with the table's rows of that date (say both figures; a difference must be explained, not hidden).
5. Checks to print and return verbatim: rows before and after; rows dated >= 2026-12-03 with gate "failed" before and after; \`python3 -I scripts/swarm_cost.py <folder of wf_5c2bf810-f9a> --dry\` still fills that run's rows (a run that has both keys); the table still parses as CSV with the same header; \`git diff --stat\`.

Limits: you edit only scripts/swarm_cost.py, scripts/session_trend.py and tables/swarm_runs.csv. No commit, no check_state, no agents. A tool change gets two rounds at most: if a check still fails after the second, keep the measurement and report it in \`open\`. Stop and report at about 50 requests or 120k of context. Report figures exactly.`

const YIELD_SCHEMA = {
  type: 'object',
  required: ['runs', 'by_kind', 'report_path', 'open'],
  properties: {
    runs: { type: 'array', items: { type: 'object', required: ['run_id', 'date', 'kind', 'agents', 'units_k'], properties: {
      run_id: { type: 'string' }, date: { type: 'string' }, session: { type: 'string' },
      kind: { type: 'string', description: 'part_wave | spelling_round | switch_batches | probe_model_apply | header_chain | review_or_kit | other' },
      agents: { type: 'number' }, models: { type: 'string' }, units_k: { type: 'number' },
      headline_bytes: { type: 'number', description: 'bytes the headline rose in the commit(s) that accepted this run; 0 when nothing went in; omit when it cannot be told apart from other work' },
      b_per_kunit: { type: 'number' }, evidence: { type: 'string' }, note: { type: 'string' } } } },
    by_kind: { type: 'array', items: { type: 'object', required: ['kind', 'runs', 'units_k'], properties: {
      kind: { type: 'string' }, runs: { type: 'number' }, agents: { type: 'number' }, units_k: { type: 'number' }, headline_bytes: { type: 'number' }, b_per_kunit: { type: 'number' }, note: { type: 'string' } } } },
    report_path: { type: 'string' },
    open: { type: 'string' },
  },
}

const YIELD = `You work out what each multi-agent run of the Starsiege reconstruction brought per cost unit. Repo root: ${ROOT} (CLAUDE.md is loaded). Today is ${DATE} (174th session). ONE deliverable: recon/notes/reports/run_yield_${DATE}.md, a table with one line per workflow run from 2026-12-03 on, and the same rows as your structured answer.

Why: the owner likes many agents "when appropriate" and cannot tell when that is; the new rule lets the lead pick the mode per task and report bytes per cost unit after each run. The table tables/swarm_runs.csv was repaired just before you started (rows of every run, units per agent); it cannot hold what a run brought, because since 2026-12-03 the lead's own gate, not the agent's, puts bytes in.

Method (plan review 2026-12-05, "Repairs"): a run's yield = the step of the headline figure ("BYTES matching: N of 2774280") in the commit(s) that accepted that run's work, over the sum of the run's units_k. The 152nd session's log entry did it once: \`grep -n "152nd" docs/PROGRESS_LOG.md\` and read that entry for the form.
- Units: sum units_k over the run's rows in tables/swarm_runs.csv (python3 -I filter; never print the table whole).
- The accept: docs/PROGRESS_LOG.md names run ids (\`grep -n "wf_" docs/PROGRESS_LOG.md | cut -c1-300\`), and \`git log --since=2026-12-02 --format='%h %ad %s' --date=iso-local | cut -c1-260\` gives the commits with their run ids. The headline before and after: \`git show COMMIT:docs/STATUS.md | grep "BYTES matching"\` and the same for its parent.
- When one commit accepted two runs, or the lead's own work went in with a run, do NOT split by guess: give the joint figure once, list the run ids together in \`note\`, and leave headline_bytes out for the single rows.
- Kind of run, from its script and log entry: part_wave (several matchers on parts of files), spelling_round (several spellings of ONE stuck function), switch_batches (a giant switch as case batches), probe_model_apply, header_chain (a headers agent then matchers), review_or_kit (0 B by design), other.
- Then one line per kind: runs, agents, units, bytes, B per 1,000 units. Units of different models do not compare 1:1 (a unit is a share of that model's price; Opus about twice Sonnet, parallel-run skill section 7): keep models in a column, do not convert.

Limits: you write only that report file (plain markdown, under 120 lines; no disassembly, no retail bytes: the repository is public). No other edit, no commit, no check_state, no agents. Stop and report at about 50 requests or 120k of context; runs you could not attribute are listed in \`open\`, never guessed. Report figures exactly.`

const REPAIR2_SCHEMA = {
  type: 'object',
  required: ['changes', 'checks', 'open'],
  properties: {
    changes: { type: 'array', items: { type: 'object', required: ['file', 'row', 'before', 'after', 'evidence'], properties: {
      file: { type: 'string' }, row: { type: 'string' }, before: { type: 'string' }, after: { type: 'string' }, evidence: { type: 'string', description: 'the tool line or log line that gives the new value' } } } },
    checks: { type: 'array', items: { type: 'string' } },
    open: { type: 'string' },
  },
}

const REPAIR2 = `You bring three stale record tables of the Starsiege reconstruction up to date. Repo root: ${ROOT} (CLAUDE.md is loaded). Today is ${DATE} (174th session). ONE deliverable: tables/class_runs.csv and tables/blockers.csv say what is true after the 172nd session for the rows listed below, each new figure taken from a tool or a log line that you name.

Read first: recon/notes/reports/plan_review_2026-12-05.md, "What is off" item 4 and "Repairs"; the header line and three sample rows of each table (\`head -4\`), so new rows have the form of the old ones. Query the tables with grep or a short python3 -I filter; never print them whole. docs/PROGRESS_LOG.md only by \`grep -n\` (the entries of the 165th to the 172nd: \`grep -n "^## 2026-12-0[345]" docs/PROGRESS_LOG.md | cut -c1-200\`).

Rows
1. class_runs.csv stops at the 164th. Add or correct the rows for what the 165th-172nd sessions did: guiPersTags.cpp (the row still says exact_swapped 0; the file went in whole, 65,001 B), the Weapon rows (Weapon_p0, Weapon_p1a, Weapon_p1b: 172nd; canFire, applyList, getList, trigger exact; fireGroup and loadSlotFile open), fearPlugin consoleCallback 0x4afd38 (156 of 159 cases exact in the real file, whole 86.7% strict, 171st), and every other file or run that those log entries name and the table lacks. Counts come from the log entry and \`python3 -I scripts/range_state.py START END\` (what is matching now), not from memory.
2. blockers.csv: the SaveGame row claims 7,591 B waiting (the review found 832 B unstarted left in its range) and the PlayerManager row 15,893 B (1,934 B in the second tier): measure both now (range_state.py on the file's range; tables/second_tier.csv) and correct them. SaveGame loadSlotFile: rounds_spent says 4, the log shows six: count them in the log and correct. Add rows that are missing: Weapon fireGroup 0x49557c (case order 2,0,1 = 76.1%, registers open; reports c137_fgrp), and the three open cases of the fearPlugin consoleCallback (frame +4 from case 33 with -4 at 18/19; case 61 register allocation; reports fearcc6, fearcc7_A/B/C). Do not delete a row: a resolved one is marked resolved with the session, as the table's other resolved rows are.
3. docs/PROGRESS_LOG.md line 6753 (find it by its text if the number moved): the entry is dated 2026-12-03 for words the owner wrote on 2026-12-02 at 23:24 local (the log took the UTC date). Add the local date and time in that line; change nothing else in the log.

Checks to return verbatim: both tables still parse as CSV with their header and the same column count in every row (a short python3 -I check); rows before and after per table; \`git diff --stat\`.

Limits: you edit only tables/class_runs.csv, tables/blockers.csv and that one log line. No tool changes, no commit, no check_state, no agents. A figure you cannot source stays as it is and goes into \`open\`. Stop and report at about 50 requests or 120k of context. Report figures exactly.`

phase('Survey')
const surveyThunks = ITEMS.map(it => () =>
  agent(surveyPrompt(it), { label: `survey:${it.tag}`, phase: 'Survey', model: 'sonnet', schema: SURVEY_SCHEMA })
    .then(r => (r ? { ...r, tag: it.tag, title: it.title, windows: it.windows } : null)))

const recordsThunk = async () => {
  const table = await agent(REPAIR1, { label: 'records:swarm_runs', phase: 'Records', model: 'sonnet', schema: REPAIR1_SCHEMA })
  const yld = table ? await agent(YIELD, { label: 'records:yield', phase: 'Records', model: 'sonnet', schema: YIELD_SCHEMA }) : null
  return { table, yld }
}
const rowsThunk = () => agent(REPAIR2, { label: 'records:class_runs+blockers', phase: 'Records', model: 'sonnet', schema: REPAIR2_SCHEMA })

const [surveys, records, rows] = await Promise.all([parallel(surveyThunks), recordsThunk().catch(() => null), rowsThunk().catch(() => null)])
const got = surveys.filter(Boolean)
log(`surveys returned: ${got.length} of ${ITEMS.length}; missing: ${ITEMS.filter((it, i) => !surveys[i]).map(it => it.tag).join(', ') || 'none'}`)
return { surveys: got, missing: ITEMS.filter((it, i) => !surveys[i]).map(it => it.tag), records, rows }
