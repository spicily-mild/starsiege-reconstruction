export const meta = {
  name: 'starsiege-matchers-153',
  description: '153rd: one sonnet matcher per file family on the NOT WORKED functions of the we_* reports, own work folder each, no relink checks',
  phases: [{ title: 'Matchers', detail: 'one sonnet matcher per family; exact functions as new parts with a preflight PASS', model: 'sonnet' }],
}
const REPORT = {
  type: 'object',
  properties: {
    swaps: { type: 'array', items: { type: 'string' }, description: 'swaps lines with PREFLIGHT PASS, exactly as they go into tools/swaps.txt' },
    new_files: { type: 'array', items: { type: 'string' }, description: 'every file created under recon/' },
    exact: { type: 'integer' }, functional: { type: 'integer' }, diff: { type: 'integer' }, not_worked: { type: 'integer' },
    requests: { type: 'array', items: { type: 'string' }, description: 'header changes, pins, renames, line replacements the lead must make' },
    report: { type: 'string', description: 'path of the report file' },
    summary: { type: 'string', description: 'at most 4 lines' },
  },
  required: ['swaps', 'report', 'summary'],
}
const root = '/home/olli/claude/transfer/linux_kit/starsiege'
function prompt(it) {
  const cap = it.cap || 60
  const head = `YOUR NAME (AGENT): ${it.name}. CAP: about ${cap} tool calls. Read ${root}/recon/notes/batch152/brief_common.txt, then ${root}/recon/notes/batch152/brief_area.txt, and follow them with the values below (this is the 153rd run; the briefs were written for the 152nd and hold). In every shell command: cd ${root} && export SS_WORK=work/${it.name} && ... NEVER run tools/check_state, tools/check_full or scripts/swap_bisect.py; edit no existing recon file. If a write into recon/ is refused by a hook (the lead's relink check is running), wait by doing work in work/${it.name} and try again later. `
  const naming = `PART NAMING (replaces brief_area item 6's _q rule): your part files are named PART followed by a number (PART1.cpp, PART2.cpp, ...), with PART exactly as given (where PART says "stem of the swapped part before it", that stem plus the suffix given); no other agent's stem starts with yours. `
  const body = `CLASS = ${it.cls}; RANGE = ${it.range}; OPEN = ${it.open}; GREP = ${it.grep}; PART = ${it.part}; PREV = ${it.prev}. `
  return head + naming + body + (it.note ? `Note: ${it.note}. ` : '') +
    `Your final answer is the structured result: the PASS swaps lines, every new file, the counts, the requests to the lead and the report path.`
}
phase('Matchers')
const items = args.items
log(`${items.length} matchers queued`)
const results = await parallel(items.map((it) => () =>
  agent(prompt(it), { label: it.name, phase: 'Matchers', schema: REPORT, agentType: 'matcher', model: 'sonnet' })
    .then(r => ({ name: it.name, result: r }))
))
const done = results.filter(Boolean)
log(`${done.length} of ${items.length} returned; ${done.reduce((n, r) => n + ((r.result && r.result.swaps) ? r.result.swaps.length : 0), 0)} PASS lines`)
return done
