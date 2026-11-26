import os,re
base=os.path.join(os.path.dirname(__file__),'..','..')
p=os.path.join(base,'include','simCameraEasy_p.h')
t=open(p).read()
t=t.replace("   CamAxis ax[6];          // +0x104 .. +0x3d4","   CamAxis ax0, ax1, ax2, ax3, ax4, ax5;   // +0x104, +0x17c, +0x1f4, +0x26c, +0x2e4, +0x35c (six separate constructor calls in retail, not an array)")
open(p,'w').write(t)
for f in ('simCameraEasy.cpp','simCameraEasy_p2.cpp'):
    q=os.path.join(base,'program','code',f)
    s=open(q).read()
    s=re.sub(r"ax\[(\d)\]",r"ax\1",s)
    s=s.replace("ax0.sub_483b04(true, 20.0f, 0, 0)","ax0.sub_483b04(true, 0, 0, 20.0f)")
    open(q,'w').write(s)
