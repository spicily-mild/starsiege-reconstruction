# cc_int: ordered string-literal diff of $SS_WORK/tf/fearPlugin_cc.obj _DATA against retail 0x6ca4ec.. (usage: .venv/bin/python -I recon/program/tools_cc_int/litdiff.py [N])
import sys,re,subprocess,difflib,os
sys.path.insert(0,'scripts'); import obj_data
L,b=obj_data.segment_bytes(os.environ.get('SS_WORK','work/cc_int')+'/tf/fearPlugin_cc.obj')
pat=rb'[\x20-\x7e\t\n]{4,}(?=\x00)'
ours=[m.group().decode('latin1') for m in re.finditer(pat,b)]
r=subprocess.run(['python3','-I','scripts/retdata.py','6ca4ec','0x2600'],capture_output=True,text=True).stdout
data=bytearray()
for l in r.splitlines():
    p=l.split()
    try: data+=bytes(int(x,16) for x in p[1:17] if len(x)==2)
    except Exception: pass
ret=[m.group().decode('latin1') for m in re.finditer(pat,bytes(data))]
sm=difflib.SequenceMatcher(None,ours,ret,autojunk=False)
print(len(ours),len(ret),'ratio',round(sm.ratio(),3))
n=0
for op in sm.get_opcodes():
    if op[0]!='equal':
        print(op[0],[s[:60] for s in ours[op[1]:op[2]][:3]],'|',[s[:60] for s in ret[op[3]:op[4]][:3]]); n+=1
        if n>int(sys.argv[1] if len(sys.argv)>1 else 30): break
