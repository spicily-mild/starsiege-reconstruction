# usage: tv.py VARIANTS_FILE REGEX  -- own try_variants (no check_state lock); applies each variant to simGuiButton.cpp, builds, prints rows matching REGEX
import sys,re,subprocess,os
R='/home/olli/claude/transfer/linux_kit/starsiege'
F=R+'/recon/program/code/simGuiButton.cpp'
txt=open(sys.argv[1]).read()
rx=sys.argv[2]
blocks=re.split(r'^@@ ',txt,flags=re.M)[1:]
bl=[(b.split('\n',1)[0].strip(),b.split('\n',1)[1]) for b in blocks]
old=bl[0][1]
orig=open(F).read()
assert orig.count(old)==1,'old snippet count %d'%orig.count(old)
env=dict(os.environ,SS_WORK='work/button',SS_SWAPS='work/button/swaps.txt')
try:
    for lab,new in bl:
        open(F,'w').write(orig.replace(old,new))
        out=subprocess.run(['../.venv/bin/python','-I','../scripts/port_file.py','simGuiButton'],cwd=R+'/work',env=env,capture_output=True,text=True).stdout
        rows=[l[:170] for l in out.splitlines() if re.search(rx,l)]
        print('==',lab); print('\n'.join(rows) or out[:300])
finally:
    open(F,'w').write(orig)
