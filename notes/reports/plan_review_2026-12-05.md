# Plan review, 2026-12-05 (173rd; run wf_10244493-18d)

Owner's question: "Review our plans. The workflow seems to be changing, just want to make sure we're doing it right." Later the
same session: "I like having multiple agents when appropriate, but I don't always know when thst is the case".

Method: five read-only reviewers (rules, yield, order of work, the 2026-12-02 decisions, run mechanics), each followed by an agent
told to refute its findings. 10 agents, all on Fable 5.2 (inherited: the script named no model, the same omission the review
found in earlier runs), 1,376,543 tokens, 8,609k cost units, 24 minutes. 38 findings: 6 confirmed, 31 partly (figures corrected
below), 1 refuted. Full returns: the run's `journal.jsonl` under
`~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/79010606-bd2f-4a1d-867b-6db595b778bc/subagents/workflows/wf_10244493-18d/`.
The lead re-checked by hand: the three listings below, `swarm_cost.py` line 66, two of the owner's quotes, `git ls-remote`.

## Verdict
The work is right; the written plan and the cost record did not follow the change of 2026-12-03.
- Result: 65.275% (148th) -> 71.371% (172nd), +169,096 B, 1143 -> 1304 swaps lines, every step gated by the relink.
- Nothing went into the relink on an agent's word (152nd: 31 PASS lines claimed, 27 in; 161st: 15 claimed, 4 refused).
- One folder per agent since the 150th; a log heading for each of the 147th-172nd (26 of 26); the handoff skill loaded in 7 of the
  last 8 contexts; "stop adding" kept (9 scripts and 1 tool added, no doc or skill; 22 scripts and 2 docs in the equal span before).

