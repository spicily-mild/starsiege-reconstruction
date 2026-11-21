"""usage (repo root): .venv/bin/python -I recon/program/tools_veh10/datarefs.py START END : per function the data addresses (0x6b0000-0x740000) it references, with the dword at it."""
import sys, os, csv, re, struct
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
            if 0x6b0000 <= v < 0x740000: refs.add(v)
    print('%x %5d  %s' % (a, n, ' '.join('%x' % r for r in sorted(refs))))
