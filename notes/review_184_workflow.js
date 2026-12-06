export const meta = {
  name: 'review-184th-session',
  description: 'Three read-only Sonnet reviewers check the 184th session (delinker rule, records, figures)',
  phases: [{ title: 'Review', detail: 'one reviewer per dimension, read-only', model: 'sonnet' }],
}

const COMMON = `You are a second reader for ONE finished session (the "184th", 2026-12-05) of the Starsiege reconstruction project. Repo root: /home/olli/claude/transfer/linux_kit/starsiege (private C++ in recon/, its own git repo).
What the session did, in its own words: the entry "## 2026-12-05 (184th)" at the end of docs/PROGRESS_LOG.md. Its commits: main repo b1a86e1 and 28c1fd4 (parent e3e2075); recon repo 0ef0044 (\`git -C recon show 0ef0044\`).
In short: Tank::loadSoundAnimEvents 0x43080c was moved into recon/program/code/tank_p1e.cpp (swaps line \`430674 6b90d3\`); HudMtrIntDamage::onAdd 0x523b24 was swapped as recon/program/code/hudMtrCtrl_p1.cpp (\`523b24 6debc4 DATAEND=6debe4\`), its stand-in call copyStatusIds replaced by a cast call to Damage::collectMainIds; scripts/delink_retail.py got a rule KNOWN_AT (log line KNOWNAT-REFUSE); a move of Herc::loadSoundAnimEvents 0x49c2e0 failed in the relink and was reverted (row in tables/blockers.csv). The last full check passed AFTER these changes (work/check_full.log, work/m4/prep.log, work/m4/all.log are that passing run).

HARD RULES for you: READ-ONLY. Do not edit, create or delete anything outside your scratch folder work/rev184/KEY/ (make it). Do NOT run tools/check_state, tools/check_full, scripts/commit_both.py, scripts/status_update.py, scripts/part_move.py, scripts/accept_run.py, scripts/record_run.py, git commit/push/checkout/stash, or any tool that writes tracked files; if unsure whether a tool writes, read its docstring first, and run \`git status --short\` and \`git -C recon status --short\` at the end (both must be empty; say so). Never read big files whole (tables/*.csv, work/*.log): grep or filter them. Stop and report at about 35 requests.
Do not trust the session's claims: check each one you report on with a command, and quote the command and the deciding output lines as evidence. Report only what you checked. A finding is something wrong, missing, stale or unproven; also list what you checked and found right (one line each). Do not propose new features: only what this session left wrong or undone by the project's own rules.`

