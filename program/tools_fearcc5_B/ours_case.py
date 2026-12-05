# usage (repo root): .venv/bin/python -I recon/program/tools_fearcc5_B/ours_case.py OBJ VALUE
# Prints our compiled case VALUE of consoleCallback (offsets relative to the case start, fixup sites marked).
# Reuses scripts/switch_cases.py's parsing; read-only.
import sys, struct
args = sys.argv[1:]
sys.path.insert(0, 'scripts')
sys.argv = ['x']
import switch_cases as sc
c = sc.c
obj, val = args[0], int(args[1])
pubs, segs, fix, names = c.parse_omf(obj)
ti = [si for si, sn in names.items() if sn == '_TEXT'][0]
seg = bytes(segs[ti])
lst = sorted((o, n) for n, (s, o) in pubs.items() if s == ti)
k, off, nm = [(k, o, n) for k, (o, n) in enumerate(lst) if '@consoleCallback' in n][0]
end = lst[k + 1][0] if k + 1 < len(lst) else len(seg)
cins = list(sc.MD.disasm(seg[off:end], off))
ctab, ccases, cdef, cb = sc.find_switch(cins, lambda x: struct.unpack_from('<I', seg, x)[0])
cbod = sc.bodies(ccases, ctab, off, end)
a = ccases[val]
b, f = cbod[a]
fx = fix[ti]
for i in sc.MD.disasm(seg[b:f], b):
    m = ' ; fixup' if any(x in fx for x in range(i.address, i.address + i.size)) else ''
    print('%5x %s %s%s' % (i.address - b, i.mnemonic, i.op_str, m))
