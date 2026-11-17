"""Write an analysis-only copy of the exe in which every .text byte outside a listed function
is replaced by 0x90 (NOP). Inline jump tables and RTTI records then no longer desync a linear
disassembly (objdump), so every function start lands on an instruction boundary.
usage: python3 -I make_codeonly_exe.py <exe> <function_list.csv> <out.exe>
The output is for disassembly only; never run it."""
import sys, csv, struct
exe, fl, outp = sys.argv[1:4]
d = bytearray(open(exe, 'rb').read())
pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]
opt = struct.unpack_from('<H', d, pe + 20)[0]; ib = struct.unpack_from('<I', d, pe + 52)[0]
for i in range(n):
    o = pe + 24 + opt + 40 * i
    if d[o:o + 5] == b'.text':
        vs, va, rs, raw = struct.unpack_from('<IIII', d, o + 8); break
lo, hi = ib + va, ib + va + min(vs, rs)
keep = bytearray(hi - lo)
for r in csv.DictReader(open(fl)):
    s = int(r['start'], 16); e = int(r['end'], 16)
    for a in range(max(s, lo), min(e, hi)): keep[a - lo] = 1
nfill = 0
for k in range(hi - lo):
    if not keep[k]: d[raw + k] = 0x90; nfill += 1
open(outp, 'wb').write(d); print('filled', nfill, 'bytes')
