# icdel: list, for a retail function, every dynamic_cast target (the push before 0x6a9464) with the tag looked up just before it
import subprocess,sys,re
a,n=sys.argv[1],sys.argv[2]
out=subprocess.run(['.venv/bin/python','-I','scripts/retdis.py',a,n],capture_output=True,text=True).stdout.splitlines()
rt={}
for l in open('tables/rtti_classes_retail.csv'):
    f=l.split(',')
    if f[0].startswith('0x'): rt[int(f[0],16)]=f[1]
tag=None;tgt=None
for l in out:
    m=re.search(r'mov edx, (0x[0-9a-f]+)$',l)
    if m: tag=m.group(1)
    m=re.search(r'push (0x4[0-9a-f]{5})$',l)
    if m and m.group(1)!='0x40bcd0' : tgt=int(m.group(1),16)
    if '0x6a9464' in l:
        print(l.split()[0],'tag',tag,'->',rt.get(tgt,'?'),rt.get(tgt) and hex(tgt))
