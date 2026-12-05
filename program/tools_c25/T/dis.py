# dis.py SPEC.py : like multi.py but prints each function's compact disassembly (no addresses, calls shortened)
import sys, subprocess, re
exec(open('/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/T/multi.py').read().split("for n, _ in ns['FUNCS']:\n    d =")[0])
for n, _ in ns['FUNCS']:
    d = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', ROOT + '/work/c25_T/m.obj', '@C@%s$qqri' % n], capture_output=True, text=True).stdout
    L = [re.sub(r'^\s*[0-9a-f]+\s+', '', l).split(';')[0].strip() for l in d.splitlines()[1:]]
    L = [l for l in L if l and l != 'nop' and not l.startswith(('push e', 'pop e', 'ret'))]
    print('==', n, ' | '.join(L))
