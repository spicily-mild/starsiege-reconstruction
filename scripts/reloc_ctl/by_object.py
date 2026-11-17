import sys,re,bisect; sys.path.insert(0,'scripts'); import delink
N={1:3,2:9,3:5,4:13,5:7}
for n in sys.argv[1:]:
    W='work/reloc_ctl/L%s/'%n
    pe=delink.PE(W+'t.exe'); order=sorted(pe.reloc_order,key=pe.reloc_order.get)
    st={}
    for l in open(W+'t.map',errors='ignore'):
        m=re.match(r'\s*0001:([0-9A-F]{8})\s+_?f(\d)_%s\b'%'0',l)
        if m: st[int(m.group(2))]=0x401000+int(m.group(1),16)
    items=sorted((v,k) for k,v in st.items()); starts=[v for v,k in items]
    last=items[-1]; endcode=last[0]+N[last[1]]*0x28+0x30
    out=[]
    for a in order:
        if a<0x401108: k='c0'
        elif a>=endcode and a<0x40b000: k='R'
        elif a>=0x40b000: k='D'
        else: k=items[bisect.bisect_right(starts,a)-1][1]
        if not out or out[-1][0]!=k: out.append([k,0])
        out[-1][1]+=1
    print(n,'order of objs by address:',[k for v,k in items],'end',hex(endcode));print(' ',' '.join('%s:%d'%tuple(x) for x in out))
