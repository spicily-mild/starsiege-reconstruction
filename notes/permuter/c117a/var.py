"""var.py NAME 'old=>new' [file]  : apply replacement to scratch copy of the header (from pristine), run drive."""
import sys,subprocess,shutil
R='/home/olli/claude/transfer/linux_kit/starsiege/'
for f in('simBase.h','aiManeuverEv_p.h','bitset.h'): shutil.copy((R+'recon/include/'+f if f!='bitset.h' else R+'recon/notes/permuter/c117a/bitset_pristine.h'),R+'work/c117a/inc/'+f)
name=sys.argv[1]
for rep in sys.argv[2:]:
    f,o,n=rep.split('|')
    p=R+'work/c117a/inc/'+f; s=open(p).read(); assert o in s,(o); open(p,'w').write(s.replace(o,n))
shutil.copy(R+'work/c117a/inc/aiManeuverEv_p.h',R+'recon/notes/permuter/c117a/%s_ev.h'%name)
shutil.copy(R+'work/c117a/inc/simBase.h',R+'recon/notes/permuter/c117a/%s_simBase.h'%name)
r=subprocess.run(['python3','-I',R+'recon/notes/permuter/c117a/drive.py',name],capture_output=True,text=True).stdout.strip()
print(r); open(R+'recon/notes/permuter/c117a/results.txt','a').write(r+'\n')
