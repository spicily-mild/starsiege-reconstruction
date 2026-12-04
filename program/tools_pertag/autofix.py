# autofix.py: regenerate, compile, put every class that has an error inside its body (or a failing size typedef) on fallback.txt (pad form), repeat.
# Fallback classes are listed in the report as the ones still to do by hand.
import subprocess,re,os,sys
R='/home/olli/claude/transfer/linux_kit/starsiege/'; T=R+'recon/program/tools_pertag/'
env=dict(os.environ,SS_WORK='work/pertag2',SS_SWAPS='work/pertag2/swaps.txt')
for it in range(40):
    subprocess.run(['python3','-I',T+'gen3.py'],check=True,capture_output=True)
    subprocess.run(['python3','-I',R+'scripts/swap_preflight.py',R+'recon/program/code/guiPersTags.cpp','4c598c','6ced48'],cwd=R,env=env,capture_output=True)
    log=open(R+'work/preflight/guiPersTags/guiPersTags.log').read()
    lines=sorted({int(m.group(1)) for m in re.finditer(r'Error \.\./include.guiPersTags_p\.h (\d+):',log)})
    if not lines: print('clean after',it); break
    H=open(R+'recon/include/guiPersTags_p.h').read().split('\n')
    starts=[(i+1,re.match(r'class (\w+) :',l).group(1)) for i,l in enumerate(H) if re.match(r'class \w+ :',l)]
    bad=set()
    for ln in lines:
        c=[n for s,n in starts if s<=ln]
        if c: bad.add(c[-1])
    fb=set(open(T+'fallback.txt').read().split()) if os.path.exists(T+'fallback.txt') else set()
    # a size typedef failure belongs to the class just above it, already handled by the start search; non-body errors (line before first class) abort
    new=bad-fb
    if not new: print('no progress; errors at',lines[:10]); break
    open(T+'fallback.txt','w').write('\n'.join(sorted(fb|new))+'\n'); print(it,'fallback +',sorted(new))
