#!/bin/bash
# c1.sh f1 f2 ... : port_file summary (run from work/, SS_WORK set)
export SS_WORK=work/sn_veh
for f in "$@"; do echo "## $f"; ../.venv/bin/python -I ../scripts/port_file.py recon/program/code/$f.cpp 2>&1 | grep -v "^function" | awk '{print $1,$2,$3,$4,$5,$6,$7,$8}'|cut -c1-150 > sn_veh/new_$f.txt; python3 -I - $f <<'P'
import sys,re
f=sys.argv[1]
b=open('sn_veh/base.txt').read().split('## ')
base=[x for x in b if x.startswith(f+'\n')]
new=open('sn_veh/new_%s.txt'%f).read()
bl=base[0].split('\n',1)[1].strip() if base else '?'
nl=new.strip()
if bl==nl: print('  same as baseline')
else:
    import difflib
    for l in difflib.unified_diff(bl.split('\n'),nl.split('\n'),lineterm='',n=0): print('  '+l)
P
done
