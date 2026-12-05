"""canFire 0x4952d4 grid (2026-12-04): Weapon::isReady body x WeaponArray::getWeapon body x canFire body, each compiled in its own
work/cf/<k>/code with a Weapon.h copy beside the cpp (named Weapon_cf.h: a copy named Weapon.h is NOT picked up, the include path finds recon/include first; same include guard; included as code/Weapon_cf.h because bcc32 runs in the parent of code/ and does not search the source file's folder); strict try_func, one table. Run from the repo root: python3 -I recon/program/tools_canfire/grid.py"""
import os, subprocess, itertools
R = {
 'R0': None,
 'R1': "bool  isReady() { return ready && manager->getCurrentTime() >= nextFireTime; }",
 'R2': "bool  isReady() { if (ready && manager->getCurrentTime() >= nextFireTime) return true; return false; }",
 'R3': "bool  isReady() { return (ready && manager->getCurrentTime() >= nextFireTime) ? true : false; }",
 'R4': "bool  isReady() { if (!ready) return false; return manager->getCurrentTime() >= nextFireTime; }",
 'R5': "bool  isReady() { return !(!ready || manager->getCurrentTime() < nextFireTime); }",
 'R6': "bool  isReady() { return (!ready || manager->getCurrentTime() < nextFireTime) ? false : true; }",
}
G = {
 'G0': None,
 'G1': "Weapon *getWeapon(int i) { if (i >= mounts.size()) return 0; return mounts[i].weapon; }",
 'G2': "Weapon *getWeapon(int i) { return (i < mounts.size()) ? mounts[i].weapon : 0; }",
}
F = {
 'F0': None,
 'F1': "bool WeaponArray::canFire(int i)\n{\n   Weapon *w = getWeapon(i);\n   return w && w->isReady();\n}\n\n",
 'F2': "bool WeaponArray::canFire(int i)\n{\n   Weapon *w = getWeapon(i);\n   if (w && w->isReady())\n      return true;\n   return false;\n}\n\n",
 'F3': "bool WeaponArray::canFire(int i)\n{\n   if (i >= mounts.size())\n      return false;\n   Weapon *w = mounts[i].weapon;\n   return w && w->isReady();\n}\n\n",
}
src = open('recon/program/code/Weapon_p1.cpp').read()
hdr = open('recon/include/Weapon.h').read()
a = hdr.index('   bool  isReady()'); b = hdr.index('   bool  usesCooldown()')
ga = hdr.index('   Weapon *getWeapon(int i) {'); gb = hdr.index('\n', ga)
fa = src.index('bool WeaponArray::canFire(int i)\n{'); fb = src.index('// 0x495328')
for (r, rv), (g, gv), (f, fv) in itertools.product(R.items(), G.items(), F.items()):
    k = r + g + f
    h = hdr
    if gv: h = h[:ga] + '   ' + gv + h[gb:]
    if rv:
        a2 = h.index('   bool  isReady()'); b2 = h.index('   bool  usesCooldown()')
        h = h[:a2] + '   ' + rv + '\n' + h[b2:]
    s = src if not fv else src[:fa] + fv + src[fb:]
    d = f'work/cf/{k}/code'; os.makedirs(d, exist_ok=True)
    open(f'{d}/Weapon_cf.h', 'w').write(h); open(f'{d}/Weapon_p1.cpp', 'w').write(s.replace('#include "Weapon.h"', '#include "code/Weapon_cf.h"', 1))
    out = subprocess.run(['.venv/bin/python', '-I', 'scripts/try_func.py', f'{d}/Weapon_p1.cpp', 'canFire', '0x4952d4'],
                         capture_output=True, text=True, env=dict(os.environ, SS_WORK=f'work/cf/{k}')).stdout.split('\n')[0]
    print(k, out[:60], flush=True)
