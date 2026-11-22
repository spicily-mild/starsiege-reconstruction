"""usage: .venv/bin/python -I recon/program/tools_sstimer/datarefs.py LO HI  -- per function (match_status starts) the data addresses (0x6a0000-0x720000) it names.
Helper of the sstimer class run (2026-11-22)."""
import sys, csv, re, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
lo = int(sys.argv[1], 16); hi = int(sys.argv[2], 16)
st = sorted(int(r['addr'], 16) for r in csv.DictReader(open(ROOT + '/tables/match_status.csv')))
st = [a for a in st if lo <= a < hi] + [hi]
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); exe = c.load_exe()
for a, b in zip(st, st[1:]):
    code = c.retail_bytes(exe, a, b - a); refs = set()
    for i in md.disasm(code, a):
        for t in re.findall(r'0x[0-9a-f]{6}', i.op_str):
            v = int(t, 16)
            if 0x6a0000 <= v < 0x720000: refs.add(v)
    print('%x %4d  %s' % (a, b - a, ' '.join('%x' % r for r in sorted(refs))))
