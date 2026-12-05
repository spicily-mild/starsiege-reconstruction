# multi.py SPEC.py : SPEC defines FUNCS = [(name, body-source of a member function of C)], built in one TU against hdr.h (mock of GuiTabCtrl::loadTabBitmaps
# context: BMA inline getBitmap with indexRemap, Res, Mgr). Prints for each function: size, frame, registers pushed, and the destination register
# of the temp load (`mov R, [eax+0x34]` = array[13] on the no-remap path) so the temp's register can be compared across variants.
import sys, subprocess, re
ROOT = '/home/olli/claude/transfer/linux_kit/starsiege'; T = ROOT + '/recon/program/tools_c25/T'
ns = {}; exec(open(sys.argv[1]).read(), ns)
src = '#include "hdr.h"\n' + ns.get('PRE', '') + 'struct C { char pad[0x44]; Mgr *manager; char p2[0x1a8-0x48]; int exty, exty2, exty3; char p3[0x2e4-0x1b4]; Res *bma; Res *bma2; int a1,a2,a3,a4,a5,a6; ' + ' '.join('void %s(int tag);' % n for n, _ in ns['FUNCS']) + ' };\n'
for n, b in ns['FUNCS']: src += 'void C::%s(int tag) {\n%s\n}\n' % (n, b)
open(T + '/m.cpp', 'w').write(src)
p = subprocess.run([T + '/run.sh', 'm.cpp', 'X'], capture_output=True, text=True)
errs = [l for l in p.stdout.splitlines() if l.startswith('Error')]
if errs: print('\n'.join(errs[:5])); sys.exit()
for n, _ in ns['FUNCS']:
    d = subprocess.run([ROOT + '/.venv/bin/python', '-I', ROOT + '/scripts/objdis.py', ROOT + '/work/c25_T/m.obj', '@C@%s$qqri' % n], capture_output=True, text=True).stdout
    L = [re.sub(r'^\s*[0-9a-f]+\s+', '', l) for l in d.splitlines()[1:]]
    pushes = ' '.join(l.split()[1] for l in L if l.startswith('push'))[:30]
    fr = [l for l in L[:9] if l.startswith(('add esp', 'push ecx'))]
    tmp = [l.split()[1].rstrip(',') for l in L if re.match(r'mov e.., dword ptr \[eax \+ 0x34\]', l)]
    spill = len([l for l in L if 'esp]' in l or 'esp +' in l])
    print('%-8s %4d B  push[%s] frame%s  temp13=%s  espRefs=%d' % (n, len(L), pushes, fr[:1], tmp, spill))
