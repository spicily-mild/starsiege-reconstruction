"""Bisect which kept communals of one relink object make ILINK32 give other communals 0 B (pertag7, 2026-12-04, 168th).

usage: .venv/bin/python -I scripts/probes/communal_room_bisect.py LINKDIR OBJ NAMES.json [LO HI]
LINKDIR: a COPY of a relink folder (work/<x>/relink: x.rsp and the objects); OBJ: the object's file name in it (e.g. s568.obj);
NAMES.json: candidate communal names that OBJ keeps. Drops NAMES[LO:HI] from OBJ (scripts/omf_communal.drop_communals: references
go to the other objects' copies), links with `tools/ilink32 @x.rsp` (about 16 s), and prints the room each WATCH descriptor got (map
address of the next symbol minus its own; 0 when another symbol shares its address). The original object is kept as OBJ.orig and restored at the end.
Gate (met 2026-12-04, pertag7): reproduces the 167th result (long form: ArrayCtrl 0 / TickerEntry 0; all 150 dropped: 92 / 108)."""
import sys, os, json, re, shutil, subprocess
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, ROOT + '/scripts'); import omf_communal
WATCH = {'__tpdsc__[SimGui::ArrayCtrl]': 92, '__tpdsc__[Vector<SimGui::GuiTickerControl::TickerEntry*>]': 108}
def room(mapf):
    addr = []; 
    for l in open(mapf, errors='replace'):
        m = re.match(r' 0001:([0-9A-F]{8})\s+(.*)$', l)
        if m: addr.append((int(m.group(1), 16), m.group(2).strip()))
    pos = {n: a for a, n in addr}; al = sorted({a for a, _ in addr})
    out = {}
    for n in WATCH:
        a = pos.get(n)
        out[n] = None if a is None else (0 if sum(1 for x, m in addr if x == a and m != n) else min(x for x in al if x > a) - a)
    return out
def run(d, obj, names):
    o = os.path.join(d, obj)
    if not os.path.exists(o + '.orig'): shutil.copy(o, o + '.orig')
    data = open(o + '.orig', 'rb').read()
    new, dropped = omf_communal.drop_communals(data, names) if names else (data, [])
    open(o, 'wb').write(new)
    for f in os.listdir(d):
        if f.startswith('xrBStarsiege.') or f == 'x.map': os.remove(os.path.join(d, f))
    p = subprocess.run([ROOT + '/tools/ilink32', '@x.rsp'], cwd=d, capture_output=True, text=True)
    err = [l for l in (p.stdout + p.stderr).splitlines() if 'rror' in l][:3]
    r = room(os.path.join(d, 'x.map')) if os.path.exists(os.path.join(d, 'x.map')) else None
    return len(dropped), r, err
if __name__ == '__main__':
    d, obj, nf = sys.argv[1:4]; names = json.load(open(nf))
    lo, hi = (int(sys.argv[4]), int(sys.argv[5])) if len(sys.argv) > 5 else (0, len(names))
    n, r, err = run(d, obj, names[lo:hi])
    shutil.copy(os.path.join(d, obj + '.orig'), os.path.join(d, obj))
    print('dropped %d of [%d:%d]: %s %s' % (n, lo, hi, {k[10:40]: v for k, v in (r or {}).items()}, err))
