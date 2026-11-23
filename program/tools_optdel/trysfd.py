# try spellings of OptionsDelegate::saveFullscreenDevice / saveWindowedDevice: apply each body, build, print funcdiff -S similarity
import subprocess, sys, os, re
ROOT='/home/olli/claude/transfer/linux_kit/starsiege'
P=ROOT+'/recon/program/code/optionsDelegate.cpp'
orig=open(P).read()
def body(fn, variant):
    return variant
variants={}
exec(open(sys.argv[1]).read())   # defines FUNC, SYM, ADDR, VARIANTS (dict label -> function text replacing the original)
i=orig.index(FUNC); j=orig.index("\n}\n", i)+3
old=orig[i:j]
env=dict(os.environ, SS_WORK='work/optdel', SS_SWAPS='work/optdel/swaps.txt')
try:
    for label, text in VARIANTS.items():
        open(P,'w').write(orig[:i]+text+orig[j:])
        pf=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/port_file.py','optionsDelegate','--all'],cwd=ROOT,env=env,capture_output=True,text=True).stdout
        row=[l for l in pf.splitlines() if SYM.split('$')[0] in l]
        verdict=(row[0].split()[4:7] if row else ['?'])
        r=subprocess.run([ROOT+'/.venv/bin/python','-I',ROOT+'/scripts/funcdiff.py','work/optdel/optionsDelegate.obj',SYM,ADDR,'-S'],cwd=ROOT,env=env,capture_output=True,text=True)
        print(label, '|', ' '.join(row[0].split()[5:8]) if row else '?', '|', r.stdout.splitlines()[0][70:100], '|', 'IDENTICAL' if 'identical after' in r.stdout else '')
finally:
    open(P,'w').write(orig)
