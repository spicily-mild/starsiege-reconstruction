export const meta = {
  name: 'sr-near-drafts-183',
  description: 'Spelling round on 23 near drafts (95-99.5% strict), one sonnet agent per file group, strict try_func gate',
  phases: [{ title: 'Spell', detail: 'one agent per file group' }],
}
const RESULT = {
  type: 'object',
  properties: {
    functions: { type: 'array', items: { type: 'object', properties: {
      addr: { type: 'string' }, file: { type: 'string' }, strict_before: { type: 'string' }, strict_after: { type: 'string' },
      lenient_after: { type: 'string' }, verdict: { type: 'string', enum: ['SAME-SHAPE', 'DIFF', 'REGISTERS-ONLY', 'NOT WORKED'] },
      what_decided: { type: 'string' }, left: { type: 'string' }, tried: { type: 'string' } },
      required: ['addr', 'file', 'strict_before', 'strict_after', 'verdict', 'what_decided', 'left'] } },
    header_requests: { type: 'array', items: { type: 'string' } },
    files_changed: { type: 'array', items: { type: 'string' } },
    requests_used: { type: 'number' },
  },
  required: ['functions', 'header_requests', 'files_changed'],
}
const COMMON = `You are a matcher on the Starsiege reconstruction (repo root /home/olli/claude/transfer/linux_kit/starsiege). Task: ONE spelling round on the near-miss draft functions listed below. Each is already 95-99.5% strict against retail 1.000; the goal is strict SAME-SHAPE.
Gate (the only one): \`.venv/bin/python -I scripts/try_func.py SRC SYMBOL-SUBSTRING 0xADDR\` (strict, no flag) prints SAME-SHAPE. Use \`-S\` only to learn whether only registers differ. Run from the repo root. Use your own work folder: export SS_WORK=work/sr_TAG (mkdir it).
Order per function: (1) \`.venv/bin/python -I scripts/funcdiff.py\` via try_func: read the FIRST differing hunk before anything else (a missing test or call, an operand order, a frame size). (2) \`--slots\` view for frame/stack-slot differences (try_func passes flags through to funcdiff; or run scripts/funcdiff.py directly on the object). (3) Known compiler models: docs/BORLAND_QUIRKS.md entries C25 and C137 (grep them, read only those sections), plus C27, C34, C108. (4) \`python3 -I scripts/sources.py WORD\` before changing a type, signature or member. (5) scripts/inline_helpers.py --file SRC --all if the function uses our own static inline helper. (6) scripts/cpp_permuter.py for condition shapes / declaration order if spellings by hand stall.
Rules: edit ONLY the listed .cpp files, and in them only the listed functions plus file-local inline helpers/view structs they use; every other function in the file must keep its current try_func result (re-check the ones next to your edits). Never edit recon/include, tools/swaps.txt, docs or tables; never run tools/check_state. A needed shared-header change: try it in a private copy under work/sr_TAG to MEASURE it, then report it in header_requests (file, member, change, measured effect) and leave the recon header alone. No inline asm, __emit__, byte arrays, absolute addresses, and no statements that make no code just to steer the register allocator (such a match is rejected). Keep the 1999 developer's plausible style; names stay GUESSES.
Stop rule per function: two rounds of variants that do not move the FIRST difference -> leave it at its best form (the file must compile and the function must not be worse than before), note in the function's recon comment what is left and what was tried, move on. Whole job: stop and report at about 50 tool calls or 120k of context, whichever comes first; report unworked functions as NOT WORKED.
Report via the structured output: per function addr, file, strict before/after (as try_func prints), lenient after if measured, verdict, what decided it, what is left, what was tried.`
const ITEMS = [
  { tag: 'radar', list: `recon/program/code/simGuiHudRadar.cpp: makeWedge 0x515d70 (634 B, 99.5%); makeBars 0x515b84 (252 B, 97.6%, ours 4 B short); makeGauge 0x515c80 (240 B, 97.5%, ours 4 B short). makeBars and makeGauge are likely the same missing 4-byte instruction; fix one, copy to the other.` },
  { tag: 'hdmg', list: `recon/program/code/simGuiHudDamage_p1_vb1.cpp: HudMtrDamage::renderShape 0x521794 (5000 B, 99.4% strict, same size). Large: read the diff hunks one by one; most of the function already matches.` },
  { tag: 'mix', list: `recon/program/code/projectile_w1.cpp: Projectile::hitTarget 0x44c5e4 (315 B, 99.4%, ours 4 B long). recon/program/code/flyer_ub1.cpp: Flyer::onSimActionEvent 0x438428 (672 B, 97.8%; Tank and Herc onSimActionEvent are matched siblings: grep tank_*.cpp / herc_*.cpp for onSimActionEvent and compare spelling). recon/program/code/simCameraEasy.cpp: sub_409dac 0x409dac (215 B, 97.9%, order difference, ours 1 B long). recon/program/code/waitRoomDelegate.cpp: WaitRoomDelegate::preRender 0x53c6f8 (316 B, 99.5%, ours 2 B short).` },
  { tag: 'vehp', list: `recon/program/code/vehicle_p0.cpp: Vehicle::sumComponentMass 0x477b68 (116 B, 97.8%, same size) and Vehicle::sumComponentF18 0x477be0 (109 B, 97.6%, same size) - twins, one fix likely serves both. recon/program/code/vehicle_p1.cpp: Vehicle::initComponentState 0x477d44 (736 B, 95.4%, ours 6 B short).` },
  { tag: 'vehm', list: `recon/program/code/vehicle_m1.cpp: Vehicle::announce 0x474d98 (296 B, 98.4%). recon/program/code/vehicle_m2.cpp: Vehicle::sub_4701c4 0x4701c4 (84 B, 97.1%, ours 3 B short) and Vehicle::sub_472724 0x472724 (472 B, 95.2%). recon/program/code/vehicle_m3.cpp: Vehicle::getUpdatePriority 0x46eed0 (476 B, 96.4%; Tribes has getUpdatePriority in its game objects: grep tribes/program for getUpdatePriority and compare the formula's spelling).` },
  { tag: 'sshp', list: `recon/program/code/staticShape_p1.cpp: StaticShape::setupHulk 0x451100 (324 B, 96.3%, same size) and StaticShape::shapeFlagsChanged 0x450d9c (541 B, 96.0%, ours 2 B long). Tribes has StaticBase/StaticShape relatives (tribes/program/code, grep shapeFlagsChanged / setupHulk / hulk).` },
  { tag: 'twin', list: `recon/program/code/tank_p1.cpp: Tank::Tank() 0x42ed88 (76 B; symbol @Tank@$bctr$qqrv) and Tank::loadSoundAnimEvents 0x43080c (238 B, 96.5%). recon/program/code/herc_p1.cpp: Herc::Herc() 0x49ada0 (84 B, 97.6%; symbol @Herc@$bctr$qqrv) and its twin Herc::loadSoundAnimEvents 0x49c2e0 is at a stop rule (do not work it, but the Tank fix may apply: measure only). The two constructors are twins; fix one, copy.` },
  { tag: 'hud', list: `recon/program/code/simGuiHudBase_vc2.cpp: nearestEnemy 0x50e648 (676 B, 97.4%, same size). recon/program/code/hudMtrCtrl_p1.cpp: HudMtrIntDamage::onAdd 0x523b24 (453 B, 96.5%, ours 13 B short: a missing statement or inline expansion first). recon/program/code/simGuiHudAimRet.cpp: HudMtrAimReticle::centre 0x51b644 (462 B, 95.9%, same size).` },
]
phase('Spell')
const res = await parallel(ITEMS.map(it => () =>
  agent(COMMON.replace(/TAG/g, it.tag) + `\n\nYour tag: ${it.tag}. Your functions:\n${it.list}`,
    { label: `sr:${it.tag}`, phase: 'Spell', schema: RESULT, model: 'sonnet' })
    .then(r => r ? { tag: it.tag, ...r } : { tag: it.tag, failed: true })))
return res
