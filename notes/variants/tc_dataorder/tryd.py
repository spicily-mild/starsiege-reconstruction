import sys,subprocess,re
sys.path.insert(0,'/home/olli/claude/transfer/linux_kit/starsiege/scripts')
import omf, omf_communal as oc
raw=open('../esBeamRenderImage_p13.obj','rb').read()
def drops(d):
    ph=set()
    for t,b,_ in omf.records(d):
        if t==0xB0:
            for i,(nm,_,_) in enumerate(oc._comdef_entries(b)): pass
    return ph
def run(names):
    nd,g=oc.drop_communals(raw,set(names)); open('s229.obj','wb').write(nd)
    p=subprocess.run(['../../../tools/ilink32','@x.rsp'],capture_output=True,text=True)
    o=p.stdout+p.stderr
    return 'Assertion' in o, o.count('Unresolved')
