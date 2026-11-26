import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=s.replace("void tick();","void tick(float dt);")
s=re.sub(r"void (tickMode\w+)\(\);",r"void \1(float dt);",s)
open(p,'w').write(s)
