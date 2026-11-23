# icdel: cut the part files out of the fragments. usage: python3 mkparts.py   (writes recon/program/code/inputConfigDelegate_pN.cpp)
# PARTS: name -> (first, last function address inclusive, extra data fragments)
import glob,os,sys
root=os.path.dirname(os.path.abspath(__file__))
d=root+'/frags'; code=root+'/../code/'
def addr(f): return int(os.path.basename(f).split('.')[0],16)
frags=sorted(glob.glob(d+'/*.frag'),key=addr)
PARTS={
 'p1':(0x547c48,0x548614,[1,2]),
}
for name,(lo,hi,extra) in PARTS.items():
    head=open(root+'/heads/%s.txt'%name).read()
    body=''.join(open(f).read() for f in frags if lo<=addr(f)<=hi or addr(f) in extra)
    open(code+'inputConfigDelegate_%s.cpp'%name,'w').write(head+'\nnamespace SimGui\n{\n\n'+body.rstrip()+'\n\n};\n')
