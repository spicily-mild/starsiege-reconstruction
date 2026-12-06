#!/usr/bin/env python3
"""Lever sweep (2026-12-06): which of the five register/slot levers a permuter's passes can produce, measured on planted reversions.
The five levers (outside review; BORLAND_QUIRKS C25, C137, C22): a call result in a named local (and the reverse), a block-local
pointer in an earlier block, a member read twice in a local (and the reverse), the width of a scratch local, the weight of a variable.
Each CASE is a function that is EXACT in a swapped recon file, whose source shows the lever's winning form; PLANTS undo the form in a
scratch copy (a text substitution; the recon file is never touched).
usage (repo root): .venv/bin/python -I scripts/probes/lever_sweep.py [--check] [--gen OLD.py NEW.py]
  (default, no compile) --gen: for each case apply every pass of the permuter file to the planted body, one pass deep, and print
        which passes produce the original body again (compared without whitespace, generated local names `_xxN` read as the original
        name): the coverage of a pass list in a few seconds. Defaults OLD scripts/cpp_permuter.py, NEW scripts/cpp_permuter_next.py.
  --check: compile the original and the planted file (SS_WORK is respected) and print whether the plant really leaves the exact state.
Prints one row per case and a last line `left out: ...` counting what could not be read (plant text not found, no pass file).
Measured 2026-12-06: see recon/notes/reports/toolfin_lv1_2026-12-06.md (OLD covers (a) reverse and (c) reverse through inline_var only)."""
import os, re, sys, importlib.util, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))); sys.path.insert(0, ROOT + '/scripts')
OLD = ROOT + '/scripts/cpp_permuter.py'
NEW = ROOT + '/scripts/cpp_permuter_next.py'
R = 'recon/program/code/'
# lever -> case: file, FUNC (permuter), symbol, retail address, edits [(was, plant)], local = the name the winning form uses (generated names are read as it)
CASES = {
 'a': dict(file='recon/window/code/gwMenu.cpp', func='GWMenu::destroy(', sym='@GWMenu@destroy$', addr='0x56a824',
           edits=[('  bool b = (::DestroyMenu(menu) == TRUE);\n  if (!b)', '  if (!(::DestroyMenu(menu) == TRUE))')], local='b',
           what='call result in a named local, tested in a condition'),
 'b': dict(file=R + 'Weapon_p1b.cpp', func='WeaponArray::applyList(', sym='@WeaponArray@applyList$', addr='0x495794',
           edits=[('                     VehicleRenderImage *ri = (VehicleRenderImage *)v->image;\n                     ri->clearSkinned();',
                   '                     ((VehicleRenderImage *)v->image)->clearSkinned();')], local='ri',
           what='C137: block-local pointer in an earlier then-block'),
 'c': dict(file=R + 'Weapon_p0.cpp', func='WeaponArray::canFire(', sym='@WeaponArray@canFire$', addr='0x4952d4',
           edits=[('   Weapon *w = mounts[i].weapon;\n   return w && w->isReady();', '   return mounts[i].weapon && mounts[i].weapon->isReady();')], local='w',
           what='a member read twice, held in a local'),
 'd': dict(file=R + 'SaveGameRest_p1.cpp', func='SaveGame::loadCampaign(', sym='@SaveGame@loadCampaign$', addr='0x555634',
           edits=[('   char path[256];\n   if (training)', '   char path[264];\n   if (training)')], local='path',
           what='C22: size of a scratch array (plant: 8 B longer)'),
}
# (e) has no exact function whose source shows a bare-mention form (the winning `this; this;` of loadSlotFile, c25_slot, is in no source),
# so its gate case is the open function itself: not exact today, no plant (see CASES_OPEN)
CASES_OPEN = {
 'e': dict(file=R + 'SaveGameRest.cpp', func='SaveGame::loadSlotFile(', sym='@SaveGame@loadSlotFile$', addr='0x556b4c',
           what='C25: weight of this / slot; open function (88.6 % before), no plant'),
}
SCR = os.path.join(ROOT, os.environ.get('SS_WORK', 'work/t192/levers'))

