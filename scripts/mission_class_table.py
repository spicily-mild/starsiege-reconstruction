"""Build mission_classes.csv: per-class object counts and file version vs binary version()."""
import csv,re,subprocess,struct,collections,sys
out=sys.argv[1] if len(sys.argv)>1 else 'out'
d=open('bin/Starsiege_1004.exe','rb').read()
def g(v): return struct.unpack_from('<I',d,v-0x6d7000+0x2d5c00)[0]
vt={}
for r in csv.DictReader(open(f'{out}/vtable_slot_names.csv')):
    if r['slot']=='2': vt.setdefault(r['class'],int(r['func'],16))
def retval(a):
    o=subprocess.run(['objdump','-d','-M','intel','--no-show-raw-insn',f'--start-address={a:#x}',f'--stop-address={a+12:#x}','bin/Starsiege_1004.exe'],capture_output=True,text=True).stdout
    ins=[l.split(':',1)[1].strip() for l in o.split('\n') if re.match(r'^\s+[0-9a-f]+:',l)]
    if len(ins)<2 or not ins[1].startswith('ret'): return None
    if re.match(r'xor\s+eax,eax',ins[0]): return 0
    m=re.match(r'mov\s+eax,0x([0-9a-f]+)$',ins[0])
    if m: return int(m.group(1),16)
    m=re.match(r'mov\s+eax,(?:DWORD PTR )?ds:0x([0-9a-f]+)$',ins[0])
    if m: return g(int(m.group(1),16))
mo=list(csv.DictReader(open(f'{out}/mission_objects.csv')))
fv=collections.defaultdict(set); cnt=collections.Counter(); tag={}; rf={}; files=collections.defaultdict(set)
for r in mo: fv[r['class']].add(int(r['version'])); cnt[r['class']]+=1; tag[r['class']]=r['tag']; rf[r['class']]=r['read_func']; files[r['class']].add(r['file'])
rows=[]
for c in sorted(fv,key=lambda c:-cnt[c]):
    a=vt.get(c); bv=retval(a) if a else None
    ok='match' if bv is not None and fv[c]=={bv} else ('?' if bv is None else 'MISMATCH')
    rows.append([c,tag[c],cnt[c],len(files[c]),';'.join(map(str,sorted(fv[c]))),f'{a:#x}' if a else '',bv if bv is not None else '',ok,rf[c]])
with open(f'{out}/mission_classes.csv','w',newline='') as fh:
    w=csv.writer(fh); w.writerow(['class','tag_or_id','objects','missions','file_versions','version_func','binary_version','check','read_func']); w.writerows(rows)
print('objects',len(mo),'missions',len({r['file'] for r in mo}),'classes',len(rows),dict(collections.Counter(r[7] for r in rows)))
for r in rows:
    if r[7]!='match': print(' ',r)
