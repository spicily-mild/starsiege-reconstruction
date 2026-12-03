"""c117a driver: python3 drive.py LABEL  -- compiles scratch sources in work/c117a/code with scratch inc (work/c117a/inc first), prints strict/-S per target."""
import sys, os, subprocess, re
ROOT='/home/olli/claude/transfer/linux_kit/starsiege'; sys.path.insert(0,ROOT+'/scripts')
import calibrate as c
orig=c.glob_inc; c.glob_inc=lambda: [ROOT+'/work/c117a/inc']+orig()
T=[('p44','sub_42af98','0x42af98'),('p45','','0x42cb64'),('p46','','0x42a890'),('p33','','0x429e54'),('p32','','0x42923c'),('p34','','0x42b460')]
import glob
res=[]
for name,sym,addr in T:
    src=ROOT+'/work/c117a/code/aiManeuver_%s.cpp'%name
    obj=c.compile_at(src,ROOT+'/work/c117a/obj',c.BASE)
    if not obj: print(name,'COMPILE-ERROR'); continue
    # symbol: first function symbol containing the address's function; get from header comment? use sym map
    out=[]
    for fl in ([],['-S']):
        p=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/funcdiff.py',obj,'sub_'+addr[2:],addr]+fl,capture_output=True,text=True)
        s=p.stdout+p.stderr; m=re.search(r'similarity ([\d.]+)%',s)
        out.append(m.group(1) if m else ('100' if 'identical' in s else '?'))
    res.append('%s %s/%s'%(name,out[0],out[1]))
print(sys.argv[1],' | '.join(res))
