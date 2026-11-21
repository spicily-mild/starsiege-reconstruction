"""Probe (2026-11-20): RemapArt.cpp (Dynamix source, data/inbox_picks/dynamix_source) compiled with flag variants; each function is
searched in the retail-CD RemapArt.exe (find_in_retail scoring). With the calibrated flags 8 of 9 functions are 100%; this asks
whether a flag makes processBitmaps (register/spill choice, quirk C25) match too. usage: python3 -I scripts/probes/remap_flags.py 'v1|v2'"""
import sys, os, re, subprocess
sys.path.insert(0, 'scripts'); import calibrate as c
EXE = 'data/install1000/Buddy_CD_Files/RemapArt.exe'
for v in sys.argv[1].split('|'):
    out = os.path.abspath('work/remapart/fl_' + (re.sub(r'\W', '_', v) or 'base'))
    obj = c.compile_at(os.path.abspath('work/remapart/code/remapArt.cpp'), out, c.BASE + (' ' + v if v else ''))
    if not obj: print('%-8s COMPILE FAILED' % v); continue
    r = subprocess.run(['.venv/bin/python', '-I', 'scripts/find_in_retail.py', obj, '--exe', EXE, '--top', '1'], capture_output=True, text=True).stdout
    hits = re.findall(r'(?m)^(\S+)\s+(\d+) B\s+(?:(\w+) ([\d.]+)%|no hit)', r)
    full = sum(1 for h in hits if h[3] == '100.0'); pb = [h for h in hits if 'processBitmaps' in h[0]]
    print('%-8s %d of %d at 100%%; processBitmaps %s B %s' % (v or 'base', full, len(hits), pb[0][1] if pb else '?', (pb[0][3] + '%') if pb and pb[0][3] else 'no hit'), flush=True)
