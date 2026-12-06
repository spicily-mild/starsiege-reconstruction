#!/usr/bin/env python3
"""Gate of scripts/hunk_minimiser.py (2026-12-06): truth by planting. Run: .venv/bin/python -I scripts/probes/hunk_minimiser_gate.py [SCRATCH]
(default $SS_WORK or work/hunk_min_gate). For two swapped recon files (a back-port with a Tribes file: skyPlugin.cpp; a Starsiege-only
part: Weapon_p7.cpp) a scratch BASE is made from the file (= CHANGED) by 12 plants, each its own hunk: 6 meant to change no byte (a local
renamed in two adjacent lines, redundant parentheses, a comment, a blank line, i++/++i in a for's third part, an unused typedef) and 6 meant
to change one (a constant, the order of two conditions joined by &&, two statements exchanged, a type width, a call's argument, an added
statement). Truth for a plant = the gate's OWN compile of CHANGED with that plant alone (object records equal or not), never the intent.
Checks per file: (a) each plant is found as hunk(s) (same changed-line range) and every hunk of a plant gets the class the plant's own
compile gives (no byte changed / comment-only / whitespace-only for an unchanged object, `changed` otherwise); (b) the tool's `object equal`
flag; (c) the minimal file compiles (gate's own compile) to CHANGED's object; (d) the minimal file's text is CHANGED with exactly the
code plants of the unchanged class applied (comment and blank plants stay as CHANGED has them). A plant that does not compile alone is
reported and counted as an invalid plant (it is not scored). Last line GATE PASSED or GATE FAILED (n); counts of plants and hunks
printed before it. To compare an old and a new tool, point OLD/NEW below at the tool copies (the gate runs NEW)."""
import os, re, sys, difflib
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, ROOT + '/scripts')
OLD = ROOT + '/scripts/hunk_minimiser.py'      # the adopted tool (not run by this gate; kept for a later old-vs-new comparison)
NEW = ROOT + '/scripts/hunk_minimiser.py'      # the tool under test
import importlib.util
sp = importlib.util.spec_from_file_location('hm_under_test', NEW); hm = importlib.util.module_from_spec(sp); sp.loader.exec_module(hm)

def rep(old, new, nth=0):          # replace the nth occurrence of old
    return (old, new, nth)
SKY = [  # (name, intended class, old, new, nth)   BASE = CHANGED with the plant applied
 ('rename', 'N', rep("SimSky *sky = dynamic_cast<SimSky *>(*obj);\n            if (sky) {\n               sky->setMaterialListTag(tag);",
                      "SimSky *star = dynamic_cast<SimSky *>(*obj);\n            if (star) {\n               star->setMaterialListTag(tag);")),
 ('parens', 'N', rep("if (sf) {", "if ((sf)) {", 2)),
 ('comment', 'N', rep("\tswitch(id) {", "\tswitch(id) {\n      // planted comment")),
 ('blank', 'N', rep("   argc;argv;\n", "   argc;argv;\n\n")),
 ('postfix', 'N', rep("++obj) \n         {\n            SimStarField", "obj++) \n         {\n            SimStarField")),
 ('typedef', 'N', rep('#include "simsky.h"', '#include "simsky.h"\ntypedef int PlantInt;')),
 ('constant', 'C', rep("bool on = false;", "bool on = true;", 0)),
 ('and-order', 'C', rep("argc > 1 && (argv[1][0] == '1' || argv[1][0] == 't' || argv[1][0] == 't'))",
                         "(argv[1][0] == '1' || argv[1][0] == 't' || argv[1][0] == 't') && argc > 1)", 1)),
 ('exchange', 'C', rep("   console->addCommand(GlobeLines, \"globeLines\", this);\n   console->addCommand(ShowLowerStars, \"showLowerStars\", this);\n",
                        "   console->addCommand(ShowLowerStars, \"showLowerStars\", this);\n   console->addCommand(GlobeLines, \"globeLines\", this);\n")),
 ('width', 'C', rep("int tag = atoi", "short tag = atoi")),
 ('argument', 'C', rep('console->addCommand(SetSkyMaterialListTag, "setSkyMaterialListTag", this);', 'console->addCommand(GlobeLines, "setSkyMaterialListTag", this);')),
 ('added', 'C', rep("void SkyPlugin::startFrame()\n{\n", "void SkyPlugin::startFrame()\n{\n\tconsole->printf(\"SkyPlugin\");\n")),
]
WEAP = [
 ('rename', 'N', rep("for (int i = 0; i < mounts.size(); i++)\n      mounts[i].update();", "for (int k = 0; k < mounts.size(); k++)\n      mounts[k].update();")),
 ('parens', 'N', rep("if (i < mounts.size())", "if ((i < mounts.size()))")),
 ('comment', 'N', rep("   isClient = true;", "   // planted comment\n   isClient = true;")),
 ('blank', 'N', rep("clearAll()\n{\n", "clearAll()\n{\n\n")),
 ('prefix', 'N', rep("for (int i = 0; i < mounts.size(); i++)\n   {\n      if (setWeaponAt", "for (int i = 0; i < mounts.size(); ++i)\n   {\n      if (setWeaponAt")),
 ('typedef', 'N', rep("#include <stdlib.h>", "#include <stdlib.h>\ntypedef int PlantInt;")),
 ('constant', 'C', rep("i + 0x38", "i + 0x39")),
 ('and-order', 'C', rep("if (w != 0 && mounts[i].info->isShapeless())", "if (mounts[i].info->isShapeless() && w != 0)")),
 ('exchange', 'C', rep("   hud = h;\n   reactor = r;\n", "   reactor = r;\n   hud = h;\n")),
 ('width', 'C', rep("for (int i = 0; i < mounts.size(); i++)\n      mounts[i].setShape", "for (short i = 0; i < mounts.size(); i++)\n      mounts[i].setShape")),
 ('argument', 'C', rep("mounts[i].aim(angles, base, force)", "mounts[i].aim(angles, base, 0)")),
 ('added', 'C', rep("      applyList(&sel);\n", "      applyList(&sel);\n      isClient = false;\n")),
]
def apply(text, plant):
    old, new, nth = plant[2]; i = -1
    for _ in range(nth + 1):
        i = text.find(old, i + 1)
        if i < 0: return None
    return text[:i] + new + text[i + len(old):]