const DIMS = [
  {
    key: 'delinker',
    prompt: `${COMMON}

YOUR DIMENSION (KEY=delinker): the delinker rule added in main commit b1a86e1 to scripts/delink_retail.py (\`git show b1a86e1 -- scripts/delink_retail.py\`; read the function \`consistent\` inside prep_swap around line 205-225 and the KNOWN / KNOWN_AT / communal_pins code around lines 385-420).
Check, each with evidence:
1. Correctness of the code: the None ("several names") case, the single --swap case (KNOWN empty), and ORDER: tools/communal_pins.txt names are added to KNOWN after KNOWN_AT is built: are pinned addresses missing from KNOWN_AT, and does that matter (would a pin belong in it)?
2. The session's gate claim "the full prep refuses 27 matches, all in hudMtrCtrl_p1": count and group the KNOWNAT-REFUSE lines of work/m4/prep.log by object and candidate address (\`grep KNOWNAT work/m4/prep.log | awk ...\`). Is the count right for the PASSING run, are all of them hudMtrCtrl_p1, and is each refusal right (retail at the candidate address is not that communal: \`python3 -I scripts/retdis.py 0x523cec 0x523cf8\`)?
3. Can the rule refuse a CORRECT match? Think of one retail address legitimately known under two names (a stand-in name used by one caller and the real name by another; identical communals). Look in work/m4/prep.log / the KNOWN construction for how often an address has exactly one name while a communal elsewhere calls it under another. Report it as a limit with a measurement if you can make one cheaply, else as an unmeasured limit.
4. swap_preflight.py runs the object alone (KNOWN empty). Run \`python3 -I scripts/swap_preflight.py recon/program/code/hudMtrCtrl_p1.cpp 523b24 6debc4 DATAEND=6debe4\` (it writes only work/preflight/): does it still say FAIL for a line that is in the passing relink? Which routine tools would now stop or warn on that line (grep for swap_preflight in scripts/accept_run.py, scripts/part_move.py, scripts/session_start.py, scripts/swaps.py, tools/check_state)? Is that friction recorded in docs/WORK_PACKAGES.md section 4a (grep KNOWN_AT / KNOWNAT / hudMtrCtrl there)?
5. Does anything parse prep.log lines and could choke on or misread the new KNOWNAT-REFUSE line (grep "prep.log" scripts/*.py tools/*; look at relink_triage.py, swap_preflight.py)?
6. Documentation by the project's rule "Tools have a gate and a stop rule too ... the score goes in its docstring": is the rule with its gate written where the delinker's rules live (the docstring/comments of scripts/delink_retail.py, docs/HARNESS.md section on partial files and communals, docs/DELINK.md)? Quote what is there (grep KNOWN_AT docs/ scripts/) and name what is missing and where it belongs (file and section heading).`,
  },
  {
    key: 'records',
    prompt: `${COMMON}

YOUR DIMENSION (KEY=records): are the session's RECORDS complete and right by the project's own rules? Read .claude/skills/starsiege-only/SKILL.md step 8 and .claude/skills/handoff/SKILL.md (the session did NOT run the handoff skill: list each of its steps that is not done yet, with what exactly is missing), and the memory notes in /home/olli/.claude/projects/-home-olli-claude-transfer-linux-kit-starsiege/memory/ named keep-placeholder-names.md, record-workarounds.md, announce-tool-improvements.md, lists-say-what-they-leave-out.md.
Check, each with evidence (grep the tables, never read them whole):
1. tables/function_names_recon.csv: the rows for 0x43080c, 0x523b24, 0x49c2e0, 0x4622f8: do their status/notes columns still say draft / not exact / not in the relink for the two functions that are now swapped? What do other swapped functions' rows look like (the format to follow)?
2. tables/placeholder_names.csv: is there a row for the replaced stand-in \`copyStatusIds\` (now Damage::collectMainIds 0x4622f8) and for the stand-in struct \`HudStatusList\` / member \`statusList\` (+0x234 of the vehicle, which the session says is the vehicle's Damage)? Show the table's header and a nearby example row. Note recon/include/simGuiHud.h and recon/program/code/simGuiHudWd_vb.h still declare the stand-in.
3. tables/workarounds.csv: the cast \`((Damage *)&target->statusList)->collectMainIds((Vector<int> *)ids)\` in recon/program/code/hudMtrCtrl_p1.cpp is a workaround for a shared header that still has the stand-in: is there a row? Header and an example row. Where does this project record a header change request for the \`headers\` owner (grep -ril "change request" docs/ recon/notes | head; docs/STATUS.md Next item 4): is one recorded for simGuiHud.h?
4. recon/program/code/simGuiHud.cpp (the whole-file draft) still holds an older onAdd with copyStatusIds near line 546 and a head comment near line 10: do they say the function is exact and swapped in hudMtrCtrl_p1.cpp? Same for recon/program/code/tank_p1.cpp (head comment lines 15-30 still describe loadSoundAnimEvents as a draft?) and tank_p1e.cpp's head.
5. tables/blockers.csv: the new Herc row (\`grep -n 49c2e0 tables/blockers.csv\`): seven columns, CRLF line ends like the rest (\`file\`, \`od -c | tail\`), and is the row's causal claim marked as observed or as inferred? Any OTHER row or table that still lists the two placed functions as waiting (grep 43080c, 523b24, hudMtrCtrl_p1, "IntDamage onAdd" in tables/*.csv and docs/STATUS.md, docs/WORK_PACKAGES.md), e.g. tables/second_tier.csv, tables/functional.csv.
6. docs/STATUS.md: is every statement about this session right and are Next items 2 and 5 consistent with it (figures like "27,108 B in 113 functions" that the placements changed)? File size against its own limit in line 1.
7. Exchange (CLAUDE.md "Share freely"; docs/EXCHANGE_NOTES.md; handoff step 6a): which findings of this session would another project hold or use (the name finding copyStatusIds = Damage::collectMainIds; retail Tank loads "Herc.sae" at 0x6b90d3: is that already in a note or table: grep -n "Herc.sae" docs/EXCHANGE_NOTES.md tables/differences_1999.csv docs/*.md | head)? Say what a note would have to hold; do not write it.
8. docs/WORK_PACKAGES.md section 4a (friction lines): which friction of this session has no line there? Known candidates: swap_preflight.py runs an object alone and cannot see the new KNOWN_AT rule; a background check started with a trailing \`&\` was killed; part_move could not carry the three helpers sendConnectInfo needs into esCSDelegate_q1. Grep before you report.`,
  },
  {
    key: 'figures',
    prompt: `${COMMON}

YOUR DIMENSION (KEY=figures): the FIGURES. The session reported the headline "72.619% -> 72.626% (2,014,668 -> 2,014,860 B, +192 B)" and wrote "the status table counts less than the 691 B of the two functions: not looked into". The two placed functions are Tank::loadSoundAnimEvents at 0x43080c (text to 0x4308fa, 238 B; the function list is said to MISS this start) and HudMtrIntDamage::onAdd at 0x523b24 (453 B, to 0x523ce9).
Find out exactly why the headline rose by 192 B and not 691 B, with evidence:
1. \`git show b1a86e1 -- tables/match_status.csv tables/split_verified.csv\` (18 and 9 changed lines): which rows changed, from what to what, and which byte counts they carry. Which function row covers 0x43080c (is it counted inside a neighbour such as 0x430744 or whatever starts before it?) and 0x523b24?
2. How the headline is computed: read the docstrings and the counting code of scripts/status_update.py and whatever it calls for "status table: BYTES matching" (tools/ssdiff status? scripts/sync_status*.py?; \`grep -n "BYTES matching" scripts/*.py tools/*\`). Were some of the 691 B already counted as matching before this session (e.g. as second-tier, function-exact, or a twin row), or are some not counted now (a function start missing from the function list, a size that differs)? Give the arithmetic that yields +192.
3. The other figure lines in docs/STATUS.md (the block between figures:begin and figures:end) against the diff \`git diff e3e2075 28c1fd4 -- docs/STATUS.md\`: "from source: N files: X B", "functions: matching N", swaps counts: do they move consistently with two functions in (file count 1348 -> 1349, bytes +?) and is any line stale (dates, the tu_report line, the second tier line "recon files 89 functions, 23494 B")?
4. Second tier: are the two placed functions (and Herc 0x49c2e0, still out) listed in tables/second_tier.csv now (grep 43080c, 523b24, 49c2e0)? Which command refreshes the table and the figure line (read the docstring of scripts/second_tier.py; do NOT run it if it writes tracked files; say whether it does)? Does scripts/status_update.py refresh it?
5. Is the reported percentage right: recompute 2014860 / 2774280 and 2014668 / 2774280 to three decimals.
Report the exact sentence that should replace "not looked into" in docs/PROGRESS_LOG.md, backed by your evidence, or say what is still unexplained.`,
  },
]