def load(path, name):
    spec = importlib.util.spec_from_file_location(name, path); m = importlib.util.module_from_spec(spec); spec.loader.exec_module(m); return m
def plant(case, key):
    """-> (planted path, original text) or None when an edit's text is not found exactly once."""
    s = open(os.path.join(ROOT, case['file']), encoding='latin-1').read(); t = s
    for was, new in case['edits']:
        if t.count(was) != 1: return None
        t = t.replace(was, new)
    lib = os.path.basename(os.path.dirname(os.path.dirname(case['file'])))
    d = os.path.join(SCR, 'plant', key, lib, 'code'); os.makedirs(d, exist_ok=True)
    p = os.path.join(d, os.path.basename(case['file'])); open(p, 'w', encoding='latin-1').write(t); return p, s
def norm(x, local): return re.sub(r'[\s()]+', '', re.sub(r'_(?:pc|cl|bl|ml)\d+', local, x))   # parentheses dropped: only the layout of names is compared
def gen(oldp, newp):
    mods = {'OLD': load(oldp, 'perm_old'), 'NEW': load(newp, 'perm_new')}; left = {}; rows = []
    for key, case in CASES.items():
        pl = plant(case, key)
        if not pl: left['plant text not found'] = left.get('plant text not found', 0) + 1; rows.append((key, case['what'], None)); continue
        path, orig = pl; res = {}
        for tag, mod in mods.items():
            planted = open(path, encoding='latin-1').read(); b0, b1 = mod.find_body(planted, case['func'])
            o0, o1 = mod.find_body(orig, case['func'])
            if hasattr(mod, 'CTX'):
                mod.CTX['params'] = []; mod.CTX['member'] = '::' in case['func']
                ad = os.path.dirname(os.path.join(ROOT, case['file']))
                mod.CTX['dirs'] = [ad, os.path.join(os.path.dirname(ad), 'include'), ROOT + '/recon/include']
            for way, frm, to in (('fwd', planted[b0:b1], orig[o0:o1]), ('rev', orig[o0:o1], planted[b0:b1])):   # fwd: plant -> winning form; rev: winning form -> plant
                want = norm(to, case['local']); hit = []
                for p in mod.PASSES:
                    n = 0
                    for name, nb in p(frm):
                        n += 1
                        if norm(nb, case['local']) == want and name not in hit: hit.append(name)
                        if n > 400: left['variants over 400 per pass (not looked at)'] = left.get('variants over 400 per pass (not looked at)', 0) + 1; break
                res[tag + ' ' + way] = hit
        rows.append((key, case['what'], res))
    for key, what, res in rows:
        print('(%s) %-52s %s' % (key, what, 'PLANT NOT FOUND' if res is None else '  '.join('%s: %s' % (t, '+'.join(h) or '-') for t, h in res.items())))
    for key, case in CASES_OPEN.items(): print('(%s) %-58s no plant (open function, see the gate)' % (key, case['what']))
    print('left out: %s' % (', '.join('%s %d' % kv for kv in left.items()) or 'nothing'))
def check():
    import calibrate as c
    for key, case in CASES.items():
        pl = plant(case, key)
        if not pl: print('(%s) plant text not found' % key); continue
        v = []
        for lab, f in (('original', os.path.join(ROOT, case['file'])), ('planted', pl[0])):
            r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/try_func.py', f, case['sym'], case['addr']], capture_output=True, text=True, env=dict(os.environ, SS_WORK=os.environ.get('SS_WORK', 'work/t192/levers')))
            v.append('%s %s' % (lab, (r.stdout.splitlines() or ['?'])[0]))
        print('(%s) %s' % (key, ' | '.join(v)), flush=True)
if __name__ == '__main__':
    a = sys.argv[1:]
    if '--check' in a: check()
    else:
        i = a.index('--gen') if '--gen' in a else None
        gen(*(a[i + 1:i + 3] if i is not None and len(a) > i + 2 else (OLD, NEW)))
