# local variant runner without the check_state lock: runvar.py FILE VARIANTS (same format as try_variants.py), prints the onRender row per variant
import re,subprocess,sys,os
f,v=sys.argv[1],sys.argv[2]; pat=sys.argv[3] if len(sys.argv)>3 else 'onRender'
orig=open(f).read(); blocks=[]; cur=None
for line in open(v).read().split('\n'):
    if line.startswith('@@ '): cur=[line[3:].strip(),[]]; blocks.append(cur)
    elif cur: cur[1].append(line)
blocks=[(l,'\n'.join(b).strip('\n')) for l,b in blocks]; old=blocks[0][1]
assert orig.count(old)==1
try:
    for l,t in blocks:
        open(f,'w').write(orig.replace(old,t))
        r=subprocess.run(['../.venv/bin/python','-I','../scripts/port_file.py','simGuiHeadAnimate','--all'],cwd='work',capture_output=True,text=True).stdout
        rows=[x for x in r.split('\n') if re.search(pat,x) or 'COMPILE' in x]
        print(l,'|',(rows[0][:150] if rows else r[:150]))
finally: open(f,'w').write(orig)
