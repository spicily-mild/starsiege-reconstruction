"""joindel helper: like scripts/try_variants.py but without the check_state lock test (own work folder).
usage: python3 -I tryv.py VARIANTS SYMBOL ADDR   (VARIANTS format as try_variants.py: '@@ old' block, then '@@ label' blocks)
Prints the funcdiff -s similarity of SYMBOL after each variant; --keep LABEL leaves a variant applied."""
import re, subprocess, sys, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'
SRC = ROOT + '/recon/program/code/joinDelegate.cpp'
vf, sym, addr = sys.argv[1:4]
keep = sys.argv[sys.argv.index('--keep') + 1] if '--keep' in sys.argv else None
blocks = re.split(r'^@@ ?(.*)$', open(vf).read(), flags=re.M)
items = [(blocks[i].strip(), blocks[i + 1].strip('\n') + '\n') for i in range(1, len(blocks), 2)]
orig = open(SRC).read(); old = items[0][1]
assert orig.count(old) == 1, 'old block occurs %d times' % orig.count(old)
env = dict(os.environ, SS_WORK='work/joindel', SS_SWAPS='work/joindel/swaps.txt')
def run(text):
    open(SRC, 'w').write(text)
    r = subprocess.run(ROOT + '/recon/program/tools_joindel/pf.sh pf joinDelegate', shell=True, capture_output=True, text=True, env=env)
    if 'COMPILE FAILED' in r.stdout: return 'COMPILE FAILED ' + ' | '.join(r.stdout.splitlines()[1:3])
    f = subprocess.run([ROOT + '/recon/program/tools_joindel/pf.sh', 'fd', 'joindel/joinDelegate.obj', sym, addr, '-s'], capture_output=True, text=True, env=env).stdout.splitlines()
    return (f[0].split('similarity')[-1].strip() + ' ' + (f[1] if len(f) > 1 else '')) if f else '?'
try:
    for label, text in items:
        print('%-8s %s' % (label or 'old', run(orig if label == '' else orig.replace(old, text))), flush=True)
finally:
    final = orig
    if keep:
        final = orig.replace(old, dict(items)[keep])
    open(SRC, 'w').write(final)
    run(final)
