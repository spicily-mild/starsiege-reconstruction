"""wf_tagged: list the communals (COMDEF virtual segments) of an OMF object with length and LEDATA hex.
usage: .venv/bin/python -I recon/program/tools_wf_tagged/comm_bytes.py OBJ [SUBSTR]   (fixup bytes are NOT masked: read with the retail hex beside it)"""
import os, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, ROOT + '/scripts')
import omf, obj_externs as oe
d = open(sys.argv[1], 'rb').read(); sub = sys.argv[2] if len(sys.argv) > 2 else ''
names = []; ext = 0; virt = {}; data = {}
for t, b, _ in omf.records(d):
    if t == 0x8C:
        ext += len(oe._names(b))
    elif t == 0xB0:
        for nm, dt, L in oe._comdefs(b): ext += 1; virt[ext] = (nm, L); names.append(ext)
    elif t in (0xA0, 0xA1):
        i, k = oe._idx(b, 0)
        if i >= 0x4000:
            off = int.from_bytes(b[k:k + 2], 'little'); data.setdefault(i - 0x4000, bytearray())
            data[i - 0x4000][off:off + len(b) - k - 3] = b[k + 2:-1]
for n, (nm, L) in virt.items():
    pass
for e in names:
    nm, L = virt[e]
    if sub in nm: print(nm, L, bytes(data.get(e - min(names) + 1, b'')).hex())
