# gen3.py (pertag2 run, 2026-12-04): like gen2.py, but a class takes its data members from the real class header of the same class
# (stand-in headers skipped: a body is used only when its members' size adds up to the retail size, checked by the compiler through a size typedef).
# Output: recon/include/guiPersTags_p.h and recon/program/code/guiPersTags.cpp; per-class report in tools_pertag/gen3_report.txt.
import re,glob,os,sys
R='/home/olli/claude/transfer/linux_kit/starsiege/'
exec(open(R+'recon/program/tools_pertag/gen2.py').read().split("H=['// Reconstruction")[0])   # names,size,base,order,hs
ovr=dict(l.split() for l in open(R+'recon/program/tools_pertag/hdr_override.txt').read().splitlines() if l.strip())
def bodies(n):
    out=[]
    for fn,t in hs.items():
        if fn=='guiPersTags_p.h': continue
        for m in re.finditer(r'(?:class|struct)\s+%s\b\s*:\s*(?:public\s+)?([\w:]+)[^{;]*\{'%n,t):
            i=m.end();d=1;j=i
            while d and j<len(t):
                d+= (t[j]=='{')-(t[j]=='}'); j+=1
            out.append((fn,m.group(1),t[i:j-1]))
    return out
def members(body):
    body=re.sub(r'//[^\n]*','',body); body=re.sub(r'/\*.*?\*/','',body,flags=re.S)
    st=[];cur='';d=0;i=0
    while i<len(body):
        ch=body[i]; cur+=ch
        if ch=='{': d+=1
        elif ch=='}':
            d-=1
            if d==0:
                rest=body[i+1:].lstrip()
                if not rest.startswith(';') and not re.match(r'\s*\w[\w\s\*<>:,]*;',rest[:0]):
                    # function body or other brace end without ';'
                    if not re.match(r'(struct|class|enum|union)\b',cur.strip()): st.append(cur.strip());cur=''
        elif ch==';' and d==0: st.append(cur.strip());cur=''
        i+=1
    res=[]
    for s in st:
        s=re.sub(r'\b(public|private|protected)\s*:','',s).strip()
        if not s: continue
        nob=re.sub(r'\{.*\}','',s,flags=re.S)
        if re.match(r'(struct|class|enum|union)\b',s) and '{' in s: res.append(s.rstrip(';').strip()+';'); continue
        if s.startswith('typedef') and '(' not in nob: res.append(s.rstrip(';').strip()+';'); continue
        if '(' in nob or '{' in s or s.startswith(('typedef','friend','static','virtual','DECLARE','using','template')) : continue
        res.append(s.rstrip(';').strip()+';')
    return res
NOPRE=set(open(R+'recon/program/tools_pertag/nopre.txt').read().split()) if os.path.exists(R+'recon/program/tools_pertag/nopre.txt') else set()
def toplevel(fn,names):
    # col-0 struct/class definitions of header fn whose names occur in names: [(name,text)]
    t=hs[fn];out=[]
    for m in re.finditer(r'^struct\s+(\w+)[^{;\n]*\n?\s*\{',t,re.M):
        if m.group(1) not in names: continue
        i=m.end();d=1
        while d: d+=(t[i]=='{')-(t[i]=='}'); i+=1
        if m.group(1) in NOPRE: continue
        if 'virtual' not in t[m.start():i]: out.append((m.group(1),t[m.start():i]+';'))
    return out
PRE={}
rep=[]
mem={}
for n in order:
    cands=bodies(n); pick=None
    pref=ovr.get(n)
    best=-1
    for fn,b,body in cands:
        if b.split('::')[-1]!=base[n]: continue
        ms=members(body); sc=len(ms)+(1000 if fn==pref else 0)
        if ms and sc>best: best=sc;pick=(fn,ms)
    mem[n]=pick
    if pick:
        ids=set(re.findall(r'\w+','\n'.join(pick[1])))-set(order)
        for nm,tx in toplevel(pick[0],ids):
            if nm not in PRE: PRE[nm]=tx
    rep.append('%s %s %s'%(n,pick[0] if pick else '-',len(pick[1]) if pick else 0))
open(R+'recon/program/tools_pertag/gen3_report.txt','w').write('\n'.join(rep)+'\n')
print(sum(1 for v in mem.values() if v),'of',len(order),'with members')
MEM=mem; PAD={}
FWD=['GuiActiveArray','GuiServerInfoList','GuiIRCActiveTextFormat']   # pointer members of earlier classes
# manual member lists (retail descriptor evidence; source named): class -> (source, [members])
MANUAL={'HudButton':('simGuiHudButton_p1.cpp (bool +0x2e0; retail xt 0x4ca0f0 lists no member entries, base SimpleText 0x4bdf88)',['bool produce3DMouseEvents;   // +0x2e0 (name a guess, simGuiHudButton_p1.cpp)'])}
for k,v in MANUAL.items(): mem[k]=v
FB=[]
if os.path.exists(R+'recon/program/tools_pertag/fallback.txt'): FB=open(R+'recon/program/tools_pertag/fallback.txt').read().split()
for n in FB: MEM[n]=None
import json,os
if os.path.exists(R+'recon/program/tools_pertag/pad.json'): PAD=json.load(open(R+'recon/program/tools_pertag/pad.json'))
exec(open(R+'recon/program/tools_pertag/gen3_emit.py').read())
