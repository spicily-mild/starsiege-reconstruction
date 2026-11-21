"""flag_probe.py with the variants on the command line (2026-11-20, simVolumetric 0x74 frame hole):
usage: python3 -I scripts/probes/flag_probe2.py SRC SYM:ADDR:SIZE[,..] 'v1|v2|...'   ('' = base flags)
Prints per variant: compiled size / similarity raw / similarity -S. Objects in work/pe2/."""
import sys, os, subprocess, re
sys.path.insert(0, 'scripts'); import calibrate as c
src, targets = sys.argv[1], [t.split(':') for t in sys.argv[2].split(',')]
variants = sys.argv[3].split('|')
for v in variants:
    flags = c.BASE + (' ' + v if v else '')
    out = os.path.abspath('work/pe2/fl_' + re.sub(r'\W', '_', v or 'base'))
    obj = c.compile_at(os.path.abspath(src), out, flags)
    if not obj: print('%-8s COMPILE FAILED' % v); continue
    row = []
    for sym, addr, size in targets:
        r = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', obj, sym, addr, size], capture_output=True, text=True).stdout
        m = re.search(r'compiled (\d+) B.*similarity ([\d.]+)%', r)
        fr = re.search(r'add\s+esp,\s*(0x[0-9a-f]+)', r)
        row.append('%s %s/%s' % (sym[:16], m and m.group(1), m and m.group(2)))
    print('%-8s %s' % (v or 'base', '  '.join(row)), flush=True)
