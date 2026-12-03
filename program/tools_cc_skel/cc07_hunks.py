# cc07: per-case switch_cases hunks with the pure spill hunks (store/reload of a temp in a frame slot) dropped. usage: cc07_hunks.py VALUE (SS_WORK=work/cc07)
import subprocess,sys,re,os
v=sys.argv[1]
out=subprocess.run(['.venv/bin/python','-I','recon/program/tools_cc_skel/cc07_switch_cases.py',os.environ['SS_WORK']+'/tf/fearPlugin_cc.obj','@ESBasePlugin@consoleCallback','0x4afd38','--frame','--regs','--ids','recon/program/code/fearPlugin.cpp','--case',v],capture_output=True,text=True).stdout
hunks=re.split(r'(?m)^(?=-- )',out)
for h in hunks[1:]:
    h=h.split('\nvalues')[0]
    lines=h.split('\n')[1:]
    body=[l for l in lines if l.strip() and not l.startswith('(first')]
    # drop jump-offset-only and spill-only
    def norm(l):
        return l
    ok=True
    L=[l for l in body]
    real=[l for l in L if not re.search(r'mov (dword|byte) ptr \[ebp - F\], R\s*\|\s*mov R, R|^\s*mov R, (dword|byte) ptr \[ebp - F\]\s*\|\s*$|^\s*(j\w+) L\+\d+\s*\|\s*\3 L\+\d+$',l)]
    if h.startswith('-- delete') and all(re.search(r'mov R, (dword|byte) ptr \[ebp - F\]\s*\|\s*$',l) for l in L): continue
    if not real: continue
    print(h.split('\n')[0]); print('\n'.join(real))
