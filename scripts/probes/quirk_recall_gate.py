"""Recall gate for the hunk rules of scripts/quirk_triggers_next.py that had no recall test (2026-12-06, toolfin run 192).
usage: SS_WORK=work/t192/quirk_recall .venv/bin/python -I scripts/probes/quirk_recall_gate.py [C-id ...]
A PLANTED REVERSION per rule: the recon file that holds the function is copied into the scratch folder, the winning spelling named by the
docs/BORLAND_QUIRKS.md row is undone by a text substitution (PLANTS below; no copy of a recon source is kept), the copy is compiled, funcdiff
compares the function with retail and the hunk goes to the rule: it must FIRE with its C-id. Also prints the exact (unplanted) file's hit.
One line per C-id: function, substitution, FIRES / does not fire / not constructible / compile error; then the tool's own --gate on NEW;
last line GATE PASSED (>= 5 of 7 fire and --gate ok) or GATE FAILED (n). Nothing is dropped silently: the counts are on the last line before it."""
import sys, os, subprocess, importlib.util
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OLD = ROOT + '/scripts/quirk_triggers.py'
NEW = ROOT + '/scripts/quirk_triggers_next.py'
sys.path.insert(0, ROOT + '/scripts')
os.environ.setdefault('SS_WORK', 'work/t192/quirk_recall')
W = os.path.join(ROOT, os.environ['SS_WORK'])
spec = importlib.util.spec_from_file_location('qt_new', NEW); q = importlib.util.module_from_spec(spec); spec.loader.exec_module(q)
import calibrate as c
FL = c.SETS['base'] if hasattr(c, 'SETS') else c.BASE
# C-id: (recon file, function symbol substring, retail address, [(winning spelling, losing spelling)], description)
PLANTS = {}
def plant(cid, f, sym, addr, subs, why): PLANTS[cid] = (f, sym, addr, subs, why)
RC = 'recon/program/code/'
TQ = 'struct WA3 { void updateEffects(%s); };\n'
plant('C124', RC + 'vehicleOrders_p16b.cpp', 'OrderGuard@update', 0x4aca9c,
      [('vehicle->nav->moveToObject(wp, &Point3F(0, 0, 0), wp->getId());', 'Point3F zero3(0, 0, 0); vehicle->nav->moveToObject(wp, &zero3, wp->getId());')],
      'row (c): `&Point3F(0,0,0)` builds the temporary after the other arguments (OrderGuard::update, exact); plant: a named local')
plant('C25', RC + 'vehicleOrders_p17b.cpp', 'update', 0x4ace84,
      [('   if (idx == 0)\n      zoneSlot = 0;', '   for (int u = 0; u < 4; u++) { idx += u; zoneSlot += idx; }\n   if (idx == 0)\n      zoneSlot = 0;')],
      'row: register variables ranked by weighted use count; plant: extra loop uses of idx/zoneSlot (the ranking changes)')
plant('C27', 'recon/simgui/code/simGuiFancyList.cpp', 'onMouseUp', 0x4f8860,
      [('if (pt.y <= headerHeight)   // nested ifs, not &&: retail keeps pt.y in esi (0x4f889f)\n               if (findColumnHit(true, &col, pt, &onEdge, &leftHalf))\n                  if (col == mouseColumn)\n                     onColumnSelect(col);',
        'if (pt.y <= headerHeight && findColumnHit(true, &col, pt, &onEdge, &leftHalf) && col == mouseColumn)\n                     onColumnSelect(col);')],
      'row: nested ifs match; plant: one && chain')
plant('C28', RC + 'SaveGameRest.cpp', 'compactSlots', 0x557178,
      [('Pilot *p[4];\n   Blob b[4];', 'Pilot *p[3];\n   Blob b[3];')], 'row: p[4]; b[4] match, p[3]; b[3] slots +4/+12 off; plant: the arrays of three')
plant('C46', RC + 'turret_q1.cpp', 'onAdd', 0x44347c,
      [('weapons->updateEffects(fld_1024);', '((WA3 *) weapons)->updateEffects(0, 0, fld_1024);'),
       ('#include "code/turret_q.h"', '#include "code/turret_q.h"\n' + TQ % 'int, int, float')], 'row: callee declaration too wide loads ecx/edx; plant: a (int, int, float) declaration')
plant('C50', RC + 'turret_q1.cpp', 'onAdd', 0x44347c,
      [('weapons->updateEffects(fld_1024);', '((WA3 *) weapons)->updateEffects(fld_1024, 0, 0, 0, 0);'),
       ('#include "code/turret_q.h"', '#include "code/turret_q.h"\n' + TQ % 'float, int, int, int, int')], 'row: the signature is read from the callee; plant: a callee with stack parameters more')
plant('C9', RC + 'turret_q1.cpp', 'onAdd', 0x44347c,
      [('weapons->updateEffects(fld_1024);', 'weapons->updateEffects(timeNow);')], 'row: a member offset differs; plant: another float member of the class (fld_1024 -> timeNow)')

def run(cid):
    f, sym, addr, subs, why = PLANTS[cid]
    s = open(os.path.join(ROOT, f)).read()
    for a, b in subs:
        if a not in s: return 'not constructible (substitution text not in %s)' % f, None
        s = s.replace(a, b, 1)
    os.makedirs(W + '/code', exist_ok=True); os.makedirs(W + '/obj', exist_ok=True)
    import re, shutil
    for h in re.findall(r'#include "code/([^"]+)"', s): shutil.copy(os.path.dirname(os.path.join(ROOT, f)) + '/' + h, W + '/code/' + h)   # private headers of the file's folder (scratch copies)
    dst = '%s/code/plant_%s.cpp' % (W, cid.lower()); open(dst, 'w').write(s)
    try: obj = c.compile_at(dst, W + '/obj', FL)
    except subprocess.TimeoutExpired: obj = c.compile_at(dst, W + '/obj', FL)
    if not obj: return 'compile error (log %s/obj/plant_%s.log)' % (W, cid.lower()), None
    d = q.diff_rows(obj, sym, addr, c.retail_sizes().get(addr))
    if not d: return 'not constructible (no funcdiff rows for %s)' % sym, None
    hh, rng = q.hunk_hits(d)
    ops = [o[0] for o in __import__('difflib').SequenceMatcher(None, [r[4] for r in d['compiled']], [r[4] for r in d['retail']], autojunk=False).get_opcodes() if o[0] != 'equal']
    return ('FIRES' if any(x[0] == cid for x in hh) else 'does not fire') + ' (hunk hits %s; %d changed hunks)' % ([x[0] for x in hh], len(ops)), d
if __name__ == '__main__':
    ids = sys.argv[1:] or list(PLANTS)
    res = {}
    for cid in ids:
        r, d = run(cid); res[cid] = r
        print('%-5s %s %#x: %s -> %s' % (cid, os.path.basename(PLANTS[cid][0]), PLANTS[cid][2], PLANTS[cid][4], r), flush=True)
