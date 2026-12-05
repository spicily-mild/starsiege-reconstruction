# C25 parameter-as-candidate probe (key W): 30 fillers of 5 plain uses, the fastcall param t has T extra plain uses spread over the cases.
# Prints whether t sits in a register (the first instructions of f after the prologue).
import sys, subprocess, re
sys.path.insert(0, '/home/olli/claude/transfer/linux_kit/starsiege/recon/program/tools_c25/W')
import W
for nfill in (30,):
  for T in (1, 2, 3, 4, 5, 6, 7, 8, 9, 10):
    cases = ['int v = mk(1); ' + 'g1(v);' * 5 + ('g1(u);' if i < T else '') for i in range(nfill)]
    W.build(cases, 'par', decl='')
    s = open(W.WK + '/par.cpp').read()
    s = s.replace('int __fastcall f(int t)', 'int __fastcall f(int t, int u)')
    open(W.WK + '/par.cpp', 'w').write(s)
    e = W.compile_('par')
    d = subprocess.run([W.ROOT + '/.venv/bin/python', '-I', W.ROOT + '/scripts/objdis.py', W.WK + '/par.obj', '@f$qqrii'], capture_output=True, text=True).stdout.splitlines()[1:8]
    # t used inside a case: 'mov eax, ebx/esi/edi' (register) or 'mov eax, [esp..]'
    d2 = subprocess.run([W.ROOT + '/.venv/bin/python', '-I', W.ROOT + '/scripts/objdis.py', W.WK + '/par.obj', '@f$qqrii'], capture_output=True, text=True).stdout
    first_t_use = [l for l in d2.splitlines() if re.search(r'mov eax, (e[sdb]x|e[sd]i|e[sd]p|dword ptr \[e[sb]p)', l)]
    print('fillers=%d T=%d  head: %s | first t-use-like: %s' % (nfill, T, ' ; '.join(x.split(None, 1)[1] for x in d[:7]), first_t_use[0].split(None,1)[1] if first_t_use else '-'))
