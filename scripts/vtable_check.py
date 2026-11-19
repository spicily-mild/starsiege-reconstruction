#!/usr/bin/env python3
"""Check a compiled file's virtual functions against retail's vtables: is every function where the function report put it?

usage (repo root): .venv/bin/python -I scripts/vtable_check.py NAME [CLASS-SUBSTRING] [--all]
  NAME is a file as for port_file.py (object work/m4/NAME.obj). For every vtable the object defines (`@Class@3`) whose class has
  RTTI in retail (tables/rtti_classes_retail.csv), slot by slot:
    compiled: the function the compiled vtable names in that slot, and the retail address tu_report.py placed it at;
    retail:   the address in the retail vtable's slot.
  A row is printed when they disagree (--all: every slot):
    MOVED     the compiled function is placed at another address than the slot holds: the placement is wrong (tu_report places
              by order and name when bytes differ), or the 1999 class has another virtual in this slot;
    NEW-1999  retail has a function of this file's range in a slot the compiled class inherits: an override the 1999 source
              has and the Tribes file does not (e.g. onRemove, onDeleteNotify in simTerrain);
    GONE-1999 the compiled class overrides a slot that retail fills from outside this file's range;
    UNPLACED  the compiled function has no retail address yet; the slot says where it is.
  The slot is the stronger evidence: a vtable slot is fixed by the class declaration, a placement by order is a guess.
  Slot counts that differ (a virtual added or removed in the class or a base) are reported first; slots then shift."""
import csv, os, struct, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
sys.path.insert(0, ROOT + '/scripts')
import obj_externs as oe, calibrate as c

args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
name = args[0]; want = args[1] if len(args) > 1 else ''; show_all = '--all' in sys.argv
obj = name if name.endswith('.obj') else M4 + '/%s.obj' % name
name = os.path.basename(obj)[:-4]

rows = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/tu_report.py', os.path.dirname(os.path.abspath(obj)), '--file', name],
                      capture_output=True, text=True, cwd=ROOT).stdout.splitlines()
placed = {}                                               # symbol[:60] -> (addr or None, how, verdict)
for l in rows[1:]:
    p = l.split()
    if len(p) >= 5 and p[0].startswith('@'):
        placed[p[0]] = (int(p[1], 16), p[2], p[5]) if p[1] != '-' else (None, '', 'UNPLACED')
at = {}                                                   # retail addr -> symbol placed there
for s, (a, how, v) in placed.items():
    if a is not None: at.setdefault(a, s)
own = [a for a, how, v in placed.values() if a is not None and how == 'exact']
lo, hi = (min(own), max(own)) if own else (0, 0)

lens, pubs = oe.layout(obj)
text_at = {o: n for n, (sn, o) in pubs.items() if sn == '_TEXT'}
rtti = {r['name']: r for r in csv.DictReader(open(ROOT + '/tables/rtti_classes_retail.csv'))}
exe = c.load_exe()
u32 = lambda a: struct.unpack('<I', c.retail_bytes(exe, a, 4))[0]

fx = {}
for seg, off, selfrel, kind, tgt, add in oe.fixups(obj):
    if seg.endswith('@3') and seg.startswith('@'): fx.setdefault(seg, {})[off] = (kind, tgt, add)
total = bad = 0
for seg in sorted(fx):
    cls = seg[1:-2].replace('@', '::')
    if want and want not in cls: continue
    if cls not in rtti or not rtti[cls]['vtables']:
        print('%s: no retail RTTI vtable (class absent or renamed in 1999)' % cls); continue
    vt = rtti[cls]['vtables'].split(';')[0]; va = int(vt.split('(')[0], 16); nret = int(vt.split('(')[1].rstrip(')'))
    first = 12 if fx[seg].get(0, ('', '', 0))[1].startswith('@$xt$') else 0
    offs = [o for o in sorted(fx[seg]) if o >= first]
    # The communal holds every sub-table of the class (one per base with virtuals, each after a few non-pointer dwords); the RTTI table
    # counts the first one only. So the count is compared for the first contiguous run, and every slot is compared at its own offset
    # (eighth session: MissionEditor, 178 + 23 slots, was reported as "count differs" although all slots agree).
    run = 0
    while run < len(offs) and offs[run] == first + 4 * run: run += 1
    more = len(offs) - run
    print('%s: vtable %#x, retail %d slots, compiled %d%s%s' % (cls, va, nret, run, ' (+%d in further sub-tables, compared too)' % more if more else '',
          '' if nret == run else '   <-- COUNT DIFFERS in the first table: a virtual was added or removed; later slots shift'))
    for o in offs:
        k = (o - first) // 4
        kind, tgt, add = fx[seg][o]; ra = u32(va + (o - first)); total += 1
        if kind == 'seg' and tgt == '_TEXT':
            sym = text_at.get(add, '_TEXT+%#x' % add); pa, how, verdict = placed.get(sym[:60], (None, '', '?'))
            if pa == ra: tag = 'ok'
            elif pa is None: tag = 'UNPLACED'
            elif not lo <= ra <= hi: tag = 'GONE-1999'
            else: tag = 'MOVED'
            note = 'placed %s (%s, %s)' % ('%#x' % pa if pa else '-', how, verdict)
        else:
            sym = tgt; note = 'inherited/inline'
            tag = 'NEW-1999' if lo <= ra <= hi and lo else 'ok'
        if tag != 'ok': bad += 1
        if tag != 'ok' or show_all:
            there = at.get(ra)
            print('  %-9s slot %2d  retail %#x%s | compiled %s  [%s]' % (tag, k, ra, ' (report has %s there)' % there[:44] if there and there[:60] != sym[:60] else '', sym[:70], note))
print('%d slots checked, %d disagree' % (total, bad))
