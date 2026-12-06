# toolfix runtools 2026-12-06 (swarm_cost.py, unit_wave_args.py)
Gate: `python3 -I scripts/probes/runtools_gate.py` -> 15 checks ok, GATE PASSED (one round).

## Defects
- A1 (done): cause: bytes were credited only for swaps_lines whose PATH is active in tools/swaps.txt (swarm_cost.py, `inn`). Fix: (1) an agent
  line whose path is not active is credited when an active/verified file starts at the same text address (navmw14: recon/ts3/code moved to
  recon/program/code); (2) a function in the result's `functions[]` with a 100% after-verdict is credited with its match_status size when it is
  `matching` and inside a verified range (the 186th: part_move placements), unless the agent's own lines cover that file; (3) --placed FILE.cpp.
  Printed "placed by the lead". Wave 6: was 0.68, now 12,464 B / 12,924k = 0.96 (hand 12,462). 186th (wf_34300317-0ad): was 0.00, now 792 B /
  2,213k = 0.36 (344+264+184 = the hand +792). Command: `python3 -I scripts/swarm_cost.py <run folder> --dry`.
- A2 (done): a single agent-*.jsonl or a session folder (its subagents/agent-*.jsonl) is accepted; hercfw12 costed (166,460 tokens, 1,933k units).
- A3 (done): --total below the largest agent's tokens (or not a number) is refused with a message saying what --total is.
- B (done, with a premise finding): lib_problem() in scripts/probes/unit_wave_args.py (the tool is in probes/, no scripts/unit_wave_args.py exists)
  refuses a unit whose lib is not the folder of its existing file/draft, else not the lib of the swapped files in/next to its holes; `--check ARGS.json`.

## Findings
- The args file recon/notes/classruns_2026-12-05_w6_args.json says lib "program" for navmw14 (and wave_units has no lib key); only
  matrenderw14 has ts3. The slip happened at the launch (PROGRESS_LOG: "launched with lib ts3 by the lead's slip (the args file says program)"),
  so `--check` of the file refuses nothing (`.venv/bin/python -I scripts/probes/unit_wave_args.py --check recon/notes/classruns_2026-12-05_w6_args.json`).
  The gate reproduces the slip on a copy with lib ts3: refused, no other unit. Run --check on the args actually passed to Workflow.
- Of 20 journals present, 11 print other figures after A1 (all more credit); one (wf_67c83cd4-50c, no journal.jsonl) is now costed from its agents.
  Rows already in tables/swarm_runs.csv were not touched (--dry only).

## Left out
- Lead credit needs an address in the agent's result; a merged file is credited with its whole extent (dlgchat 1,624 B: check it by hand);
  later-session placement is credited too (no commit range read); `--placed` matches by file name in the unit's result only.
- unit_wave_args: no lib check when no swapped file lies near the range and no draft exists.

## Friction
- The brief names scripts/unit_wave_args.py; the file is scripts/probes/unit_wave_args.py (edited there).
- Other builders' edits show in git status (matcher.md, starsiege-classruns.js, ...): not mine.
