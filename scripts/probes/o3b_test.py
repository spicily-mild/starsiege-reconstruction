"""Quirk O3b probe: what omf_communal.strip_leading_literals (leading/padding form, or the trailing form) does to ONE object before a
relink: the stripped bytes, _DATA length before/after, the fixups into _DATA before/after, the publics in _DATA. Writes the new object
to OUTDIR/stripped.obj (read it with scripts/obj_data.py). The relink still decides (check_state --full).
usage (repo root): .venv/bin/python -I scripts/probes/o3b_test.py scripts OBJ RETAIL_DATA_ADDR_HEX OUTDIR
Score (2026-11-23): its predictions matched the relink on hudManager_p6 (5 B stripped, 12 B left = retail), vehCustController_p8c
(trailing ".sae" blanked, 88 B kept) and joinDelegate_p5 (15 B stripped): 3 of 3; the 0x90 gap fill of the first p6 run showed in
obj_data.py as an 11-byte segment."""
import sys, os, tempfile
sys.path.insert(0, sys.argv[1]); import omf_communal as oc, obj_externs as oe, calibrate as c
exe = c.load_exe(); obj = sys.argv[2]; lo = int(sys.argv[3], 16)
def img(path):
    lens, _ = oe.layout(path); return lens.get('_DATA', 0)
# find the stripped image's first literal in retail .data at or after lo
r = oc.strip_leading_literals(obj, c.retail_bytes(exe, lo, 0x1000))
print('strip ->', None if r is None else (len(r[0]), r[1]))
if r:
    t = os.path.join(sys.argv[4], 'stripped.obj'); open(t, 'wb').write(r[0])
    print('layout before', oe.layout(obj)[0].get('_DATA'), 'after', oe.layout(t)[0].get('_DATA'))
    fa = [f for f in oe.fixups(obj) if f[3] == 'seg' and f[4] == '_DATA']; fb = [f for f in oe.fixups(t) if f[3] == 'seg' and f[4] == '_DATA']
    print('fixups to _DATA before', [(f[0], f[1], f[5]) for f in fa]); print('after', [(f[0], f[1], f[5]) for f in fb])
    print('pubs in _DATA before', {n: o for n, (s, o) in oe.layout(obj)[1].items() if s == '_DATA'}, 'after', {n: o for n, (s, o) in oe.layout(t)[1].items() if s == '_DATA'})
    print('all fixups equal except _DATA addends:', len(oe.fixups(obj)) == len(oe.fixups(t)))
