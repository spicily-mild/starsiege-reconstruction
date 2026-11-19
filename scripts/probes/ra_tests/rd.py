import re,sys
uses=eval(open(sys.argv[2]).read())
L=open(sys.argv[1]).read().splitlines(); res={}
for i,l in enumerate(L):
    m=re.search(r'mov eax, (0x[0-9a-f]+|\d+)$',l.strip())
    if m and i+2<len(L) and 'mk$qqri' in L[i+1]: res[int(m.group(1),0)]='S' if 'esp' in L[i+2] else 'R'
for u in sorted(set(uses.values())):
    ks=[k for k in sorted(uses) if uses[k]==u]
    print(u, ''.join(res.get(k,'?') for k in ks), ks)
print('registered',sum(v=='R' for v in res.values()),'of',len(res))
