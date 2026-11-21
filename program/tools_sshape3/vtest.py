"""sshape3 helper: try replacements of a text in staticShape_p3.cpp, compile, print funcdiff -S/-s similarity of one function.
usage: vtest.py SYMBOL ADDR OLDFILE NEWFILE [NEWFILE...]   (OLDFILE/NEWFILE hold text; the draft is restored afterwards)"""
import sys, subprocess, shutil
R='/home/olli/claude/transfer/linux_kit/starsiege/'
P=R+'recon/program/code/staticShape_p3.cpp'
sym,addr,old=sys.argv[1:4]
orig=open(P).read()
oldt=open(old).read().rstrip('\n')
assert oldt in orig
for nf in sys.argv[4:]:
    new=open(nf).read().rstrip('\n')
    open(P,'w').write(orig.replace(oldt,new,1))
    subprocess.run(R+'recon/program/tools_sshape3/pf.sh staticShape_p3',shell=True,capture_output=True)
    out=subprocess.run([R+'recon/program/tools_sshape3/fd.sh',sym,addr,'-S'],capture_output=True,text=True).stdout
    import re; m=re.search(r'similarity [0-9.]+%',out); print(nf, m.group(0) if m else out[:200], len(out))
open(P,'w').write(orig)
