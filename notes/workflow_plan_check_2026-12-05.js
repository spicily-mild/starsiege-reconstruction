export const meta = {
  name: 'starsiege-plan-change-check',
  description: 'Three read-only checkers try to refute the written result: the agent rule everywhere, the Next list figures, the log and reports',
  phases: [
    { title: 'Check', detail: 'rule consistency, Next list against tools and tables, log and report figures', model: 'sonnet' },
  ],
}

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const MEM = '/home/olli/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/memory'

const SCHEMA = {
  type: 'object',
  required: ['findings', 'checked', 'not_checked'],
  properties: {
    findings: {
      type: 'array',
      items: {
        type: 'object',
        required: ['where', 'says', 'true', 'severity', 'fix'],
        properties: {
          where: { type: 'string', description: 'file:line' },
          says: { type: 'string', description: 'the text or figure as written (short quote)' },
          true: { type: 'string', description: 'what the source shows, with the command or file:line that shows it' },
          severity: { type: 'string', enum: ['wrong', 'contradiction', 'stale', 'unclear'] },
          fix: { type: 'string', description: 'the exact replacement text, as short as possible' },
        },
      },
    },
    checked: { type: 'array', items: { type: 'string' }, description: 'each claim you checked and found right, one short line with its source' },
    not_checked: { type: 'string' },
  },
}

const COMMON = `Repo root: ${ROOT} (run everything from there; CLAUDE.md is loaded). Today is 2026-12-05 (174th session). You are a read-only checker: you edit nothing, run no check_state, no git command that writes, no agents. Try to REFUTE what is written; a claim you could not check goes into not_checked, never into checked. A finding needs the source that shows it (a command and the line it printed, or file:line). Query big tables with grep or a short python3 -I filter; never print them whole. No disassembly and no retail bytes in your answer. Stop at about 40 requests or 100k of context.`

const RULES = `${COMMON}

ONE deliverable: every place that still contradicts the agent rule or the push rule as they stand since today.

The rules now (read them first): CLAUDE.md, the two bullets "Agents: the lead picks the mode per task" and "Cheapest model that works", and the bullet "The repository is public" (a listing of retail code is never pushed). The history and the owner's words: the last section of docs/RULES_HISTORY.md (2026-12-05).
What was replaced: "ONE agent at a time, no swarm"; "multi-agent runs only on the owner's opt-in" / "opted in" / "opt-in stands"; "class-run waves are paused"; "a multi-agent run starts only on the owner's words in the same session"; "never push" / "nothing is pushed" / "recon must stay private"; helper output with retail listings kept under recon/.

Search ALL of: CLAUDE.md, docs/*.md, .claude/skills/*/*.md, .claude/agents/*.md, .claude/workflows/*, ${MEM}/*.md, README*.md, recon/README* if present. Use several greps (agent, swarm, wave, opt-in, opted, paused, same session, inherit, push, private, listing, retdis, objdump, model:) and read around each hit.
Class each hit: a LIVE instruction that contradicts the rule (finding: contradiction), a live instruction that is merely out of date (finding: stale), or a dated record of what was true then (docs/PROGRESS_LOG.md entries, docs/RULES_HISTORY.md older sections, "kept for the record" text: NOT a finding). docs/HANDOFF.md says of itself that it is no longer kept current: report at most one finding for it.
Also check: (a) the two workflow files in .claude/workflows/ name a model on every agent() call, and say which do not; (b) .claude/agents/*.md: does any agent definition still tell an agent to keep disassembly or listings under recon/; (c) does any skill still say a run needs the owner's opt-in; (d) is the new rule text itself consistent between CLAUDE.md, docs/WORK_PACKAGES.md section 1.7, the parallel-run skill (top and section 8) and the two memory notes (agents-when-appropriate, cheapest-agents-repetitive).`

