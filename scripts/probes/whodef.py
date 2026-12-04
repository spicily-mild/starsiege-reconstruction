"""whodef.py LINKDIR NAME...: per object of LINKDIR/x.rsp, the record kinds (0x8c EXTDEF, 0x90 PUBDEF, 0xb0 COMDEF) that hold each NAME (168th, pertag7). Run from the repo root with .venv/bin/python -I."""
import sys,os; sys.path.insert(0,'scripts'); import obj_externs as X
D=sys.argv[1]; names=sys.argv[2:]
rsp=[l.strip().rstrip('+') for l in open(D+'/x.rsp')]
objs=[l.split()[-1] if l.startswith('-L') else l for l in rsp if l.endswith('.obj')]
def recs(b):
    k=0
    while k<len(b):
        t=b[k]; n=int.from_bytes(b[k+1:k+3],'little'); yield t,b[k+3:k+3+n-1]; k+=3+n
for i,o in enumerate(objs):
    p=D+'/'+o
    if not os.path.exists(p): continue
    b=open(p,'rb').read()
    if not any(n.encode() in b for n in names): continue
    for t,body in recs(b):
        for n in names:
            nb=bytes([len(n)])+n.encode()
            if nb in body: print(i,o,hex(t),n[:60])
