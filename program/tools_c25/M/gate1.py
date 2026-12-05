# GATE round 1: 10 new functions; PRED written before compile (predictions1.txt saved first, see file)
import sys, json
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
H=HDR+'extern void gp(int*);\n'
def U(v,k): return ''.join('g1(%s);'%v for _ in range(k))
def defs(ids): return 'int '+','.join('%s=h(%d)'%(chr(97+i),x) for i,x in enumerate(ids))+';'
T={}
T['F1']='void F1(){'+defs([101,102,103,104,105])+U('a',6)+U('b',5)+U('c',4)+U('d',3)+U('e',2)+'}'
T['F2']='void F2(){'+''.join('{int %s=h(%d);%s}'%(chr(97+i),101+i,U(chr(97+i),3)) for i in range(6))+'}'
T['F3']='void F3(){'+defs([101,102,103,104,105])+U('a',3)+'while(cond(0)){'+U('b',2)+'}'+U('c',4)+U('d',4)+U('e',5)+'}'
T['F4']='void F4(){'+defs([101,102,103,104,105])+'if(cond(0)){'+U('a',3)+'}'+U('b',3)+U('c',3)+U('d',3)+U('e',3)+'}'
T['F5']='void F5(){'+defs([101,102,103,104,105])+'if(cond(0)){'+U('a',3)+'}else{'+U('b',3)+'}'+U('c',3)+U('d',3)+U('e',3)+'}'
T['F6']='void F6(int p){'+defs([101,102,103,104])+U('a',5)+U('b',5)+U('c',5)+U('d',5)+U('p',6)+'}'
T['F7']='void F7(){'+defs([101,102,103,104,105,106])+'gp(&a);'+U('a',8)+U('b',3)+U('c',3)+U('d',3)+U('e',3)+U('f',3)+'}'
T['F8']='void F8(){'+defs([101,102,103,104,105,106])+'while(cond(0)){while(cond(1)){'+U('a',1)+'}'+U('b',2)+'}'+U('c',4)+U('d',4)+U('e',4)+U('f',4)+'}'
T['F9']='void F9(){int z=h(101),y=h(102);int a=h(103),b=h(104),c=h(105);'+U('a',4)+U('b',4)+U('c',4)+'int d=h(106),e=h(107),f=h(108);'+U('d',4)+U('e',4)+U('f',4)+U('z',5)+U('y',5)+'}'
# F9 ids: z101 y102 a103 b104 c105 d106 e107 f108; defs() names a.. so rename
T['F9']=T['F9'].replace('int a=h(103),b=h(104),c=h(105);','int a=h(103),b=h(104),c=h(105);')
T['F10']='void F10(){'+defs([101,102,103,104,105,106])+'if(cond(a)&&cond(a)&&cond(a)){'+U('b',3)+'}else g1(0);g1(cond(0)?c:c);'+U('d',4)+U('e',4)+U('f',3)+'}'
if __name__=='__main__':
    pred=json.load(open('/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/M/predictions1.json'))
    out,msg=build('gate1',T,H)
    if msg.strip(): print(msg[:500])
    tot=0
    for k,v in out.items():
        got={str(i):('R' if s.startswith('R') else 'S') for i,s in classify(v).items()}
        ok=got==pred[k]; tot+=ok
        print(k,'OK ' if ok else 'BAD',got,'' if ok else 'pred '+str(pred[k]))
    print('SCORE',tot,'of',len(T))
