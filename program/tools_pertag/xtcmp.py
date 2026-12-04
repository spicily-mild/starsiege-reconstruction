# xtcmp.py OBJ: compare each @$xt$ type descriptor communal of a guiPersTags object with retail (bytes at the RTTI tpid, fixups masked).
# prints: class | tpid | ours B | retail B (gap to the next tpid) | verdict.  Run: .venv/bin/python -I recon/program/tools_pertag/xtcmp.py OBJ
import sys,os,csv
ROOT='/home/olli/claude/transfer/linux_kit/starsiege'
sys.path.insert(0,ROOT+'/scripts')
import xt_pins as X, obj_externs as oe, calibrate as c
d,secs=c.load_exe(); reg={b:(sz,rp) for b,sz,rp in secs}
def rb(a,n):
    for b,(sz,rp) in reg.items():
        if b<=a<b+sz: return d[rp+a-b:rp+a-b+n]
tp=sorted(set(X.tp.values()))
oe.layout(sys.argv[1]); cb=oe.communal_bytes(sys.argv[1])
ok=0;tot=0;rows=[]
for m in sorted(n for n in oe.layout.communals if n.startswith('@$xt$')):
    cl=X.demangle(m)
    if cl is None or cl not in X.tp: continue
    a=X.tp[cl]; nxt=min([t for t in tp if t>a],default=a)
    bb,mm=cb[m]; r=rb(a,len(bb))
    eq=r is not None and all(i in mm or bb[i]==r[i] for i in range(len(bb)))
    tot+=1; ok+=eq
    first=next((i for i in range(len(bb)) if r is None or (i not in mm and bb[i]!=r[i])),-1)
    rows.append('%-34s %x ours %4d retail<=%4d %s%s'%(cl,a,len(bb),nxt-a,'EXACT' if eq else 'DIFF',' first diff +0x%x'%first if first>=0 else ''))
print('\n'.join(rows)); print('xt exact %d of %d'%(ok,tot))
if len(sys.argv)>2:
    m='@$xt$%d%s'%(len(sys.argv[2]),sys.argv[2]); cl=X.demangle(m); a=X.tp[cl]; bb,mm=cb[m]; r=rb(a,len(bb)+16)
    for i in range(0,len(bb),4):
        o=bb[i:i+4]; t=r[i:i+4]
        print('+%02x ours %s retail %s %s'%(i,o.hex(),t.hex(),'' if (o==t or i in mm) else '<<'))
