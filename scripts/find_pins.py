"""After a relink where a swapped file GREW (swap_shift.py: it is the last file at its retail address, the next one is shifted), find the
communals it laid out that retail has elsewhere, and print tools/communal_pins.txt lines for them (HANDOFF_MATCHING.md §8 trap 18).

A communal lands in the FIRST object in link order that defines it, unless a public of that name exists. When retail's copy lies in a
delinked block (anonymous bytes), nothing exports the name, so a swapped object's copy is laid out instead and the object grows.
Candidates: communals of OBJ that no earlier swapped object defines (in link order) and that OBJ does not keep; each is located in
retail by its bytes (fixups masked). A unique hit outside every swapped range -> a pin line; a hit inside a swapped range -> reported
(that is the drop case, handled by delink_retail.py); several or no hits -> reported, not pinned.

usage: .venv/bin/python scripts/find_pins.py OBJNAME [SWAPS=work/m4/all.swaps] [--apply]   (OBJNAME e.g. simev)"""
import os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
M4R = os.environ.get('SS_WORK', 'work/m4').rstrip('/'); M4 = os.path.join(ROOT, M4R)   # per-agent work folder (HARNESS: parallel agents)
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, obj_externs
args = [a for a in sys.argv[1:] if not a.startswith('--')]
if not args: sys.exit(__doc__)
name = args[0]; swf = args[1] if len(args) > 1 else M4 + '/all.swaps'
sw = []
for l in open(swf):
    f = l.split()
    if not f: continue
    t = int(re.search(r'_TEXT=([0-9a-f]+)', l).group(1), 16)
    sw.append((t, f[0]))
sw.sort()
objs = [o for t, o in sw]
me = next(o for o in objs if os.path.basename(o)[:-4].lower() == name.lower())
def comms(o):
    obj_externs.layout(ROOT + '/' + o if not o.startswith('/') else o); return dict(obj_externs.layout.communals)
mine = comms(me); earlier = set()
for o in objs[:objs.index(me)]:
    try: earlier |= set(comms(o))
    except Exception: pass
cand = {n: L for n, L in mine.items() if n not in earlier and L}
# ranges of the swapped objects in retail (from the last relink log, if present)
log = open(M4 + '/all.log', errors='replace').read() if os.path.exists(M4 + '/all.log') else ''
rng = [(int(a, 16), int(b, 16), n) for n, a, b in re.findall(r'^SWAP (\S+?)\.obj: text \[(0x[0-9a-f]+), (0x[0-9a-f]+)\)', log, re.M)]
rng += [(int(a, 16), int(b, 16), n + ' data') for n, a, b in re.findall(r'^SWAP (\S+?)\.obj: text \[[^]]*\) data \[(0x[0-9a-f]+), (0x[0-9a-f]+)\)', log, re.M)]
d, secs = c.load_exe(); reg = {b: (sz, rp) for b, sz, rp in secs}
blob = {0x401000: d[reg[0x401000][1]:reg[0x401000][1] + reg[0x401000][0]], 0x6b4000: d[reg[0x6b4000][1]:reg[0x6b4000][1] + reg[0x6b4000][0]]}
cb = obj_externs.communal_bytes(ROOT + '/' + me)
pins = []
print('%s: %d communals; %d not defined by an earlier swap (candidates)' % (name, len(mine), len(cand)))
for n in sorted(cand):
    bb, mm = cb.get(n, (b'', set()))
    if len(bb) < 24: print('  %-50s %4d B  too short to locate reliably (< 24 B)' % (n[:50], len(bb))); continue
    pat = b''.join(b'.' if i in mm else re.escape(bb[i:i + 1]) for i in range(len(bb)))
    hits = [base + m.start() for base, bl in blob.items() for m in re.finditer(b'(?=' + pat + b')', bl, re.S)]
    inside = [r[2] for h in hits for r in rng if r[0] <= h < r[1]]
    if len(hits) == 1 and not inside: pins.append('%s %x' % (n, hits[0])); st = 'PIN %x' % hits[0]
    elif len(hits) == 1: st = 'in swapped %s (%x): drop case' % (inside[0], hits[0])
    else: st = '%d hits %s' % (len(hits), [hex(h) for h in hits[:4]])
    print('  %-50s %4d B  %s' % (n[:50], len(bb), st))
from collections import Counter
dup = {a for a, k in Counter(p.split()[1] for p in pins).items() if k > 1}   # two names, one address: chance matches, not evidence
if dup: print('not pinned (several names hit the same address): %s' % sorted(dup)); pins = [p for p in pins if p.split()[1] not in dup]
if pins:
    print('\npin lines:'); print('\n'.join(pins))
    if '--apply' in sys.argv:
        have = open(ROOT + '/tools/communal_pins.txt').read() if os.path.exists(ROOT + '/tools/communal_pins.txt') else ''
        new = [p for p in pins if p.split()[0] not in have]
        with open(ROOT + '/tools/communal_pins.txt', 'a') as fh: fh.write(''.join(p + '\n' for p in new))
        print('appended %d to tools/communal_pins.txt' % len(new))
