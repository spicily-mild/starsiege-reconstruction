"""vehcust helper: per-function verdict table of vehCustController.cpp (port_file --all, then funcdiff -S for non-EXACT ones).
usage (repo root): .venv/bin/python -I recon/program/tools_vehcust/status.py [NAME=vehCustController]"""
import sys, subprocess, re, os
name = sys.argv[1] if len(sys.argv) > 1 else 'vehCustController'
env = dict(os.environ, SS_WORK='work/vehcust', SS_SWAPS='work/vehcust/swaps.txt')
r = subprocess.run(['.venv/bin/python', '-I', 'scripts/port_file.py', name, '--all'], capture_output=True, text=True, env=env).stdout
if 'rror' in r and 'E2' in r: print(r[:2000]); sys.exit(1)
tot = {'EXACT': 0, 'functional': 0, 'DIFF': 0, 'unplaced': 0}
for l in r.splitlines():
    m = re.match(r'(\S+)\s+([0-9a-f]+|-)\s+(\S*)\s+(\d+)\s+(\d+)\s+(\w+)\s+([\d.]+)', l)
    if not m: continue
    sym, addr, how, sz, rsz, v, sim = m.groups()
    if v in ('EXACT', 'CALLS'): tot['EXACT'] += 1; print('%-10s %-8s %4s  %s' % (v, addr, rsz, sym[:60])); continue
    if addr == '-': tot['unplaced'] += 1; print('UNPLACED   %-8s %4s  %s' % (addr, sz, sym[:60])); continue
    d = subprocess.run(['.venv/bin/python', '-I', 'scripts/funcdiff.py', 'work/vehcust/%s.obj' % name, sym, '0x' + addr, '-S'], capture_output=True, text=True, env=env).stdout
    if 'identical' in d: tot['functional'] += 1; print('functional %-8s %4s  %s' % (addr, rsz, sym[:60]))
    else:
        mm = re.search(r'similarity ([\d.]+)%', d); tot['DIFF'] += 1
        print('DIFF -S %-5s %-8s %4s  %s' % (mm.group(1) if mm else '?', addr, rsz, sym[:60]))
print(tot)
