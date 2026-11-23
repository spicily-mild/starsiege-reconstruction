"""vehcust helper: for each function start in a range, list the dynamic_cast target classes (push 0x4cXXXX / 0x40XXXX before call 0x6a9464)
usage: .venv/bin/python -I recon/program/tools_vehcust/casts.py START END"""
import sys, csv, subprocess, re, os
ROOT = os.getcwd()
rt = {}
for r in csv.reader(open('tables/rtti_classes_retail.csv')):
    try: rt[int(r[0], 16)] = r[1]
    except: pass
a, b = int(sys.argv[1], 16), int(sys.argv[2], 16)
out = subprocess.run(['.venv/bin/python', '-I', 'scripts/retdis.py', hex(a), str(b - a)], capture_output=True, text=True).stdout.splitlines()
pend = []
for l in out:
    m = re.match(r'(\w+)\s+push (0x[0-9a-f]+)$', l)
    if m: pend.append((m.group(1), int(m.group(2), 16)))
    if 'call 0x6a9464' in l:
        t = [x for x in pend[-4:] if x[1] in rt]
        print(l.split()[0], [(hex(x[1]), rt[x[1]]) for x in t])
        pend = []
