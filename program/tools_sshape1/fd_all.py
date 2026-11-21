"""sshape1 helper: run funcdiff.py (-S) for every (mangled symbol, retail address) pair of staticShape_p1.obj and print one table.
usage: SS_WORK=work/sshape1 .venv/bin/python -I recon/program/tools_sshape1/fd_all.py [obj] ; the pairs live in addrs.txt beside this file (symbol is a substring of the mangled name)."""
import subprocess, sys, os, re
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
obj = sys.argv[1] if len(sys.argv) > 1 else ROOT + '/work/sshape1/staticShape_p1.obj'
syms = re.findall(r'@[A-Za-z]+@[\w$@]+', open(obj, 'rb').read().decode('latin1'))
mang = sorted(set(s for s in syms if s.startswith('@StaticShape@') or s.startswith('@SSRenderImage@')))
pairs = [l.split() for l in open(os.path.dirname(os.path.abspath(__file__)) + '/addrs.txt') if l.strip() and not l.startswith('#')]
for name, addr in pairs:
    m = [s for s in mang if s.startswith('@StaticShape@' + name + '$')]
    if not m: print('%-28s %s  not compiled' % (name, addr)); continue
    for k in range(4):
        r = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/funcdiff.py', obj, m[0][:len(m[0]) - k], '0x' + addr, '-S'], capture_output=True, text=True, cwd=ROOT)
        if 'not found' not in (r.stdout + r.stderr): break
    o = r.stdout.strip().splitlines()
    head = o[0] if o else r.stderr[:100]
    sim = re.search(r'similarity ([0-9.]+)%', head)
    ident = 'identical after normalisation' in r.stdout
    print('%-28s %s  %s %s' % (name, addr, 'IDENT' if ident else ('%s%%' % sim.group(1) if sim else head[:80]), ''))