## What is off
1. **The agent rule is written in at least eight places in two forms that exclude each other.** `CLAUDE.md` (ONE agent at a time,
   no swarm; waves paused 2026-12-02), `RULES_HISTORY` (no entry after 2026-12-02), STATUS line 3 (opt-in stands), STATUS Next 3
   (waves paused), STATUS "Decisions in force" (opted in 2026-11-24), `WORK_PACKAGES` 1.7(e) (only on his words in the same
   session; a STATUS opt-in is no basis; the lead's note of 2026-11-24), parallel-run skill line 7, memory
   `cheapest-agents-repetitive`. The owner asked for many-agent or concurrent work on at least eight occasions from 2026-12-02
   23:24 local (the log dates it 12-03: UTC date, local time): the first as a 30-minute use of an allowance about to run out, then
   "Lets do more swarm style runs" (12-03 13:52), "Dont be afraid to do awave" (12-03 22:47, in no repo file), "Swarm" (12-04
   02:15). He never said "standing"; "opt-in stands" is the lead's wording. 10 runs of the 164th-172nd started on "Continue" alone.
2. **The cost table cannot say when agents pay.** All 171 rows of `tables/swarm_runs.csv` dated 2026-12-03 or later read
   bytes_in 0 (gates: 151 failed, 19 none, 1 passed). For 165 of them that is a schema artefact: `swarm_cost.py` read `swaps_lines`
   and `gate`, keys the ad-hoc scripts do not return, and wrote "failed" for a missing gate. 42 of the zeros are demonstrably
   false (107,380 B gross, 64,996 B of it guiPersTags.cpp). 11 workflow runs (126 agents, 38.0M units, 7.24M tokens) have no rows,
   and about 116 single agents are outside the table by design. `session_trend.py`, the tool behind the 2026-12-02 decisions,
   does not see workflow folders (it prints 0 agents for 12-04).
3. **The Next list points at 2.6% of what is left.** Of 780,800 unstarted bytes, 697,292 B (89.3%) lie inside the ranges of 224
   class runs already recorded; no Next item owns that as a whole and no method, gate or stop rule for a second pass is written.
   Next 3 ("the main line") points at the queue: 20,448 B. Largest ranges with code left: Vehicle+VehicleCollisionImage 59,796;
   ESBasePlugin 48,532; HUD meter group 43,860; DatPlugin 34,092; Flyer 31,560; Tank 25,316; HercPlugin 23,548; Herc float file
   22,332; HUD base group 20,636; Projectile 18,236 (327,908 B). 155 functions of 1 KB or more hold 422,316 B.
   The order followed in the 163rd-172nd was the "Skill to load" line; ids 1b, 2a, 4b are sub-letters again; six of eleven ids have
   no row in `WORK_PACKAGES` section 3. DatPlugin::consoleCallback (32,680 B, draft 74.6%) is in no Next item.
4. **Stale records.** `blockers.csv`: SaveGame claims 7,591 B waiting (832 B unstarted are left), PlayerManager 15,893 B (1,934 B
   in the second tier); loadSlotFile has had six rounds, the field says 4. `class_runs.csv` stops at the 164th (guiPersTags still
   "exact_swapped 0", no Weapon row). `second_tier.csv` has no row for simGuiFancyList (parked, 43 of 50 exact).
   `WORK_PACKAGES` section 2 and 3: "Nothing is pushed", "nothing moves them", the E1b stop rule, "STATUS Next 1". "Never push" is
   still in the handoff skill (lines 34, 42), `WORK_PACKAGES` 1.5, `HANDOFF_MATCHING` 24 and 193, `COLLABORATION` 119.
   STATUS: 8,994 B against target 6,500 and limit 9,000; never at target since the plain form.
5. **150k line:** 19 of 36 contexts passed it, 680 of 3,015 lead requests were sent above it; three of the last four stayed under.
6. **Three listings of retail code are on the public `recon` branch** (address and mnemonic per line, no bytes; added by agents
   2026-12-03, commit 8dbebbd): `program/tools_aiman13/b700.dis` (743 lines from 0x42b700), `program/tools_we_vcc/cvs.txt` (528,
   from 0x4f0184), `program/tools_aiman12/a890.txt` (445, from 0x42a890). `CLAUDE.md` names "retail bytes" for the public
   repository and "disassembly" only for the older outside-run rule; `publish_scan.py` scans the main repository only. Also six
   tracked `.pyc` and three `.orig` files, about 110 agent tool folders (2.85 MB). The owner decides whether the listings stay.
7. **parallel-run skill:** loaded in 6 of the 18 contexts that launched a workflow; `starsiege-timebox` used by no run since
   2026-12-03, `starsiege-classruns` by one. Shapes in use: family sweep, header chain then matchers, giant switch as case
   batches (scripts in `recon/notes/batch150-161`), private-copy batches, probe-model-apply, spelling families of one stuck
   function (the last three have no saved script). Wave briefs cap at about 60-80 tool calls with no context line, against
   `CLAUDE.md`'s 50 requests or 120k. 13 Opus agents ran by inheritance (no model named); the 2026-11-27 pilot had rejected Opus.

## Does it pay (units = `session_review` cost units; three models mixed, no price ratio recorded; about +-30%)
| period | headline gained | agent units | lead units | B per 1,000 agent units |
|---|---|---|---|---|
| waves 11-27..12-01 (77th-145th) | 225,960 B | 98.4M in the table + 79.9M single | 110.3M | table 0.89 (1.14 on 11-27, 0.58 on 12-01); headline over all agent units 1.27 |
| pause 12-02 (146th-148th) | 14,540 B | 19.0M single | 16.4M | at most 0.77 |
| workflows 12-03..12-05 (149th-172nd) | 169,096 B | 135.8M on disk (97.7M in the table) + 22.0M single | 41.9M | at most 1.07; 0.68 without guiPersTags.cpp |

- Part-matcher waves since 12-03: 0.74 to 0.80 B per 1,000 agent units (single waves 0.17 to 1.04): the band of the waves that
  were paused (0.58, 1.14). The two measures differ: the old one is per-agent verified bytes with the agent's own gate inside its
  units; the new one is a headline step with the gate done by the lead.
- Paid best: whole files led by the lead (guiPersTags.cpp 65,001 B, 38% of the gain; 7 sessions), probe-model-apply (C25: two
  files whole, 4,383 B, 484k tokens), small spelling rounds on one function (172nd: 8 Sonnet agents, 814k units, three functions).
- Not banked: the two consoleCallbacks, 29.9M agent units, 0 of 79,276 B (they swap only whole; 0x4afd38 at 156 of 159 cases, each
  round moved it).
- The headline rose faster mostly because more was spent per day (about 100M units against 58M), and the lead's share of all
  units fell from 38% to 21%.
- Refuted: "Haiku verifiers have no pilot" (`.claude/agents/verifier.md`: 11 of 11, 2026-11-20, per-function claims). Their
  "catch" on case 165 was a false alarm; no tally of verifier verdicts is kept.

## Put to the owner (STATUS questions 6-8)
6. One agent rule in `CLAUDE.md` in place of the eight statements.
7. Next list rewritten to where the bytes are (the 697 KB in worked ranges, ranked; DatPlugin consoleCallback back in; ids 1..N).
8. The three listings on the public branch: keep or remove.

## Repairs under existing rules (handoff step 2; `WORK_PACKAGES` 4a line of the 173rd)
- Done 173rd: `swarm_cost.py` writes an empty gate and empty bytes when the result has no such key (was "failed" and 0).
- Open: blank the 165 artefact cells; rows for the 11 runs without any (journals all exist: wf_fb6bb84c-a59, wf_b5299d7e-606,
  wf_bb950c4b-eeb, wf_13cc1dad-d2e, wf_bb911680, wf_20cf2813-71a, wf_7b38f0ca-eaf, wf_58c0bd32-2fd, wf_fbf04a5d-7ec, wf_8e76894d-0fa,
  wf_13c001e3-f97), AFTER the fix; a run's yield = the accept commit's headline step over the run's units, one line in the log as
  the 152nd did (PROGRESS_LOG 6890); `--date` default local, not UTC; `session_trend.py` workflow glob; class_runs rows
  (guiPersTags, Weapon, consoleCallback 156 of 159), blockers rows (SaveGame and PlayerManager figures, loadSlotFile rounds 6,
  fireGroup, the three consoleCallback cases); PROGRESS_LOG 6753 date (2026-12-02 23:24 local); the "never push" lines.

## Not checked
The price ratio between models; the split of the pause day's bytes between agents and the lead; whether the simGuiFancyList
functions are still exact; per-run yield of the first swarm night (154 agents, no rows); whether the kit and review runs
(27 agents, 8.6M units, 0 B by design) were each asked for.
