#!/usr/bin/env python3
"""Probe: back-to-back double loads of one member in retail 1.000 (`mov r1,[rb+D]` directly followed by `mov r2,[rb+D]`, r1 != r2):
the places where Borland did NOT unify two reads of the same pointer member, with the function, its status and its file.
usage (repo root): python3 -I scripts/probes/double_loads.py [0xDISP]      all sites, or only those of one displacement
Why (2026-12-02, 147th): retail 0x426ca4 loads Vehicle::def (+0x204) twice in a row and no spelling of ours did. The scan showed
21 sites of that one expression (AI maneuver file 3, Tank file C 5, Herc float file 13: one inline of the 1999 Vehicle header)
and 18 sites inside matched code, whose sources show what makes a double load (two variable-indexed accesses through one pointer
member, 0x42624d; two reference locals from `vec[i]->m`, Tribes fearGuiPopUpMenu 0x4d5d09; a virtual call on a member of a
pointed-to object, Canvas::render 0x5b4a07).
Gate: the two sites known before the scan (0x426d80 in 0x426ca4, 0x426f6c in 0x426e54) are both found: 2 of 2. It reads raw bytes
of the first section, so a pattern inside data between functions can be a false hit (none seen among the 57 of 2026-12-02).
Prints what it leaves out: pairs with displacement under 0x40 or over 0x4000, and pairs whose base register is esp (SIB)."""
import bisect, csv, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
want = int(sys.argv[1], 16) if len(sys.argv) > 1 else None
d = open(ROOT + '/data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; so = pe + 24 + opt
vs, va, rs, ro = struct.unpack_from('<IIII', d, so + 8)
code = d[ro:ro + rs]
rows = sorted((int(r['addr'], 16), r) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv', encoding='utf-8', errors='replace')))
keys = [a for a, _ in rows]
hits, dropped = [], 0
for m in re.finditer(rb'\x8b([\x80-\xbf])(....)\x8b([\x80-\xbf])\2', code, re.S):
    a, b = m.group(1)[0], m.group(3)[0]
    if (a & 7) != (b & 7) or ((a >> 3) & 7) == ((b >> 3) & 7): continue
    disp = struct.unpack('<I', m.group(2))[0]
    if (a & 7) == 4 or disp > 0x4000 or disp < 0x40: dropped += 1; continue
    if want is not None and disp != want: continue
    addr = base + va + m.start()
    r = rows[bisect.bisect_right(keys, addr) - 1][1]
    hits.append((addr, disp, r['addr'], r['status'], r['tu'][:44], r['name'][:44]))
for h in hits: print('0x%x  +0x%-4x in %s  %-9s %s %s' % h)
st = {}
for h in hits: st[h[3]] = st.get(h[3], 0) + 1
print('%d double loads%s: %s; left out: %d pairs (displacement under 0x40 or over 0x4000, or an esp base)' % (len(hits), '' if want is None else ' of +0x%x' % want, ', '.join('%s %d' % kv for kv in sorted(st.items())), dropped))
