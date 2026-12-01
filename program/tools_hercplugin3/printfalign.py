# usage: printfalign.py  (repo root): n-th call of the same named callee in compiled consoleCallback vs retail, offsets and delta
import subprocess, re, sys
c = subprocess.run(['.venv/bin/python','-I','scripts/objdis.py','work/hercplugin3/hercPlugin_p3.obj','@HercPlugin@consoleCallback'],capture_output=True,text=True).stdout.split('\n')
comp=[]
for l in c:
    m=re.match(r'\s*([0-9a-f]+)\s+call .*; -> (\S+)',l)
    if m: comp.append((int(m.group(1),16),m.group(2)))
r=subprocess.run(['.venv/bin/python','-I','scripts/retdis.py','0x4a5268','15432'],capture_output=True,text=True).stdout.split('\n')
ret=[]
for l in r:
    m=re.match(r'([0-9a-f]+)\s+call \S+\s*(?:;\s*(\S+))?',l)
    if m and m.group(2): ret.append((int(m.group(1),16)-0x4a5268,m.group(2)))
for key in sys.argv[1:] or ['CMDConsole::printf']:
    k=re.sub(r'[^A-Za-z]','',key)
    a=[o for o,n in comp if k in re.sub(r'[^A-Za-z]','',n)]
    b=[o for o,n in ret if k in re.sub(r'[^A-Za-z]','',n)]
    print(key,len(a),len(b))
    for i in range(max(len(a),len(b))):
        x=a[i] if i<len(a) else None; y=b[i] if i<len(b) else None
        print(i, hex(x) if x is not None else '-', hex(y) if y is not None else '-', (y-x) if x is not None and y is not None else '')
