#!/usr/bin/env python3
"""Scout 2026-12-03: case table of ESBasePlugin::consoleCallback 0x4afd38 (map of 2026-11-30) + Tribes lookup (addCommand names, string prefixes)."""
import re,csv,sys
MAP='recon/notes/switch_maps_2026-11-30/ESBasePlugin_0x4afd38.txt'
TR=open('tribes/program/code/FearPlugin.cpp',encoding='latin1').read()
trl=TR.split('\n')
# addCommand names -> function
cmds={}
for m in re.finditer(r'addCommand\(\s*\w+\s*,\s*"([^"]+)"\s*,\s*(\w+)',TR):
    cmds.setdefault(m.group(1).split('::')[-1].lower(),[]).append(m.group(2))
# function line spans
fn={}
starts=[(i,m.group(1)) for i,l in enumerate(trl) for m in [re.match(r'static const char \*(c_\w+)\(',l)] if m]
for k,(i,n) in enumerate(starts):
    end=starts[k+1][0] if k+1<len(starts) else len(trl)
    fn[n]=(i+1,end-i)
import sys,struct
sys.path.insert(0,'scripts')
import calibrate as c
TB=struct.unpack('<167I',c.retail_bytes(c.load_exe(),0x4afe7d,167*4))
ADDRS=sorted(set(TB))
rows=[]
for l in open(MAP):
    m=re.match(r'^(\d+(?:,\d+)*)\s+(\S.*?)\s{2,}(\d+)\s+(\d+)\s+(.*)$',l.rstrip('\n'))
    if not m: continue
    vals,name,size,tot,rest=m.groups()
    callees,_,strs=rest.partition(' | ')
    strl=re.findall(r'"([^"]*)"',strs)
    v0=int(vals.split(',')[0]); a=TB[v0]; nx=[x for x in ADDRS if x>a][0]; size=str(nx-a); start=a
    tn=cmds.get(name.lower(),[])
    hit='name' if tn else ''
    if not tn:
        for s in strl:
            s=s.replace('\\OV','')
            if len(s)>=8 and s in TR:
                hit='string'; break
    # which c_ function holds the first matching string
    tf=''
    for nm in tn[:1]: tf=nm
    rows.append([vals,name,'0x%x'%start,size,tot,callees.strip(),'|'.join(strl),hit,tf,fn.get(tf,('',''))[0],fn.get(tf,('',''))[1]])
w=csv.writer(open('recon/notes/fearplug_cases_2026-12-03.csv','w',newline=''))
w.writerow(['case_values','command_1000_name_from_init','source_order(address order)','retail_start','bytes','running_total_in_value_order(map of 2026-11-30)','callees','strings','tribes_hit(name=addCommand same name, string=literal found in Tribes FearPlugin.cpp)','tribes_function','tribes_line','tribes_lines'])
rows.sort(key=lambda r:int(r[2],16))
for i,r in enumerate(rows): r.insert(2,i+1)
w.writerows(rows)
n=len(rows);print(n,'rows; name hits',sum(r[8]=='name' for r in rows),'string hits',sum(r[8]=='string' for r in rows))
print('bytes name-hit',sum(int(r[4]) for r in rows if r[8]=='name'),'string-hit',sum(int(r[4]) for r in rows if r[8]=='string'),'none',sum(int(r[4]) for r in rows if not r[8]))