const NEXT = `${COMMON}

ONE deliverable: every figure and claim in the new order of work that the sources do not bear out.

What to check: docs/STATUS.md (whole file, it is under 9,000 bytes: the State line and the Next list items 1-12) and docs/WORK_PACKAGES.md section 3 (the table rows X1, S1, S4, S2, H1, S3, G1, N1, E1b, PK, B3, Z1 and the section "S2, S3, S4, G1, H1. The second pass over worked ranges").
Sources: recon/notes/reports/open_ranges_2026-12-05.csv (one row per surveyed function: survey,addr,size,name,state,strict_pct,lenient_pct,diff_class,measured,rounds,file,note,verified), recon/notes/reports/open_ranges_2026-12-05.md (per group table and the units by kind), the group reports recon/notes/reports/survey_<tag>_2026-12-05.md, tables/match_status.csv (status unstarted), python3 -I scripts/class_queue.py (the queue total), python3 -I scripts/work_coverage.py, python3 -I scripts/range_state.py START END, tables/blockers.csv, tables/second_tier.csv.
Check at least: (1) every total in STATUS against the CSV, recomputed by you (functions and bytes per state; the 58 drafts at 95% or more; the 14 that differ only in registers or slots; 60.2%; 311,044 B not surveyed; 110,544 B for the four giants and each giant's size and percentage); (2) every unit named in items 2-5 against the units table of the report and the group report it comes from (bytes, addresses, percentages; is a unit called "direct" really without a prerequisite in its report?); (3) every package id in brackets has a row in section 3 with a gate and a stop rule, and every skill named exists under .claude/skills/; (4) does an item of the old list (git show HEAD:docs/STATUS.md) name OPEN work that the new list dropped without saying where it went (for instance the navm renames, vehicle manager reloads, simGuiCombo_p5, the stand-in sweep, guiPersTags PADEXT, DatPlugin/ESBasePlugin switch_cases, L-007, R-050)? (5) STATUS size: wc -c under 9,000; (6) the first-wave units of item 3: do two of them share a class family or a private header (herc_p.h, tank_p.h, vehicle_p.h, flyer headers, hudBase_p.h)?`

const LOG = `${COMMON}

ONE deliverable: every figure in today's records that its source does not bear out.

What to check: the section "## 2026-12-05 (174th)" of docs/PROGRESS_LOG.md (find it: grep -n "174th" docs/PROGRESS_LOG.md; read only that section), the last section of docs/RULES_HISTORY.md (2026-12-05), note N-085 in docs/EXCHANGE_NOTES.md, the head of recon/notes/reports/open_ranges_2026-12-05.md (down to the per group table), and recon/notes/reports/run_yield_2026-12-05.md (the correction note at its top, the by-kind table).
Sources: tables/swarm_runs.csv now and at the last commit (git show HEAD:tables/swarm_runs.csv; rows, the gate column for dates from 2026-12-03, the runs wf_30e6c81f-bf8, wf_f1378624-5ed, wf_4830756e-30f, wf_1cd62ece-a81: agents, units_k, requests, tokens, model); tables/class_runs.csv and tables/blockers.csv against HEAD (git diff); python3 -I scripts/probes/listing_scan.py recon and git -C recon status --short (the 15 listings and 6 .pyc untracked from the index, recon/.gitignore); python3 -I scripts/range_state.py for the SaveGame, PlayerManager and guiPersTags ranges named in the log; recon/notes/reports/open_ranges_2026-12-05.csv (recompute every survey figure in the log: functions and bytes per state, 58 functions of 1 KB or more never written with their bytes, the three named functions and sizes, verified rows by the column verified); the yield report's rows against tables/swarm_runs.csv units (recompute three runs of your choice and the by-kind sums; the headline steps with git show COMMIT:docs/STATUS.md | grep "BYTES matching" and the parent); the docstring gates of scripts/probes/listing_scan.py, open_functions.py and survey_table.py against what the tools print now (run them: python3 -I scripts/probes/open_functions.py | tail -3; the survey_table usage is in its docstring, the journals are under ~/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/687efc87-7cc8-4155-8e15-e665078add4a/subagents/workflows/<run id>/journal.jsonl).
The owner's quoted words are not yours to check (they were verified against the transcripts in the last session). Check the arithmetic and the counts.`

phase('Check')
const [rules, next, logc] = await parallel([
  () => agent(RULES, { label: 'check:rules', phase: 'Check', model: 'sonnet', schema: SCHEMA }),
  () => agent(NEXT, { label: 'check:next-list', phase: 'Check', model: 'sonnet', schema: SCHEMA }),
  () => agent(LOG, { label: 'check:log-and-reports', phase: 'Check', model: 'sonnet', schema: SCHEMA }),
])
return { rules, next, log: logc }
