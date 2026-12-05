export const meta = {
  name: 'starsiege-timebox',
  description: 'Time-boxed parallel reconstruction: partial files and members of Starsiege-only files, and back-ports',
  whenToUse: 'The lead chose many agents by the test in CLAUDE.md "Agents" (independent items with their own gate), or the owner asked for a time-boxed run. args: {deadline: "HH:MM:SS", items: [...]}; see .claude/skills/parallel-run/SKILL.md',
  phases: [{ title: 'Partial files' }, { title: 'Members' }, { title: 'Back-ports' }],
}
// args.items: one object per agent, in priority order (the first 14 start at once on this 16-core machine, the rest queue):
//   {tag, kind: 'partial', what, range, list, base, lib, readFirst, facts, extra?, effort?}   a contiguous run of a Starsiege-only file, swappable
//   {tag, kind: 'member',  cls, block, sibling, list, base, lib, readFirst, facts?, effort?}  member functions checked per function (not swappable alone)
//   {tag, kind: 'backport', name, state, leads?, effort?}                                     a Tribes file to its retail 1.000 form
// tag: short, unique, letters/digits (it names the agent's work folder work/uc_<tag> and its files <base>_<tag>.cpp / <base>_w<tag>.cpp).
const D = args.deadline
const REPORT = {
  type: 'object',
  properties: {
    files: { type: 'array', items: { type: 'string' } },
    compiles: { type: 'boolean' },
    functions: { type: 'array', items: { type: 'object', properties: { addr: { type: 'string' }, name: { type: 'string' }, verdict: { type: 'string' }, note: { type: 'string' } }, required: ['addr', 'name', 'verdict'] } },
    swaps_lines: { type: 'array', items: { type: 'string' } },
    new_headers: { type: 'array', items: { type: 'string' } },
    differences: { type: 'array', items: { type: 'string' } },
    guesses: { type: 'array', items: { type: 'string' } },
    leads: { type: 'string' },
  },
  required: ['files', 'compiles', 'functions', 'leads'],
}
const common = (tag) => `You are one of several parallel workers in a TIME-BOXED run on the Starsiege reconstruction project. Repo root: /home/olli/claude/transfer/linux_kit/starsiege (CLAUDE.md rules apply; everything is a reconstruction, never "recovered source").
HARD DEADLINE: ${D} local time. Check the clock with: date +%T  (every few steps). At the deadline stop where you are, make sure your file compiles (or say it does not) and return your report at once. The run is killed about a minute later.
Do NOT read docs/STATUS.md or docs/WORK_PACKAGES.md: this brief is your whole task. Read only what it names. Work in small steps: one function, build, compare, fix; keep the file compiling.

RULES OF THIS RUN
- Start every shell command with: cd /home/olli/claude/transfer/linux_kit/starsiege && export SS_WORK=work/uc_${tag} &&
  (your own object folder; your objects are work/uc_${tag}/<file>.obj)
- Create or edit ONLY the files this brief assigns to you. Never touch tools/swaps.txt, docs/, tables/, existing files in recon/include, or other recon files. Never run tools/check_state, port_file.py --apply, git commit/checkout/stash/reset/clean, or anything from data/.
- Notes file: after each function reaches its goal, append one line "0xADDR | symbol name | VERDICT" to work/uc/${tag}.txt (mkdir -p work/uc). If you are cut off, that file is your report.
- Return as soon as your goal is reached; do not wait for the deadline. If you finish early and the brief names follow-up work, take it.

TOOLS (from the repo root)
- Build and report per function (3 s):  .venv/bin/python -I scripts/port_file.py <path/to/file.cpp> --all 2>&1 | grep -v "0 of 0 data" | tail -45
  Verdicts are EXACT / CALLS / DIFF / UNPLACED; when the object's code occurs whole in retail it prints "WHOLE <name> _TEXT <addr>"; "_TEXT xN" means the bytes occur N times in retail (fine when this brief gives the address).
- One function against retail at an address:  .venv/bin/python -I scripts/funcdiff.py work/uc_${tag}/<file>.obj "<symbol substring>" 0xADDR SIZE   (-S ignores register and stack-slot choice: structural differences only; --slots prints the stack-slot table). A hunk whose only difference is an absolute address or fixup operand (the compiled side shows 0) is a relocation, not a difference.
- Retail disassembly:  .venv/bin/python -I scripts/retdis.py 0xADDR NBYTES     Decompilation:  python3 -I scripts/gfn.py data/ghidra_export_retail 0xADDR
- Retail data/strings:  .venv/bin/python -I scripts/retdata.py 0xADDR [NBYTES] [--strings]     Strings and callees of each function in a range:  .venv/bin/python -I scripts/blockmap.py 0xSTART 0xEND     References to an address:  .venv/bin/python -I scripts/xref.py 0xADDR
- Functions of an object:  .venv/bin/python -I scripts/objdis.py work/uc_${tag}/<file>.obj     Its data:  .venv/bin/python -I scripts/obj_data.py work/uc_${tag}/<file>.obj
- Tribes source (reference for developer intent and style): tribes/ . The 1999 game scripts: data/extract/pick_nov13/data1_files/scripts/*.cs and .../multiplayer/*.cs (grep them for a function's strings; they are data).

BORLAND 5.02 FACTS (retail 1.000)
- Register convention: this in eax, then edx, ecx; further arguments are pushed LEFT TO RIGHT, so the LAST argument is at [ebp+8]; "ret N" drops N bytes of stack arguments.
- Functions are emitted in source order, each padded to 4 bytes.
- strcmp is compiled inline; stricmp is a call (retail 0x671af8). operator new 0x448474, new[] 0x4484b8, delete 0x448508, delete[] 0x44854c, strlen 0x6a6894, sprintf 0x6aad50, memcpy 0x6a66a4, strncpy 0x6a6a24. The console pointer is at 0x6fb57c (Console->getVariable 0x5d44d8, Console->evaluate 0x5d4690).
- Where a local is declared changes register allocation: if retail keeps a loop index on the stack and a pointer in a register, declare the inner locals at function scope.
- "T *p = new T(args); use(p);" and "use(new T(args))" compile differently; retail usually has the named local.
- Tribes' unused-parameter statements ("manager; ps;") are not in retail (they make Borland spill the parameters).
- A one-operand difference that is a member offset or an allocation size is a class-layout difference, not a code difference.
- Names you invent are guesses: mark them in a comment with a confidence. Put retail evidence in comments: "// reconstruction (retail 1.000, 0xADDR): ...".
- The function list of a brief comes from a table that misses some function starts: one row can hold two functions (a ret, padding, then a new prologue). scripts/blockmap.py marks such rows "MORE STARTS?"; check with retdis and treat them as separate functions.
- Callers of a function: scripts/xref.py 0xADDR (finds relative calls)..
- If the right fix is a change to an existing shared header (which you may not edit), keep any workaround small, and report under leads the exact header change that replaces it (file, member, offset, retail evidence).
- Difference lines in the report must be exactly "symbol | 0xaddr | what retail 1.000 shows | what Tribes has" (the lead's tool reads that format).

`
const partialBody = (it) => `TASK (Starsiege-only code, the project's main line): reconstruct ${it.what} as a partial file: a contiguous run of retail functions compiled as its own object, byte-exact.
Retail range ${it.range}. Functions (address, size, name):
${it.list}
Unnamed ones are probably a constructor and/or a static helper; find out from the code.
FILES YOU CREATE: recon/include/${it.base}_${it.tag}.h (your class declaration(s) and defines, include guard) and recon/${it.lib}/code/${it.base}_${it.tag}.cpp (includes your header; the functions in retail order).
READ FIRST (worked examples): ${it.readFirst} Copy their style: comment header (retail range, what is guessed), members with offset comments.
FACTS: ${it.facts}
GOAL: every function EXACT, and the object swappable: port_file prints WHOLE (or "_TEXT xN" with the address of your first function) and obj_data.py shows _DATA length 0.
DATA RULE: an object with string literals cannot be swapped as a partial file. If a function needs a literal (for example "" as a default text): get it EXACT first, then move it under "#if 0 ... #endif" at the end of the .cpp with a one-line note. The swappable object must still be ONE contiguous run of retail functions: if the excluded function sits in the middle, keep one contiguous side in ${it.base}_${it.tag}.cpp and put the other side in ${it.base}_${it.tag}b.cpp (same header).
${it.extra || ''}
REPORT: files; compiles; functions (addr, name, verdict EXACT / DIFF / NOT DONE, note); swaps_lines: one per swappable .cpp, "recon/${it.lib}/code/<file>.cpp <first retail address of its run, hex without 0x>"; new_headers; guesses; differences; leads (what the lead must know: excluded functions and why, layout facts, header changes).`
const memberBody = (it) => `TASK (Starsiege-only code, the project's main line): reconstruct member functions of the class ${it.cls} (retail block ${it.block}; sibling for intent and names: ${it.sibling}) until each is byte-equal to retail apart from relocations. These functions use string literals and file statics, so your file is NOT swapped in this run: the goal is per-function equality, checked with funcdiff at the retail address.
YOUR FUNCTIONS, in priority order (address, size, what is known):
${it.list}
FILE YOU CREATE: recon/${it.lib}/code/${it.base}_w${it.tag}.cpp
READ FIRST: ${it.readFirst}
${it.facts ? 'FACTS: ' + it.facts : ''}
Declare what you need in your .cpp: the class with padding members at retail offsets and the members you establish, and minimal declarations of other classes whose functions you call (only the signature matters; calls resolve as externals).
METHOD per function: retdis and gfn for the code; retdata --strings for its literals; grep the 1999 scripts and the sibling for the same strings and roles (intent, names); write it; build; funcdiff work/uc_${it.tag}/${it.base}_w${it.tag}.obj "<name>" 0xADDR SIZE -S until no structural hunk remains, then without -S until only relocation hunks remain. port_file says UNPLACED for these (no retail names): expected; funcdiff is the check. Give every function its own name (the lead's re-check finds a function by its name and size).
REPORT: files; compiles; functions with verdict EQUAL (only relocations differ) / STRUCTURAL (equal under -S only) / DIFF (similarity %) / NOT DONE; guesses: the class members you established, one per line "offset type name (guess n.n): evidence"; differences; leads.`
const bpBody = (name, state, leads) => `TASK (high-value back-port): bring the Tribes file ${name} to its retail 1.000 form until every function is EXACT and port_file prints WHOLE. State now: ${state}. ${leads}
Read .claude/skills/backport/SKILL.md and its traps.md first (quickly), with this run's restrictions (no check_state, no --apply, no swaps.txt edit).
YOUR FILE: the recon copy of ${name}.cpp (run:  .venv/bin/python -I scripts/port_file.py ${name} --init --all  ; it prints the path; --init copies the Tribes file if recon has none).
HEADERS: never edit an existing file in recon/include. If retail evidence shows that the layout of a class declared in a header that is NOT yet in recon/include must change, you may add that header (copied from tribes/, same name) to recon/include with the retail layout and evidence comments, and list it under new_headers. If the needed change is in a header that already exists in recon/include, do not make it: describe it under leads with the evidence (addresses, sizes, offsets).
Each retail difference you establish gets a comment at the place ("// reconstruction (retail 1.000, 0xADDR): ...") and one line under differences: "symbol | 0xaddr | what retail 1.000 shows | what Tribes has".
Take the smallest differences first (funcdiff -S shows what is structural). 
REPORT: files; compiles; functions still not EXACT (addr, name, verdict, note) plus one summary entry "N of M exact"; swaps_lines: the line port_file proposes if WHOLE; new_headers; differences; guesses; leads.`
const PHASE = { partial: 'Partial files', member: 'Members', backport: 'Back-ports' }
const build = (it) => it.kind === 'partial' ? partialBody(it) : it.kind === 'member' ? memberBody(it) : bpBody(it.name, it.state || 'see port_file', it.leads || '')
const items = (args.items || []).map(it => ({ tag: it.tag, phase: PHASE[it.kind] || 'Back-ports', effort: it.effort || 'high', body: build(it) }))
if (!items.length) throw new Error('args.items is empty: see .claude/skills/parallel-run/SKILL.md')
log(`${items.length} work items, deadline ${D}`)
const results = await parallel(items.map(it => () =>
  agent(common(it.tag) + it.body, { label: it.tag, phase: it.phase, schema: REPORT, effort: it.effort, model: it.model || 'sonnet' })   // 2026-12-05: the model is always named (CLAUDE.md); item field `model` overrides
    .then(r => ({ tag: it.tag, ...(r || { leads: 'no report' }) }))))
return results.filter(Boolean)
