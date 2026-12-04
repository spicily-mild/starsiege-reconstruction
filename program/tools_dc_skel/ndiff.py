"""usage: .venv/bin/python -I recon/program/tools_dc_skel/ndiff.py OBJ RET_LO RET_HI OURS_LO OURS_HI : normalised unified diff of retail range vs our range (jump tables excluded by the caller)."""
import subprocess,re,sys,difflib
r=subprocess.run(['.venv/bin/python','-I','scripts/retdis.py',sys.argv[2],sys.argv[3]],capture_output=True,text=True).stdout.split('\n')
o=subprocess.run(['.venv/bin/python','-I','recon/program/tools_dc_skel/ours_range.py',sys.argv[1],sys.argv[4],sys.argv[5]],capture_output=True,text=True).stdout.split('\n')
def n(l):
    l=re.sub(r'^\s*[0-9a-f]+\s+','',l); l=l.split(';')[0].strip()
    l=re.sub(r'ebp [-+] 0x[0-9a-f]+','ebp-F',l); l=re.sub(r'\[0\]','[A]',l); l=re.sub(r'0x[0-9a-f]{3,}','A',l); l=l.replace('[A]','[A]'); l=re.sub(r'\b(eax|ecx|edx|al|cl|dl)\b','R',l); return l
a=[n(x) for x in r if x.strip()];b=[n(x) for x in o if x.strip()]
for l in difflib.unified_diff(a,b,lineterm='',n=2): print(l)
