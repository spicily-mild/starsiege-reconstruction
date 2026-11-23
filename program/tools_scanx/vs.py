"""Try several spellings of one snippet and print each variant's similarity to retail at a GIVEN address (for functions that
tu_report cannot place: Starsiege-only code without a retail name; try_variants.py shows only verdicts there).
usage (repo root): .venv/bin/python -I scripts/variant_sim.py FILE VARIANTS 0xADDR SIZE SYMBOL
  FILE      recon/<lib>/code/X.cpp        VARIANTS  blocks as for try_variants.py: "@@ old" (the text now in FILE, once), then "@@ label" ...
  One line per variant: compiled size, similarity raw and under -S (register and stack-slot choice ignored). FILE is restored.
Found with it (tenth session): hoisting two locals out of a loop body took PlayerManager::updateScores from 56.7% to 99.7% (quirk C12)."""
import sys, subprocess, re, os
f, vf, addr, size, sym = sys.argv[1:6]
os.environ["SS_WORK"]="work/scanx"; os.environ["SS_SWAPS"]="work/scanx/swaps.txt"
ROOT = os.getcwd(); orig = open(f).read()
blocks = re.split(r'^@@ (.*)\n', open(vf).read(), flags=re.M)[1:]
pairs = [(blocks[i], blocks[i+1]) for i in range(0, len(blocks), 2)]
old = pairs[0][1]
assert orig.count(old) == 1, 'old snippet not found once'
obj = 'work/scanx/' + os.path.basename(f)[:-4] + '.obj'
try:
    for label, new in pairs:
        open(f, 'w').write(orig.replace(old, new))
        p = subprocess.run(['.venv/bin/python', '-I', 'scripts/port_file.py', f], capture_output=True, text=True)
        if 'COMPILE FAILED' in p.stdout: print('%-24s COMPILE FAILED %s' % (label, [l for l in p.stdout.splitlines() if 'Error' in l][:1])); continue
        d = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, size], capture_output=True, text=True).stdout
        s = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, size, '-S'], capture_output=True, text=True).stdout
        m = re.search(r'compiled (\d+) B.*similarity ([\d.]+)%', d); m2 = re.search(r'similarity ([\d.]+)%', s)
        print('%-24s size %s  sim %s%%  sim(-S) %s%%' % (label, m and m.group(1), m and m.group(2), m2 and m2.group(1)))
finally:
    open(f, 'w').write(orig)
