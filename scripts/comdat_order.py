"""Order of the communal (virtual segment) functions of a Borland OMF object: COMDEF declaration order and the order of their
first LEDATA record, filtered by a name substring. Use: why ILINK32 lays template instances out in a given order (trap 18,
simInteriorShape's Vector order). usage: python3 -I scripts/comdat_order.py OBJ [SUBSTRING]"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import omf, omf_communal as oc
d = open(sys.argv[1], 'rb').read(); sub = sys.argv[2] if len(sys.argv) > 2 else ''
ext = 0; virt = {}; decl = []; first = []
for t, b, _ in omf.records(d):
    if t == 0x8C:
        k = 0
        while k < len(b): n = b[k]; k += 1 + n; _, k = oc._idx(b, k); ext += 1
    elif t == 0xB0:
        for nm, raw, ti in oc._comdef_entries(b): ext += 1; virt[ext] = nm; decl.append(nm)
    elif t in (0xA0, 0xA1):
        i, _ = oc._idx(b, 0)
        if i >= 0x4000 and virt.get(i - 0x4000) not in first: first.append(virt.get(i - 0x4000))
f = lambda xs: [x for x in xs if x and sub in x]
print('LEDATA order:'); [print('  ', x) for x in f(first)]
print('COMDEF order:'); [print('  ', x) for x in f(decl) if x in first]
