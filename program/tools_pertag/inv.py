# inventory of the game-GUI persist-tag file from the retail Ghidra export (pertag run, 2026-12-04)
import re
t=''.join(open('data/ghidra_export_retail/ss_4%s0000.c'%h).read() for h in 'CD')
funcs={}
for m in re.finditer(r'// ==== FUN_(\w+) @ 0x(\w+)\n(?://[^\n]*\n)*?\n?/\*.*?\*/\n(.*?)(?=\n// ==== FUN_)',t,re.S):
    funcs[int(m.group(2),16)]=m.group(0)
print(len(funcs))
thunks=[]
for a,b in funcs.items():
    if 0x4c598c<=a<0x4c5d4c:
        c=re.search(r'\[vtable\] ([\w:<>]+) slot 5',b); d=re.search(r'&DAT_(\w+)',b)
        thunks.append((a,c.group(1),d.group(1)))
init=funcs[0x4c5d4c]
tags={}
for m in re.finditer(r'(?:uRam|_DAT_|DAT_)(\w{8})\s*=\s*(0x[0-9a-f]+);\n\s*(?:uRam|_DAT_|DAT_)(\w{8})\s*=\s*0;',init):
    tags[m.group(1).lower()]=int(m.group(2),16)
sz={};dt={}
for a,b in funcs.items():
    if 0x4ce4ac<=a<0x4d3ef4 or 0x4cad64<=a<0x4ce4ac:
        c=re.search(r'\[vtable\] (?:Persistent::TaggedClass<)?([\w:]+)>? slot (\d+)',b)
        if not c: continue
        s=re.search(r'FUN_\w+\(\w+,\w+,(0x[0-9a-f]+)\)',b)
        if a>=0x4ce4ac and s and c.group(2)=='0' and 'TaggedClass' in b: sz[c.group(1)]=int(s.group(1),16)
        if a<0x4ce4ac: dt[c.group(1)]=a
import json
rows=[]
for a,c,d in thunks:
    # tag object d = static address; data tag field is at d+0x90 (0x6cedd8-0x6ced48)
    tg=tags.get('%08x'%(int(d,16)+0x90))
    s=''.join(chr((tg>>(8*i))&255) for i in range(4)) if tg else '?'
    rows.append((hex(a),c,d,s,sz.get(c),hex(dt[c]) if c in dt else None))
for r in rows: print(*r)
