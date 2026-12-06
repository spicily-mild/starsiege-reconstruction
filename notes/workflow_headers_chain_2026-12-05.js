export const meta = {
  name: 'starsiege-headers-chain',
  description: 'Header chain (run H): headers agents one after the other, each with ONE brief of header requests, its own full check and a local recon commit; unlocks the first-draft units of waves 7 and 8',
  whenToUse: 'Between two waves, never while one runs (a header change invalidates the matchers\' objects). args: {date, briefs: [{tag, deliverable, unlocks, requests: [..]}], dry?: true}; the briefs of 2026-12-05: recon/notes/headers_chain_2026-12-05_args.json',
  phases: [
    { title: 'Headers', detail: 'one headers agent at a time (shared headers have one writer); the chain stops at the first brief whose check did not pass', model: 'sonnet' },
  ],
}
// Shape "header chain, then matchers" (skill parallel-run section 8). The lead re-runs tools/check_state --full after the chain
// (an agent's ALL CHECKS PASSED was once a log older than its edits, 179th), then updates tables/header_requests.csv and pushes.
const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const DATE = args.date
const BRIEFS = args.briefs || []
if (!DATE) throw new Error('args.date (YYYY-MM-DD) is missing')
if (!BRIEFS.length) throw new Error('args.briefs is empty: recon/notes/headers_chain_2026-12-05_args.json')
if (args.dry) return { dry: true, briefs: BRIEFS.map(b => `${b.tag}: ${b.requests.length} requests`) }

const SCHEMA = {
  type: 'object',
  required: ['tag', 'requests', 'gate', 'commit', 'summary'],
  properties: {
    tag: { type: 'string' },
    requests: {
      type: 'array',
      items: {
        type: 'object',
        required: ['request', 'state', 'evidence'],
        properties: {
          request: { type: 'string', description: 'the request as the brief words it (with its H-number when it has one)' },
          state: { type: 'string', enum: ['done', 'done (no change)', 'refused', 'open'] },
          header: { type: 'string' },
          change: { type: 'string', description: 'what stands in the header now (member, offset, slot, signature); names that are guesses marked GUESS' },
          evidence: { type: 'string', description: 'what sources.py showed and the retail evidence (an address, a vtable slot, an RTTI size); for refused or open: why' },
          objects_changed: { type: 'string', description: 'files whose objects changed in header_change.py (unswapped drafts only; a swapped file must not change), or none' },
        },
      },
    },
    gate: { type: 'string', description: 'the last line of YOUR tools/check_state --full run AFTER your last edit, with the time of the log' },
    commit: { type: 'string', description: 'the recon commit id of your change, or none' },
    for_the_lead: { type: 'array', items: { type: 'string' }, description: 'rows of tables/header_requests.csv to update, stand-ins that can now be removed and where, a follow-up request' },
    summary: { type: 'string', description: 'at most 6 lines' },
    requests_used: { type: 'number' },
  },
}

const prompt = (b, i) => `You are the headers agent of the Starsiege reconstruction (repo root ${ROOT}; your standing rules are your agent definition .claude/agents/headers.md; CLAUDE.md is loaded). Today is ${DATE}. No other agent runs: you are brief ${i + 1} of ${BRIEFS.length} of a chain, each brief starts after the one before it passed its check.

ONE deliverable: ${b.deliverable}
Why: ${b.unlocks}

Requests, in this order (each names its evidence; rows with an H-number stand in tables/header_requests.csv: \`grep -n "^H-0NN" tables/header_requests.csv\`):
${b.requests.map((r, n) => `${n + 1}. ${r}`).join('\n')}

How
- In every shell: cd ${ROOT} && export SS_WORK=work/hdr_${b.tag} && mkdir -p $SS_WORK. Long output to a file under $SS_WORK.
- Before each change: \`python3 -I scripts/sources.py WORD [WORD2]\` (recon/include and matched code, Tribes, the forks, the June 1999 debug build side by side); what it showed goes in the comment beside the declaration. A layout is decided from retail evidence (\`.venv/bin/python -I scripts/retdis.py ADDR END\`, \`scripts/class_layout.py\`, \`scripts/offset_pairs.py\`, the RTTI size), with the evidence in the comment. A guessed name is marked GUESS with a confidence; a replaced stand-in name stays as a was-comment (tables/placeholder_names.csv is the lead's).
- After each header: \`.venv/bin/python -I scripts/header_change.py HEADER > $SS_WORK/hc_N.log 2>&1\` and read its table: no object of a file in the relink may change. An unswapped draft whose object changes is reported, not repaired.
- A request that the evidence contradicts is refused with the reason; one that needs more than a declaration (a layout nobody decoded) is left open with what is missing. Never a layout change for a single function without retail evidence.
- At the end ONE gate: \`tools/check_state --full > $SS_WORK/check_full.log 2>&1\` in the foreground with timeout 600000 (never a waiting loop, never pgrep), then \`tail -3 $SS_WORK/check_full.log; ls -l --time-style=+%T $SS_WORK/check_full.log\`. It must print ALL CHECKS PASSED after your LAST edit. If it fails: \`python3 -I scripts/relink_triage.py\`, undo the change that caused it (report it as open), and run the gate once more.
- When the gate passed: commit recon locally, only the files you changed: \`git -C recon add <files> && git -C recon commit -m "run H ${b.tag}: <what>"\`. Never push, never commit the main repository, never edit tables/, docs/, tools/swaps.txt or a recon source that is not a header (a source that must follow a renamed member is the one exception: say which).
- THE REPOSITORY IS PUBLIC: no disassembly listing, instruction lines or retail bytes in a header comment or in your answer (addresses, offsets, sizes and prose only).
- Budget: stop and report at about 50 requests or 120k of context (\`python3 -I scripts/session_review.py --agents\`): commit what passes, leave the rest open.

Return the structured result: one entry per request, the gate line, the commit id.`

phase('Headers')
const out = []
for (let i = 0; i < BRIEFS.length; i++) {
  const b = BRIEFS[i]
  const r = await agent(prompt(b, i), { label: `headers:${b.tag}`, phase: 'Headers', agentType: 'headers', model: b.model || 'sonnet', schema: SCHEMA })
  if (!r) { log(`brief ${b.tag}: no result; the chain stops here (briefs not run: ${BRIEFS.slice(i + 1).map(x => x.tag).join(' ') || 'none'})`); out.push({ tag: b.tag, failed: true }); break }
  out.push({ ...r, tag: b.tag })
  const done = (r.requests || []).filter(x => x.state === 'done' || x.state === 'done (no change)').length
  log(`brief ${b.tag}: ${done} of ${(r.requests || []).length} requests done; gate: ${(r.gate || '').slice(0, 80)}`)
  if (!/ALL CHECKS PASSED/.test(r.gate || '')) { log(`brief ${b.tag}: its gate did not pass; the chain stops here (briefs not run: ${BRIEFS.slice(i + 1).map(x => x.tag).join(' ') || 'none'})`); break }
}
return out
