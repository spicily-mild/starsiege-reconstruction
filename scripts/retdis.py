"""Disassemble retail code at an address, with known function names as comments.
usage: .venv/bin/python scripts/retdis.py ADDR [NBYTES=0x80]   (stops after NBYTES; names from tables/function_names_retail.csv)"""
import sys, os, csv, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
import calibrate as c, capstone
a = int(sys.argv[1], 16); n = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x80
names = {int(r['addr'], 16): r['best_name'] for r in csv.DictReader(open(ROOT + '/tables/function_names_retail.csv')) if r['best_name']}
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); b = c.retail_bytes(c.load_exe(), a, n); o = 0
import signal; signal.signal(signal.SIGPIPE, signal.SIG_DFL)      # `| head` closes the pipe: end quietly (2026-11-25)
while o < len(b):
    got = list(md.disasm(b[o:], a + o))
    if not got: print('%x  db %#x' % (a + o, b[o])); o += 1; continue
    for i in got:
        x = ''.join('  ; ' + names[int(t, 16)] for t in re.findall(r'0x[0-9a-f]+', i.op_str) if int(t, 16) in names)
        print('%x  %s %s%s' % (i.address, i.mnemonic, i.op_str, x))
    o = got[-1].address + got[-1].size - a
