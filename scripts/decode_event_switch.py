"""Decode which handler a processEvent override runs for each SimEvent type.
Concretely executes the compiler's compare chain / jump table with the event type in the
register, then reports the first call in the case block.
usage: python3 -I scripts/decode_event_switch.py out <func_hex>[:Class] ...  -> out/event_dispatch.csv (appends)"""
import sys,re,struct,subprocess,csv,os
out=sys.argv[1]
d=open('bin/Starsiege_1004.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]; ib=struct.unpack_from('<I',d,pe+52)[0]
secs=[]
for i in range(n):
    o=pe+24+opt+40*i; vs,va,_,raw=struct.unpack_from('<IIII',d,o+8); secs.append((ib+va,vs,raw))
def rd(a):
    for b,vs,raw in secs:
        if b<=a<b+vs: return struct.unpack_from('<I',d,raw+a-b)[0]
cache={}
def ins_at(a):
    if a not in cache:
        o=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn',f'--start-address={a:#x}',f'--stop-address={a+64:#x}','bin/Starsiege_1004.codeonly.exe'],capture_output=True,text=True).stdout
        L=[]
        for l in o.split('\n'):
            m=re.match(r'\s+([0-9a-f]+):\s+(.*)',l)
            if m: L.append((int(m.group(1),16),m.group(2).strip()))
        cache[a]=L
    return cache[a]
types={int(r['type_hex'],16):r['class'] for r in csv.DictReader(open(f'{out}/event_types.csv'))}
best={r['addr']:r['best_name'] for r in csv.DictReader(open(f'{out}/function_names_master.csv'))}
S=lambda x:x-(1<<32) if x&0x80000000 else x
def run(func,t):
    L=ins_at(func); reg=None; a=None
    # find load of type
    pc=func; steps=0
    while steps<400:
        steps+=1
        L=ins_at(pc)
        if not L: return None
        a,ins=L[0]; nxt=L[1][0] if len(L)>1 else a+1
        m=re.match(r'mov\s+(e[a-z]{2}),DWORD PTR \[e[a-z]{2}\+0x4\]$',ins)
        if reg is None:
            if m: reg=m.group(1); val=t; flags=None
            pc=nxt; continue
        m=re.match(r'(cmp|sub|add)\s+(e[a-z]{2}),(0x[0-9a-f]+)$',ins)
        if m and m.group(2)==reg:
            imm=int(m.group(3),16); op=m.group(1)
            if op=='cmp': res=(val-imm)&0xffffffff; flags=(val,imm)
            elif op=='sub': res=(val-imm)&0xffffffff; flags=(val,imm); val=res
            else: res=(val+imm)&0xffffffff; flags=(val,(-imm)&0xffffffff); val=res
            pc=nxt; continue
        m=re.match(r'(dec|inc)\s+(e[a-z]{2})$',ins)
        if m and m.group(2)==reg:
            imm=1 if m.group(1)=='dec' else 0xffffffff
            flags=(val,imm); val=(val-imm)&0xffffffff; pc=nxt; continue
        m=re.match(r'(j[a-z]+)\s+0x([0-9a-f]+)$',ins)
        if m and flags is not None:
            x,y=flags; j=m.group(1); tgt=int(m.group(2),16)
            c={'je':x==y,'jne':x!=y,'jg':S(x)>S(y),'jge':S(x)>=S(y),'jl':S(x)<S(y),'jle':S(x)<=S(y),
               'ja':x>y,'jae':x>=y,'jb':x<y,'jbe':x<=y,'jmp':True}.get(j)
            if c is None: return ('?',a)
            pc=tgt if c else nxt; continue
        m=re.match(r'jmp\s+DWORD PTR \[(e[a-z]{2})\*4\+0x([0-9a-f]+)\]$',ins)
        if m and m.group(1)==reg:
            pc=rd(int(m.group(2),16)+4*val); continue
        if re.match(r'mov\s+(e[a-z]{2}),(e[a-z]{2})$',ins) and ins.endswith(','+reg):
            reg=ins.split()[1].split(',')[0]; pc=nxt; continue
        if ins.startswith('jmp 0x') or re.match(r'jmp\s+0x',ins):
            pc=int(ins.split()[-1],16); continue
        return pc
    return None
def firstcall(a):
    pc=a
    for _ in range(20):
        L=ins_at(pc)
        for x,ins in L:
            if ins.startswith('call'):
                tg=ins.split(None,1)[1]; return tg+(' '+best.get(tg,'') if best.get(tg) else '')
            if ins.startswith('jmp') or ins.startswith('ret'): return ''
        pc=L[-1][0]
    return ''
path=f'{out}/event_dispatch.csv'; new=not os.path.exists(path)
with open(path,'a',newline='') as fh:
    w=csv.writer(fh)
    if new: w.writerow(['class','processEvent','event_type','event_class','case_addr','first_call'])
    for spec in sys.argv[2:]:
        f,_,cl=spec.partition(':'); f=int(f,16)
        dflt=run(f,0xdead)
        for t in sorted(types):
            c=run(f,t)
            if c is None or c==dflt or isinstance(c,tuple): continue
            fc=firstcall(c)
            w.writerow([cl,hex(f),hex(t),types[t],hex(c),fc]); print(cl,hex(t),types[t],hex(c),fc)
