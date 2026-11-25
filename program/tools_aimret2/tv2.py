"""usage: tv2.py VARIANTS SYM ADDR : for each label of the variants file, try_variants --keep LABEL, then funcdiff (plain and -S) of SYM at ADDR.
One line per variant: label, sizes, similarity. Restores the file at the end (git-less: backs up to a temp copy). Env SS_WORK=work/aimret2."""
import os, re, subprocess, sys, shutil
R = '/home/olli/claude/transfer/linux_kit/starsiege'
os.environ['SS_WORK'] = 'work/aimret2'; os.environ['SS_SWAPS'] = 'work/aimret2/swaps.txt'
vf, sym, addr = sys.argv[1:4]
extra = sys.argv[4:]
src = R + '/recon/program/code/simGuiHudAimRet.cpp'
orig = open(src, encoding='latin-1').read()
labels = [l[3:].strip() for l in open(vf, encoding='latin-1').read().split('\n') if l.startswith('@@ ') and l[3:].strip() != 'old']
def run(*a): return subprocess.run(a, cwd=R, capture_output=True, text=True).stdout
for lab in labels:
    out = run('.venv/bin/python', '-I', 'scripts/try_variants.py', 'simGuiHudAimRet', src, vf, '--keep', lab)
    if 'COMPILE FAILED' in out.split('left')[0].split(lab)[-1]: print(lab, 'COMPILE FAILED'); open(src,'w',encoding='latin-1').write(orig); continue
    res = []
    for fl in ([], ['-S']):
        o = run('.venv/bin/python', '-I', 'scripts/funcdiff.py', 'work/aimret2/simGuiHudAimRet.obj', sym, addr, *fl).split('\n')[0]
        m = re.search(r'compiled (\d+) B.*retail.*?(\d+) B.*similarity ([\d.]+)%', o)
        res.append(m.groups() if m else o[:60])
    print('%-12s %s' % (lab, res))
    open(src, 'w', encoding='latin-1').write(orig)
