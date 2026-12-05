# sweep.py VARIANTS.py : each variant = (label, [(old,new),...]) edits applied to gt.cpp (a copy of guiTabCtrl.cpp), rebuilt with recon_build,
# the loadTabBitmaps (or SYM) disassembly summarised: the register that receives [eax+0x34] (last statement temp), prologue/frame.
# usage (from repo root): .venv/bin/python -I recon/program/tools_c25/T/sweep.py recon/program/tools_c25/T/v1.py
import sys, subprocess, re, os
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'; T = ROOT + '/recon/program/tools_c25/T'
base = open(T + '/gt0.cpp').read()
ns = {}; exec(open(sys.argv[1]).read(), ns)
SYM = ns.get('SYM', '@SimGui@GuiTabCtrl@loadTabBitmaps$qqrl')
for label, edits in ns['V']:
    s = base
    for old, new in edits:
        assert s.count(old) == 1, (label, old)
        s = s.replace(old, new)
    open(T + '/gt.cpp', 'w').write(s)
    p = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/recon_build.py', T + '/gt.cpp', ROOT + '/work/c25_T'], capture_output=True, text=True, cwd=ROOT)
    if 'FAILED' in p.stdout: print(label, 'COMPILE FAILED', p.stdout[:300]); continue
    d = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', ROOT + '/work/c25_T/gt.obj', SYM], capture_output=True, text=True).stdout
    L = [re.sub(r'^\s*[0-9a-f]+\s+', '', l) for l in d.splitlines()[1:]]
    pro = ' '.join(l.split()[1] for l in L[:6] if l.startswith('push') or l.startswith('add esp'))
    key = [l for l in L if re.search(r'mov e.x, dword ptr \[e.x \+ 0x34\]|mov e[sdb]., dword ptr \[eax \+ 0x34\]', l)]
    print('%-28s %-5s' % (label, len(L)), '| prologue:', ' '.join(l.replace('push ', '') for l in L[:7] if l.startswith(('push', 'add esp'))), '| 0x34 load:', key[-1:] , '|', ' '.join(sorted(set(re.findall(r'\be[sdb][ip]?\b', ' '.join(L))))))
