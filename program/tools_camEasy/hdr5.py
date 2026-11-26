import os,re
p=os.path.join(os.path.dirname(__file__),'..','..','include','simCameraEasy_p.h')
s=open(p).read()
s=re.sub(r"void (tickMode[1-5]+)\(float dt\);",r"void \1();",s)
open(p,'w').write(s)
