"""Spelling round on ESCSDelegate::sendConnectInfo 0x45cecc (lead, 180th). Run from the repo root: python3 -I THIS.
Each variant rewrites the clist/wlist block heads of recon/program/code/esCSDelegate.cpp into work/lead/code/ and runs strict try_func."""
import subprocess, os, sys
src = open('recon/program/code/esCSDelegate.cpp').read()
OLD = "   VectorPtr<{T} *> *{v} = &{g};\n   pairs.clear();\n   bs.write(BYTE({v}->size()));\n"
V = {
 'A_n_after_clear': "   VectorPtr<{T} *> *{v} = &{g};\n   pairs.clear();\n   BYTE n{v} = {v}->size();\n   bs.write(n{v});\n",
 'B_clear_first': "   pairs.clear();\n   VectorPtr<{T} *> *{v} = &{g};\n   bs.write(BYTE({v}->size()));\n",
 'C_n_before_clear': "   VectorPtr<{T} *> *{v} = &{g};\n   BYTE n{v} = {v}->size();\n   pairs.clear();\n   bs.write(n{v});\n",
 'D_setsize': "   VectorPtr<{T} *> *{v} = &{g};\n   pairs.setSize(0);\n   bs.write(BYTE({v}->size()));\n",
 'E_write2': "   VectorPtr<{T} *> *{v} = &{g};\n   pairs.clear();\n   BYTE n{v} = {v}->size();\n   bs.write(sizeof(n{v}), &n{v});\n",
}
lists = [('ComponentDefinition','clist','componentDefs'),('WeaponDefinition','wlist','weaponDefs')]
env = dict(os.environ, SS_WORK='work/lead')
for name, tpl in V.items():
    s = src
    for T,v,g in lists:
        o = OLD.format(T=T,v=v,g=g)
        assert o in s, o
        s = s.replace(o, tpl.format(T=T,v=v,g=g))
    p = 'work/lead/code/esCSDelegate.cpp'
    open(p,'w').write(s)
    r = subprocess.run([sys.executable.replace('python3','python3'), '-I', '../scripts/try_func.py', '../'+p, 'sendConnectInfo', '0x45cecc'], cwd='work', env=env, capture_output=True, text=True)
    print(f"{name:20s}", (r.stdout or r.stderr).splitlines()[0] if (r.stdout or r.stderr) else '?')
