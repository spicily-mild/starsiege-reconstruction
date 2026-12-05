# settle C vs W: param tie. f(int p) with p x N uses vs locals a..d x N uses (all overlapping)
import sys
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/C')
from c25lib import *
def mk(n, extra):
    u=lambda v,k: ''.join('g1(%s);'%v for _ in range(k))
    return 'void f%d(int p){int a=h(101),b=h(102),c=h(103),d=h(104);%s%s%s%s%s}'%(n,u('a',n),u('b',n),u('c',n),u('d',n),u('p',n+extra))
fs={}
for n,e in [(4,0),(4,1),(5,0),(5,1),(6,0),(6,1)]:
    fs['f%d_%d'%(n,e)]=mk(n,e).replace('f%d('%n,'f%d_%d('%(n,e))
out,msg=build('contra',fs)
for k,v in out.items():
    print(k, classify(v), '| p:', [l.strip() for l in v.splitlines()[1:5]])
