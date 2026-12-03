"""tv.py VARIANTS [SYM ADDR]: apply each variant block to recon/program/code/vehicle_p2j.cpp, run try_func (strict), print similarity and size; restores the file."""
import sys, subprocess, os, re
R='/home/olli/claude/transfer/linux_kit/starsiege'
F=R+'/recon/program/code/vehicle_p2j.cpp'
vf=sys.argv[1]; sym=sys.argv[2] if len(sys.argv)>2 else 'aiChooseTarget$'; addr=sys.argv[3] if len(sys.argv)>3 else '0x47dae4'
blocks=[];cur=None
for l in open(vf).read().split('\n'):
    if l.startswith('@@ '): cur=[l[3:].strip(),[]]; blocks.append(cur)
    elif cur: cur[1].append(l)
blocks=[(a,'\n'.join(b).strip('\n')) for a,b in blocks]
old=blocks[0][1]; orig=open(F).read()
assert orig.count(old)==1, orig.count(old)
env=dict(os.environ,SS_WORK='work/vehaip2j')
try:
  for lab,txt in blocks:
    t=orig.replace(old,txt) if lab!='old' else orig
    open(F,'w').write(t)
    o=subprocess.run([R+'/.venv/bin/python','-I',R+'/scripts/try_func.py',F,sym,addr],cwd=R+'/work',env=env,capture_output=True,text=True).stdout.split('\n')
    print(lab, o[0], [x for x in o[1:3] if 'compiled' in x or 'rror' in x][:1])
finally:
  open(F,'w').write(orig)
