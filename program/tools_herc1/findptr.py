"""herc1 helper: where do dwords equal to the given retail addresses occur in the 1.000 exe (all sections, by VA).
usage (repo root): .venv/bin/python -I recon/program/tools_herc1/findptr.py 0xADDR..."""
import sys, struct
d = open('data/builds/Starsiege_1000_retail.exe', 'rb').read()
pe = struct.unpack_from('<I', d, 0x3c)[0]
n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
secs = []
for i in range(n):
    o = pe + 24 + opt + 40 * i
    vs, va, rs, ro = struct.unpack_from('<IIII', d, o + 8)
    secs.append((va + base, vs, ro, rs))
for a in sys.argv[1:]:
    v = struct.pack('<I', int(a, 16))
    for va, vs, ro, rs in secs:
        i = ro
        while True:
            i = d.find(v, i, ro + min(rs, vs))
            if i < 0: break
            print(a, 'at', hex(va + i - ro)); i += 1
