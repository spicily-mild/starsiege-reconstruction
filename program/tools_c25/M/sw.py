# do switch-case locals share registers by liveness? 6 cases, each one local used 4x (and variants)
import sys
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def U(v,k): return ''.join('g1(%s);'%v for _ in range(k))
def sw(name,ncase,uses,brk=True,loopcase=False):
    s='void %s(int k){switch(k){'%name
    for i in range(ncase):
        s+='case %d:{int v=h(%d);%s%s}'%(i,101+i,U('v',uses),'break;' if brk else '')
    return s+'}}'
fs={'s6_4':sw('s6_4',6,4),'s9_4':sw('s9_4',9,4),'s9_8':sw('s9_8',9,8),'s9_3':sw('s9_3',9,3)}
# same but with a loop pointer-ish in case 3 declared as a plain local used in loop, plus heavy vars in other cases
fs['mix']='void mix(int k){switch(k){case 0:{int a=h(101),b=h(102),c=h(103),d=h(104);'+U('a',6)+U('b',6)+U('c',6)+U('d',6)+'break;}case 1:{int p=h(105);while(cond(0)){'+U('p',2)+'}break;}}}'
out,msg=build('sw',fs)
for k,v in out.items(): print(k,classify(v))
