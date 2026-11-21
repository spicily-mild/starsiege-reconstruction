"""herc1 helper: raw scan of retail .text for E8/E9 rel32 to the given targets (finds callers inside code the function table lacks).
usage (repo root): .venv/bin/python -I recon/program/tools_herc1/findcall.py 0xADDR..."""
import sys, struct
d = open('data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
vs, va, rs, ro = struct.unpack_from('<IIII', d, pe + 24 + struct.unpack_from('<H', d, pe + 20)[0] + 8)
t = {int(a, 16) for a in sys.argv[1:]}
for i in range(ro, ro + rs - 5):
    if d[i] in (0xe8, 0xe9):
        tgt = (base + va + (i - ro) + 5 + struct.unpack_from('<i', d, i + 1)[0]) & 0xffffffff
        if tgt in t: print(hex(tgt), 'from', hex(base + va + i - ro), 'call' if d[i] == 0xe8 else 'jmp')