const SCHEMA = {
  type: 'object',
  properties: {
    findings: {
      type: 'array',
      items: {
        type: 'object',
        properties: {
          title: { type: 'string' },
          severity: { type: 'string', enum: ['wrong', 'missing', 'stale', 'unproven', 'note'] },
          evidence: { type: 'string', description: 'the command(s) run and the deciding output lines, verbatim and short' },
          fix: { type: 'string', description: 'the smallest change that settles it: file, section, and the text or row' },
        },
        required: ['title', 'severity', 'evidence', 'fix'],
      },
    },
    checked_ok: { type: 'array', items: { type: 'string' } },
    git_clean: { type: 'string', description: 'output of the two git status --short commands at the end' },
    requests_used: { type: 'string' },
  },
  required: ['findings', 'checked_ok', 'git_clean'],
}

phase('Review')
const results = await parallel(DIMS.map(d => () =>
  agent(d.prompt.replace(/KEY\//g, d.key + '/'), { label: `review:${d.key}`, phase: 'Review', schema: SCHEMA, model: 'sonnet', agentType: 'verifier' })
    .then(r => ({ key: d.key, ...r }))
))
const ok = results.filter(Boolean)
if (ok.length < DIMS.length) log(`${DIMS.length - ok.length} reviewer(s) returned nothing: their dimension is NOT covered`)
return ok
