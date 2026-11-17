import sys; sys.path.insert(0,'scripts'); import delink
for n in sys.argv[1:]:
    pe=delink.PE('work/reloc_ctl/L%s/t.exe'%n); order=sorted(pe.reloc_order,key=pe.reloc_order.get)
    pages={}
    for a in order: pages.setdefault(a&~0xfff,[]).append(a)
    for pg in sorted(pages)[:3]:
        l=pages[pg]; runs=[[l[0]]]
        for a in l[1:]:
            (runs.append([a]) if a<runs[-1][-1] else runs[-1].append(a))
        print(n,hex(pg),[(hex(r[0]),hex(r[-1]),len(r)) for r in runs])
