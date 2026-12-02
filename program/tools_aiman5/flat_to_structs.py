# one-off (lead, 2026-12-02, AI pilot run 1b): the flat members of Navigator -> ten member structs; code tokens only (comments and strings stay)
import re,glob,sys
G={'self':"vehicle unk10 unk14 f18 f1c f20 f24 f28 f2c f30 f34 f38 f3c f40",
   'goal':"pos44 unk50 unk54 pos58 unk64 unk68 unk6c unk70 unk74",
   'tgt':"target target7c pos80 unk8c unk90 unk94 zone98 unk9c unk9e unk9f",
   'avoid':"unkA0 unkA4 unkA8 unkAc unkB0 unkB4 unkB6 unkB8 unkBC unkC4 unkC8 unkCc unkD4 unkD8",
   'man':"maneuver unkE8 unkFc",
   'st100':"unk100 unk168 unk16c",
   'st170':"f170 unk178",
   'st17c':"f17c unk190",
   'fl194':"unk194 unk195 unk196 unk197",
   'fl198':"unk198 unk199"}
M={n:g for g,v in G.items() for n in v.split()}
tok=re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|(?<![\w.])(?<!->)('+'|'.join(sorted(M,key=len,reverse=True))+r')\b',re.S)
def conv(s):
    n=[0]
    def f(m):
        if m.group(1) is None: return m.group(0)
        n[0]+=1; return M[m.group(1)]+'.'+m.group(1)
    return tok.sub(f,s),n[0]
if __name__=='__main__':
    for f in sys.argv[1:]:
        s=open(f).read(); t,n=conv(s)
        if n: open(f,'w').write(t)
        print('%-22s %d'%(f.split('/')[-1],n))
