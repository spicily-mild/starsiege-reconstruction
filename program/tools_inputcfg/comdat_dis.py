"""Disassemble the communal (COMDEF virtual segment) code of an OMF object whose name contains a substring.
usage: .venv/bin/python -I recon/program/tools_inputcfg/comdat_dis.py OBJ SUBSTRING   (inputConfig helper; 1st use: Vector<AxialDefault>::resize)"""
import os, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, R + '/scripts')
import omf, omf_communal as oc
from capstone import Cs, CS_ARCH_X86, CS_MODE_32
d = open(sys.argv[1], 'rb').read(); sub = sys.argv[2]
ext = 0; virt = {}; data = {}
for t, b, _ in omf.records(d):
    if t == 0x8C:
        k = 0
        while k < len(b): n = b[k]; k += 1 + n; _, k = oc._idx(b, k); ext += 1
    elif t == 0xB0:
        for nm, raw, ti in oc._comdef_entries(b): ext += 1; virt[ext] = nm
    elif t in (0xA0, 0xA1):
        i, k = oc._idx(b, 0)
        if i >= 0x4000:
            nm = virt.get(i - 0x4000)
            off = int.from_bytes(b[k:k + 4], 'little') if t == 0xA1 else int.from_bytes(b[k:k + 2], 'little')
            k += 4 if t == 0xA1 else 2
            data.setdefault(nm, []).append((off, b[k:-1]))
md = Cs(CS_ARCH_X86, CS_MODE_32)
for nm, parts in data.items():
    if sub in nm:
        code = b''.join(p[1] for p in sorted(parts))
        print('==', nm, len(code), 'B')
        for ins in md.disasm(code, 0): print('%4x  %s %s' % (ins.address, ins.mnemonic, ins.op_str))
