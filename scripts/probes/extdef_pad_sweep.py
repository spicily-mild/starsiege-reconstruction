"""Sweep the EXTDEF pad of one relink object (quirk L9; omf_communal.pad_externals; 168th, 2026-12-04).

usage: .venv/bin/python -I scripts/probes/extdef_pad_sweep.py LINKDIR OBJ N [N ...]
LINKDIR: a COPY of work/retail_relink (cp -r; x.rsp and the objects); OBJ: the object (e.g. s568.obj; its current bytes are kept as
OBJ.orig on the first run and restored at the end). For each N: append N EXTDEF entries (copies of the object's first external),
hand-link with tools/ilink32 @x.rsp (about 16 s) and print the room the WATCH descriptors got (communal_room_bisect.room).
The swaps line's PADEXT is the pad already inside the relink object plus the N that gives every WATCH entry its full size.
Env PADNAME: the filler name (default: the object's first external). Measured (pertag7): s568 pad 30 then +4, then +10 after header
changes; same result with an unrelated filler name, so the count alone matters. Then compare the hand-linked exe with retail."""
import sys, os, shutil, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); sys.path.insert(0, ROOT + '/scripts/probes')
import omf, omf_communal as C, communal_room_bisect as B
d, obj = sys.argv[1], sys.argv[2]; o = os.path.join(d, obj)
if not os.path.exists(o + '.orig'): shutil.copy(o, o + '.orig')
orig = open(o + '.orig', 'rb').read()
recs = omf.records(orig); last = max(k for k, (t, b, _) in enumerate(recs) if t in (0x8C, 0xB0))
first = next(b[1:1 + b[0]].decode('latin-1') for t, b, _ in recs if t == 0x8C and b)
name = os.environ.get('PADNAME', first)
for n in [int(x) for x in sys.argv[3:]]:
    out = []
    for k, (t, b, _) in enumerate(recs):
        out.append(omf.encode(t, b))
        if k == last and n: out.extend(C._extdef_records([name] * n))
    open(o, 'wb').write(b''.join(out))
    for f in os.listdir(d):
        if f.startswith('xrBStarsiege.') or f == 'x.map': os.remove(os.path.join(d, f))
    p = subprocess.run([ROOT + '/tools/ilink32', '@x.rsp'], cwd=d, capture_output=True, text=True)
    print('+%d EXTDEF' % n, {k[10:40]: v for k, v in B.room(os.path.join(d, 'x.map')).items()},
          [l[:90] for l in p.stdout.splitlines() if 'rror' in l][:2])
shutil.copy(o + '.orig', o)
