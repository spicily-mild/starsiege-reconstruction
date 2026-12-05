export const meta = {
  name: 'host-spelling-round',
  description: 'Spelling round on HostDelegate buildWeaponButtons 0x531be4 and startServer 0x531650 (3 Sonnet agents each, private copies, strict try_func)',
  phases: [{ title: 'Spell', detail: 'one idea line per agent, judged by strict try_func', model: 'sonnet' }],
}
const RESULT = { type: 'object', properties: {
  exact: { type: 'boolean', description: 'true only if strict try_func (no flag) printed SAME-SHAPE' },
  best_pct: { type: 'number' },
  best_file: { type: 'string', description: 'path of the private copy holding the best variant' },
  change: { type: 'string', description: 'the source lines changed against the base, as a short unified-diff-like text' },
  first_diff_left: { type: 'string' },
  tried: { type: 'array', items: { type: 'string' }, description: 'one line per variant: idea -> verdict' },
}, required: ['exact', 'best_pct', 'best_file', 'change', 'first_diff_left', 'tried'] }

const ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
const COMMON = (n, sym, addr, size) => `You run ONE spelling round on ONE function of a Borland C++ 5.02 reconstruction (Starsiege, 1999). Work from ${ROOT}.
Base file (read it, NEVER edit it): recon/program/code/hostDelegate.cpp. Make your private copy: mkdir -p work/spell_${n}/code && cp recon/program/code/hostDelegate.cpp work/spell_${n}/code/hostDelegate.cpp. Edit ONLY files under work/spell_${n}/ (keep numbered copies like work/spell_${n}/v1/code/hostDelegate.cpp if you want several; the folder holding the .cpp must be named code).
Judge every variant with the STRICT compare (no -s/-S flag):
  SS_WORK=work/spell_${n} .venv/bin/python -I scripts/try_func.py work/spell_${n}/code/hostDelegate.cpp ${sym} ${addr} ${size}
(first line: SAME-SHAPE = done, or DIFF pct with the first hunks; a compile takes ~30 s; run it in the foreground with timeout 300000).
Retail code: .venv/bin/python -I scripts/retdis.py ${addr} 0x<end>  (raw retail 1.000 disassembly). Full diff: .venv/bin/python -I scripts/funcdiff.py work/spell_${n}/tf/hostDelegate.obj ${sym} ${addr}
Rules: no inline asm, __emit__, byte arrays, absolute addresses, or statements that make no code only to steer the compiler (a match that needs those is rejected). Plausible 1999 developer C++ only. Never run tools/check_state, never edit recon/, tools/, docs/ or tables/. Borland notes: docs/BORLAND_QUIRKS.md (grep it, do not read it whole).
Budget: stop and return at about 40 tool calls or 100k of context, or at once when SAME-SHAPE. Return the structured result (every variant tried, one line each).`

