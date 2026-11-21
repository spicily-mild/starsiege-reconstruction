"""usage (repo root): .venv/bin/python -I recon/program/tools_veh10/litmap.py START END : per function the string literals (data 0x6c0000-0x6d0000 that start with a printable string) it references, with address and text."""
import sys, os, csv, re
sys.path.insert(0, os.getcwd() + '/scripts')
import calibrate as c, capstone
lo, hi = int(sys.argv[1], 16), int(sys.argv[2], 16)
exe = c.load_exe()
fns = sorted((int(r['addr'], 16), int(r['size'])) for r in csv.DictReader(open('tables/match_status.csv')) if lo <= int(r['addr'], 16) < hi)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for a, n in fns:
    code = c.retail_bytes(exe, a, n); refs = set()
    for i in md.disasm(code, a):
        for m in re.findall(r'0x[0-9a-f]{6}', i.op_str):
            v = int(m, 16)
            if 0x6c0000 <= v < 0x6d0000:
                b = c.retail_bytes(exe, v, 40).split(b'\0')[0]
                if len(b) >= 2 and all(32 <= x < 127 for x in b): refs.add((v, b.decode()))
    if refs: print('%x %5d  %s' % (a, n, '  '.join('%x:%r(end %x)' % (v, t, v + len(t) + 1) for v, t in sorted(refs))))
