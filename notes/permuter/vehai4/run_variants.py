"""vehai run 4 (lead, 2026-12-02): compile each variant of acq_vN.txt (variant_sim.py block format) into a scratch copy of
vehicle_p2h.cpp under work/vehai4/code/ with `#define protected public` prepended (access only, no code change), print strict
and -S try_func figures. usage (repo root): python3 -I recon/notes/permuter/vehai4/run_variants.py VARIANTS [SYMBOL ADDR]"""
import re, subprocess, sys, os
vf = sys.argv[1]; sym = sys.argv[2] if len(sys.argv) > 2 else '@Vehicle@aiAcquireNearby'; addr = sys.argv[3] if len(sys.argv) > 3 else '0x47ba48'
bl = re.split(r'^@@ (.*)\n', open(vf).read(), flags=re.M)[1:]
pairs = list(zip(bl[0::2], bl[1::2])); old = pairs[0][1]
src = open('recon/program/code/vehicle_p2h.cpp').read(); assert src.count(old) == 1
os.makedirs('work/vehai4/code', exist_ok=True)
for label, new in pairs:
    open('work/vehai4/code/vehicle_p2h.cpp', 'w').write('#define protected public\n' + src.replace(old, new))
    r = []
    for fl in ([], ['-S']):
        p = subprocess.run(['.venv/bin/python', '-I', 'scripts/try_func.py', 'work/vehai4/code/vehicle_p2h.cpp', sym, addr] + fl, capture_output=True, text=True)
        r.append(p.stdout.splitlines()[0] if p.stdout else p.stderr[-200:])
    print('%-20s %s | %s' % (label, r[0], r[1]))
