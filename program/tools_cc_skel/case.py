#!/usr/bin/env python3
"""Retail disassembly of one consoleCallback case with its string literals and callee names (cc_skel, 2026-12-03).
usage (repo root): .venv/bin/python -I recon/program/tools_cc_skel/case.py ORDER [ORDER...]   (ORDER = source order 1..159 of the CSV)"""
import csv, os, re, subprocess, sys
R = os.path.abspath(os.path.dirname(__file__) + '/../../..')
rows = {int(r['source_order(address order)']): r for r in csv.DictReader(open(R + '/recon/notes/fearplug_cases_2026-12-03.csv'))}
exe = open(R + '/data/builds/Starsiege_1000_retail.exe', 'rb').read()
import struct
pe = struct.unpack_from('<I', exe, 0x3c)[0]; ns = struct.unpack_from('<H', exe, pe + 6)[0]; so = pe + 24 + struct.unpack_from('<H', exe, pe + 20)[0]
secs = [struct.unpack_from('<IIII', exe, so + 40 * i + 8) for i in range(ns)]
def s(va):
    for vs, rva, rs, ro in secs:
        a = va - 0x400000
        if rva <= a < rva + max(vs, rs):
            o = ro + a - rva; e = exe.index(b'\0', o); t = exe[o:e]
            return t.decode('latin1') if 0 < len(t) < 200 and all(32 <= c < 127 or c in (9, 10) for c in t) else None
for o in map(int, sys.argv[1:]):
    r = rows[o]; k = list(r.keys())
    print('=== order %d %s ids %s start %s %s B' % (o, r[k[1]], r[k[0]], r[k[3]], r[k[4]]))
    out = subprocess.run([R + '/.venv/bin/python', '-I', R + '/scripts/retdis.py', r[k[3]], str(int(r[k[4]]))], capture_output=True, text=True).stdout
    for l in out.splitlines():
        m = re.search(r'(?:push|mov \w+,) (0x6[0-9a-f]{5})$', l)
        a = s(int(m.group(1), 16)) if m else None
        print(l[2:] if False else l + ('   ; "%s"' % a.replace('\n', '\\n') if a else ''))
