#!/bin/sh
# icdel: funcdiff of one function: fd.sh Name ADDR [flags]   (Name = the function name part of the mangled symbol, class InputConfigDelegate)
cd /home/olli/claude/transfer/linux_kit/starsiege || exit 1
export SS_WORK=work/icdel SS_SWAPS=work/icdel/swaps.txt
a=$2; n=$1; shift; shift
python3 -I - "$n" "$a" ${@:--s} <<'PY'
import re,sys,subprocess
n,a=sys.argv[1],sys.argv[2]; fl=sys.argv[3:]
d=open('work/icdel/inputConfigDelegate.obj','rb').read()
m=re.findall(rb'@SimGui@InputConfigDelegate@'+n.encode()+rb'\$[A-Za-z0-9_@$]*',d)
s=m[0].decode()
for k in range(len(s),len(n)+30,-1):
    r=subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/icdel/inputConfigDelegate.obj',s[:k],a]+fl,capture_output=True,text=True)
    if 'not found' not in r.stdout+r.stderr:
        print(r.stdout+r.stderr); break
PY
