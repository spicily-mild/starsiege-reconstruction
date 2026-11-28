"""Disassemble retail code at an address, with known function names as comments.
usage: .venv/bin/python scripts/retdis.py ADDR [NBYTES=0x80 | END] [--big]   (stops after NBYTES; names from tables/function_names_retail.csv)
A second argument greater than ADDR is read as an END address (the form blockmap.py takes); more than 0x10000 bytes needs --big.
Checked 2026-11-28: `0x52c498 0x52c550` and `0x52c498 0xb8` print the same 184 bytes."""
import sys, os, csv, re
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT + '/scripts')
try: import capstone                    # plain python3 has no capstone: run this tool again under .venv (2026-11-28)
except ImportError:
    import os as _os, sys as _sys
    _d = _os.path.dirname(_os.path.abspath(__file__)); _v = [p for p in (_d + '/../.venv/bin/python', _d + '/../../.venv/bin/python') if _os.path.exists(p)]
    if not _v or _sys.prefix != _sys.base_prefix: raise
    _os.execv(_v[0], [_v[0]] + (['-I'] if _sys.flags.isolated else []) + _sys.argv)
import calibrate as c, capstone
if len(sys.argv) < 2 or sys.argv[1] in ('-h', '--help'): print(__doc__); sys.exit(0)
a = int(sys.argv[1], 16); n = int(sys.argv[2], 0) if len(sys.argv) > 2 else 0x80
if n > a: n -= a                      # an END address (blockmap.py's form): 2026-11-28, `retdis.py 0x52c498 0x52c550` printed 42 MB
if n > 0x10000 and '--big' not in sys.argv: sys.exit('retdis.py: %#x bytes asked; more than 0x10000 needs --big (give ADDR NBYTES or ADDR END)' % n)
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
