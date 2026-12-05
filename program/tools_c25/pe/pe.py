# usage: pe.py LABEL  (variants defined in VARS: list of (old,new) pairs applied to e8.cpp copy of wpmp)
import subprocess,sys
f='recon/program/code/PlayerManager_c25pe.cpp'
base=open('recon/program/code/PlayerManager_wpmp.cpp').read()
def run(label,pairs):
    s=base
    for o,n in pairs:
        assert s.count(o)>=1,(label,o)
        s=s.replace(o,n,1)
    open(f,'w').write(s)
    r=subprocess.run(['.venv/bin/python','-I','scripts/try_func.py',f,'processEvent','0x41e00c'],capture_output=True,text=True).stdout
    l=[x for x in r.splitlines() if 'DIFF' in x or 'SAME' in x or 'ERROR' in x or 'rror' in x]
    print(label,l[:2],flush=True)
    r=subprocess.run(['.venv/bin/python','-I','scripts/funcdiff.py','work/c25_pe/tf/PlayerManager_c25pe.obj','processEvent','0x41e00c','-s'],capture_output=True,text=True).stdout.splitlines()
    bad=[x for x in r if x[:1] in '!+-' and x[:1].strip()]
    first=[x for x in bad][:1]
    print('   -s diff lines',len(bad),'first',first[:1],flush=True)
    open(f,'w').write(base)
PA='const PlayerAddEvent *ev = (const PlayerAddEvent *) event;'
V={
 'base':[],
 'ref':[(PA,'const PlayerAddEvent &ev = *(const PlayerAddEvent *) event;'),],
}
C='((const PlayerAddEvent *) event)->'
V['u1']=[('rep->team = ev->byteValue;','rep->team = '+C+'byteValue;')]
V['u2']=[('rep->team = ev->byteValue;\n         rep->unknownA8 = ev->value1;\n         rep->unknownAC = ev->value2;','rep->team = '+C+'byteValue;\n         rep->unknownA8 = '+C+'value1;\n         rep->unknownAC = '+C+'value2;')]
V['u3']=V['u2']+[('if (ev->pid != manager->getId())','if ('+C+'pid != manager->getId())')]
V['u4']=V['u3']+[('rep->id = ev->pid;','rep->id = '+C+'pid;'),('strcpy(rep->squad, ev->name2);','strcpy(rep->squad, '+C+'name2);')]
import re
def allpa(pre):
    a=base.index('case PlayerAddEventType:'); b=base.index('case PlayerRemoveEventType:')
    seg=base[a:b]
    new=seg.replace('ev->',C if pre=='c' else 'pev->')
    if pre=='p': new=new.replace(PA,'const PlayerAddEvent *pev = (const PlayerAddEvent *) event;')
    return [(seg,new)]
V['all']=allpa('c')
def kuse(k):
    a=base.index('case PlayerAddEventType:'); b=base.index('case PlayerRemoveEventType:')
    seg=base[a:b]
    parts=seg.split('ev->')
    out=parts[0]
    for i,pp in enumerate(parts[1:]):
        out+=('ev->' if i<k else C)+pp
    return [(seg,out)]
for k in range(1,8): V['k%d'%k]=kuse(k)
R='ClientRep *rep = new ClientRep;'
V['o1']=[(PA+'\n         '+R,R+'\n         '+PA)]
V['o2']=[(PA+'\n         '+R+'\n         rep->score.alloc(numPlayerColumns);\n         rep->id = ev->pid;',R+'\n         rep->score.alloc(numPlayerColumns);\n         '+PA+'\n         rep->id = ev->pid;')]
V['o3']=[(PA+'\n         '+R,'const PlayerAddEvent *ev;\n         '+R+'\n         ev = (const PlayerAddEvent *) event;')]
V['o4']=[(PA+'\n         '+R,'ClientRep *rep;\n         const PlayerAddEvent *ev = (const PlayerAddEvent *) event;\n         rep = new ClientRep;')]
M='mate->unknown20d = true;'
V['m1']=[(M,M+'\n                           mate = mate;')]
V['m2']=[(M,M+'\n                           if (0 && mate) mate = NULL;')]
V['m3']=[(M,M+'\n                           if (mate == mate) mate = mate;')]
V['m4']=[(M,M+'\n                           mate->unknown20d = true; mate->unknown20d = true;')]
for n in (2,3,5,8): V['n%d'%n]=[(M,M+'\n'+'                           mate = mate;'*n)]
MM=V['m1']
LI='const char *names[4] = { "", "squadmate1", "squadmate2", "squadmate3" };'
V['i1']=MM+[(LI,LI+'\n                        i = i;')]
V['i2']=MM+[(LI,'i = i;\n                        '+LI)]
V['i3']=MM+[('mate->assignName(names[i]);','mate->assignName(names[i]);\n                           i = i;')]
V['i4']=MM+[(LI,LI+'\n                        if (i < 0) i = 1;')]
AN='mate->assignName(names[i]);'
V['j1']=MM+[(AN,AN+'\n                           i + 0;')]
V['j2']=MM+[(AN,AN+'\n                           i * 1;')]
V['j3']=MM+[(AN,AN+'\n                           if (i == i) ;')]
V['j4']=MM+[(AN,AN+'\n                           int ci = i; ci = ci;')]
def refv(decl):
    a=base.index('case PlayerAddEventType:'); b=base.index('case PlayerRemoveEventType:')
    seg=base[a:b]
    new=seg.replace('ev->','ev.').replace(PA,decl)
    return MM+[(seg,new)]
V['r1']=refv('const PlayerAddEvent &ev = *(const PlayerAddEvent *) event;')
V['r2']=refv('const PlayerAddEvent &ev = (const PlayerAddEvent &) *event;')
FL='for (int i = 0; i < list.size(); i++)'
V['p3']=MM+[('                  '+FL+'\n                  {\n                     PreLoadEvent *pe = new PreLoadEvent(manager->getId(), list[i]);','                  int i = 0;\n                  while (i < list.size())\n                  {\n                     PreLoadEvent *pe = new PreLoadEvent(manager->getId(), list[i++]);')]
V['p4']=MM+[(FL,'for (int i = 0; i < list.size(); ++i)')]
V['p5']=MM+[(FL,'int i;\n                  for (i = 0; i < list.size(); i++)')]
SF='for (int i = 1; i < 4; i++)'
V['s1']=MM+[(SF,'int i = 1;\n                     i = i;\n                     for (; i < 4; i++)')]
V['s2']=MM+[(SF,'int i;\n                     for (i = 1; i < 4; i++)')]
V['s3']=MM+[(SF,'int i = 1;\n                     for (; i < 4; i++)')]
if __name__=='__main__':
    for k in sys.argv[1:]: run(k,V[k])
