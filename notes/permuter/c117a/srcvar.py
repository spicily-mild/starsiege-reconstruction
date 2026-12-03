"""srcvar.py NAME FILE 'old|new'... : replace in pristine recon source into scratch code copy, run var.py (header pristine), restore after."""
import sys,subprocess,shutil
R='/home/olli/claude/transfer/linux_kit/starsiege/'
name,f=sys.argv[1],sys.argv[2]
s=open(R+'recon/program/code/aiManeuver_%s.cpp'%f).read()
for rep in sys.argv[3:]:
    o,n=rep.split('|'); assert o in s,o; s=s.replace(o,n,1)
open(R+'work/c117a/code/aiManeuver_%s.cpp'%f,'w').write(s)
open(R+'recon/notes/permuter/c117a/%s_%s.cpp'%(name,f),'w').write(s)
print(subprocess.run(['python3','-I',R+'recon/notes/permuter/c117a/var.py',name],capture_output=True,text=True).stdout.strip())
shutil.copy(R+'recon/program/code/aiManeuver_%s.cpp'%f,R+'work/c117a/code/aiManeuver_%s.cpp'%f)
