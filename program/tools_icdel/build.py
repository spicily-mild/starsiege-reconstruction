import glob,os
d=os.path.join(os.path.dirname(os.path.abspath(__file__)),'frags')
head=open(d+'/_head.txt').read()
fr=sorted(glob.glob(d+'/*.frag'),key=lambda f:int(os.path.basename(f).split('.')[0],16))
body=''.join(open(f).read() for f in fr)
out=os.path.join(d,'..','..','code','inputConfigDelegate.cpp')
open(out,'w').write(head+body.rstrip()+'\n\n};\n')
