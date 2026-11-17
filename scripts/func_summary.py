"""Summarise one function: string references and calls in address order (analysis aid).
usage: python3 -I scripts/func_summary.py <start_hex> [end_hex]"""
import sys,re,csv,struct,subprocess
d=open('bin/Starsiege_1004.exe','rb').read()
pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; opt=struct.unpack_from('<H',d,pe+20)[0]; ib=struct.unpack_from('<I',d,pe+52)[0]
secs=[]
for i in range(n):
    o=pe+24+opt+40*i; vs,va,_,raw=struct.unpack_from('<IIII',d,o+8); secs.append((ib+va,vs,raw))
def s(a):
    for b,vs,raw in secs:
        if b<=a<b+vs:
            off=raw+a-b; e=d.find(b'\0',off,off+200)
            if e<0: return None
            t=d[off:e]
            try: t=t.decode('ascii')
            except: return None
            return t if len(t)>=2 and t.isprintable() else None
fl={int(r['start'],16):r for r in csv.DictReader(open('out/function_list.csv'))}
best={r['addr']:r['best_name'] for r in csv.DictReader(open('out/function_names_master.csv'))}
start=int(sys.argv[1],16)
end=int(sys.argv[2],16) if len(sys.argv)>2 else start+int(fl[start].get('size') or fl[start].get('length'),16)
out=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn',f'--start-address={start:#x}',f'--stop-address={end:#x}','bin/Starsiege_1004.codeonly.exe'],capture_output=True,text=True).stdout
for l in out.split('\n'):
    m=re.match(r'\s+([0-9a-f]+):\s+(.*)',l)
    if not m: continue
    ins=m.group(2)
    if ins.startswith('call'):
        t=re.search(r'0x([0-9a-f]+)',ins)
        if t:
            a='0x'+t.group(1).lstrip('0'); nm=best.get(a) or (fl.get(int(a,16)) or {}).get('name','')
            print(f'{m.group(1)}  call {a} {nm}')
        else: print(f'{m.group(1)}  {ins}')
        continue
    for t in re.findall(r'0x([0-9a-f]{6})\b',ins):
        x=s(int(t,16))
        if x: print(f'{m.group(1)}  str  {x!r}')