const W_STATE = `Function: SimGui::HostDelegate::buildWeaponButtons, retail 0x531be4, 524 B (strict now DIFF 69.9%; compiled 512 B vs retail 523 B). Its sibling buildVehicleButtons 0x5319b0 just above it in the file is now strict SAME-SHAPE (read it: the same head with the ActiveArrayAcc_hd accessors and \`defs\` declared after the cellSize line); buildItemButtons is exact too.
The difference: retail's frame is 4 B bigger (add esp,-0x30 vs -0x2c) and retail keeps \`this\` in [esp] (reloaded at 0x531c07 and 0x531d69 for canvas/manager) because ebp is used for something else: in the first loop retail loads the defs array pointer ONCE per iteration into ebp (0x531c97 mov ebp,[ebx+0xc]) and uses it for the id>=100 test, for e.id, and (add ebp,eax with the i copy at [esp+0x1c]) for nameTag; only allowed=true reloads [ebx+0xc]. Ours reloads [ebx+0xc] at every use and keeps this in ebp. ebx = &weaponDefs, esi = i, edi = array. Retail loop: retdis 0x531c89 0x531d50. Note retail calls SimTagDictionary::getString with only the tag (one arg), as ours does.`
const S_STATE = `Function: SimGui::HostDelegate::startServer, retail 0x531650, 676 B (strict now DIFF 97.9%, same size). The only difference is in the IPX block (second of two identical-looking blocks, UDP then IPX): at the error site sprintf(name, "$Gui::TransportActivateErr%d", errors++) retail uses edx for the temp copy of errors (0x53180f mov edx,esi; inc esi; push edx; push fmt; lea ecx,[esp+8]; push ecx) while ours uses eax/edx (mov eax,esi; push eax; lea edx..). The UDP block's identical site uses eax/edx in retail too and matches. In both blocks retail keeps port in edi (mov edi,eax after getIntVariable). errors is in esi.
Already tried by the lead: (a) IPX test as \`== false\`: the temp becomes edx as in retail BUT port is no longer put in edi (99.2%, ecx=eax instead of mov edi,eax / ecx=edi); (b) \`bool ok = ...; if (!ok)\`: same as (a); (c) port inline as the argument: same as (a); (d) int n = errors++ then sprintf: 97.9%; (e) one \`int port\` declared at the top for both blocks (with any test form): 92-97%, worse.`

const ITEMS = [
  { n: 'w1', sym: 'buildWeaponButtons', addr: '0x531be4', size: 524, state: W_STATE, idea: 'Your line of ideas: how the loop body reaches the element: a local pointer to the array (WeaponDef_rd **list = defs.address(); per iteration or before the loop), a local element pointer, defs[i] vs (*defs)[i] vs weaponDefs[i] directly, the reference declared at different places, i declared in the for.' },
  { n: 'w2', sym: 'buildWeaponButtons', addr: '0x531be4', size: 524, state: W_STATE, idea: 'Your line of ideas: the shape of the first loop and its test: if (id < 100) continue; nested if; the test written on a local; for vs while; the NamedEntry e declared and filled in other orders (e.id from a local); the allowed=true line before or after push_back.' },
  { n: 'w3', sym: 'buildWeaponButtons', addr: '0x531be4', size: 524, state: W_STATE, idea: 'Your line of ideas: the stack copy of i at [esp+0x1c] (an inline taking an int by value, e.g. an indexing inline or a getString/tag accessor inline), the extra 4 B of frame, and what forces this into [esp]: compare with the matched buildVehicleButtons and recruitDelegate code (grep recon/program/code for similar loops over weaponDefs/componentDefs: scripts/sources.py weaponDefs).' },
  { n: 's1', sym: 'startServer', addr: '0x531650', size: 676, state: S_STATE, idea: 'Your line of ideas: the form of the IPX activateTransport test and of the errors++ argument (comparisons with 0/false/true, a bool local in different scopes, the call in the if together with the port local, errors incremented in another statement form), keeping port in edi.' },
  { n: 's2', sym: 'startServer', addr: '0x531650', size: 676, state: S_STATE, idea: 'Your line of ideas: declarations and scopes: where name[256], errors, port and delegate are declared, separate port variable names per block, block braces, the order of the IPX block statements, declarations at the top of each block vs at use.' },
  { n: 's3', sym: 'startServer', addr: '0x531650', size: 676, state: S_STATE, idea: 'Your line of ideas: anything else that changes which register Borland picks for a pushed temp: the type of errors (int, unsigned, short), the sprintf/format argument forms, the setVariable/getString line after it, an inline helper shared by both blocks that the 1999 code may have called (a static inline reportTransportError(name, errors, tag) style function used by both blocks), and the code after the IPX block.' },
]
const res = await parallel(ITEMS.map(it => () =>
  agent(`${COMMON(it.n, it.sym, it.addr, it.size)}\n\n${it.state}\n\n${it.idea}`, { label: `spell:${it.n}`, phase: 'Spell', schema: RESULT, model: 'sonnet' })
    .then(r => r && ({ ...r, n: it.n, sym: it.sym }))))
return res.filter(Boolean)