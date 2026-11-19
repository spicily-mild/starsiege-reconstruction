# compile a recon file with flag variants and print funcdiff (-S and raw) per target function
import sys, os, subprocess, re
sys.path.insert(0, 'scripts'); import calibrate as c
src, targets = sys.argv[1], [t.split(':') for t in sys.argv[2].split(',')]
variants = ['', '-O-e', '-O-c', '-O-v', '-O-l', '-O-m', '-O-p', '-O-g', '-O-i', '-Ot', '-Os', '-r-', '-rd', '-Ox', '-O1', '-O-b', '-Oi']
for v in variants:
    flags = c.BASE + (' ' + v if v else '')
    out = os.path.abspath('work/pe/fl_' + re.sub(r'\W', '_', v or 'base'))
    obj = c.compile_at(os.path.abspath(src), out, flags)
    if not obj: print('%-6s COMPILE FAILED' % v); continue
    row = []
    for sym, addr, size in targets:
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, size], capture_output=True, text=True).stdout
        s = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, size, '-S'], capture_output=True, text=True).stdout
        m = re.search(r'compiled (\d+) B.*similarity ([\d.]+)%', r); m2 = re.search(r'similarity ([\d.]+)%', s)
        row.append('%s %s/%s/%s' % (sym[:12], m and m.group(1), m and m.group(2), m2 and m2.group(1)))
    print('%-6s %s' % (v or 'base', '  '.join(row)), flush=True)