def run_file(src, plants, outd):
    os.makedirs(outd, exist_ok=True); fails = 0
    changed = open(src, encoding='latin-1', newline='').read(); job = hm.Job(src, outd)
    ref = job.compile(changed, 'gref')
    if not ref or ref == 'TIMEOUT': print('%s: CHANGED does not compile' % src); return 1
    refsig = hm.signature(ref); base = changed; truth = {}; ranges = {}; invalid = 0
    for p in plants:
        t = apply(changed, p)
        if t is None: print('  plant %s: anchor not found' % p[0]); fails += 1; continue
        o = job.compile(t, 'p_' + p[0])
        if not o or o == 'TIMEOUT': print('  plant %s: does not compile alone (invalid, not scored)' % p[0]); truth[p[0]] = None; invalid += 1; continue
        truth[p[0]] = 'free' if hm.signature(o) == refsig else 'changed'
        a = t.splitlines(True); b = changed.splitlines(True)
        ranges[p[0]] = [(j1, j2) for tg, i1, i2, j1, j2 in difflib.SequenceMatcher(None, a, b, autojunk=False).get_opcodes() if tg != 'equal']
        base = apply(base, p) if p[0] in truth else base
        if base is None: print('  plant %s: not applicable on top of the others' % p[0]); fails += 1; return fails
    bp = os.path.join(outd, 'plantbase_' + os.path.basename(src)); open(bp, 'w', encoding='latin-1', newline='').write(base)
    r = hm.analyse(bp, src, os.path.join(outd, 'tool'))
    if isinstance(r, str): print('  tool: ' + r); return fails + 1
    byrange = {}
    for h in r['hunks']: byrange.setdefault((h['j1'], h['j2']), []).append(h)
    ok = 0; scored = 0
    for p in plants:
        n = p[0]
        if truth.get(n) is None: continue
        scored += 1; hs = []
        for rg in ranges[n]: hs += byrange.get(rg, [])
        if not hs or len(hs) < len(ranges[n]): print('  plant %-9s truth %-7s  NOT FOUND as hunk %s' % (n, truth[n], ranges[n])); fails += 1; continue
        cls = [('comment' if h['verdict'].startswith('comment') else 'blank' if h['verdict'].startswith('whitespace')
                else 'free' if h['verdict'] == 'no byte changed' else 'changed' if h['verdict'].startswith('changed') else h['verdict']) for h in hs]
        want = ('comment' if n == 'comment' else 'blank' if n == 'blank' else 'free') if truth[n] == 'free' else 'changed'
        good = all(x == want for x in cls); ok += good; fails += not good
        print('  plant %-9s truth %-7s tool %-26s %s' % (n, truth[n], '+'.join(cls), 'ok' if good else 'WRONG (wanted %s)' % want))
    print('  plants scored %d of %d (invalid %d): class right %d' % (scored, len(plants), invalid, ok))
    # (b) (c) (d)
    print('  tool says object equal: %s' % ('yes' if r['ok'] else 'NO')); fails += not r['ok']
    mt = open(r['dest'], encoding='latin-1', newline='').read(); o = job.compile(mt, 'gmin')
    eq = bool(o) and o != 'TIMEOUT' and hm.signature(o) == refsig; print('  gate compile of the minimal file equals CHANGED object: %s' % ('yes' if eq else 'NO')); fails += not eq
    exp = changed
    for p in plants:
        if truth.get(p[0]) == 'free' and p[0] not in ('comment', 'blank'): exp = apply(exp, p)
    same = exp == mt; print('  minimal text == CHANGED + the unchanged-class code plants: %s' % ('yes' if same else 'NO')); fails += not same
    print('  hunks %d, free reverted %d, left out %s, timeouts %d' % (r['n'], len(r['kept']), r['left'], job.timeouts + r['timeouts']))
    return fails

def main():
    outd = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(ROOT, os.environ.get('SS_WORK', 'work/hunk_min_gate')))
    n = 0
    for src, pl in ((ROOT + '/recon/simobjects/code/skyPlugin.cpp', SKY), (ROOT + '/recon/program/code/Weapon_p7.cpp', WEAP)):
        print(os.path.relpath(src, ROOT)); n += run_file(src, pl, os.path.join(outd, 'g_' + os.path.basename(src).split('.')[0]))
    print('GATE PASSED' if n == 0 else 'GATE FAILED (%d)' % n); sys.exit(1 if n else 0)
if __name__ == '__main__': main()
