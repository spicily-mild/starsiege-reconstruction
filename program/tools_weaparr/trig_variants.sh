#!/bin/bash
# tries spellings of the effectId test in weaponArray_p9.cpp (trigger, forceTrigger); prints the similarity lines for each
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/weaparr SS_SWAPS=work/weaparr/swaps.txt
cp recon/program/code/weaponArray_p9.cpp work/weaparr/p9.bak
for v in A B C; do
  cp work/weaparr/p9.bak recon/program/code/weaponArray_p9.cpp
  python3 - $v <<'PY'
import sys
v=sys.argv[1]
p='recon/program/code/weaponArray_p9.cpp'
s=open(p).read()
if v=='A':
    s=s.replace('// 0x498618','static inline bool hasEffect(WeaponData *d) { return d->effectId != -1; }\n\n// 0x498618',1).replace('if (data->effectId != -1)','if (hasEffect(data))')
elif v=='B':
    s=s.replace('   if (data->effectId != -1)\n','   WeaponData *d = data;\n   if (d->effectId != -1)\n')
else:
    s=s.replace('   if (data->effectId != -1)\n','   int eid = data->effectId;\n   if (eid != -1)\n')
open(p,'w').write(s)
PY
  echo "== $v"
  .venv/bin/python -I scripts/port_file.py recon/program/code/weaponArray_p9.cpp 2>&1 | grep "rigger" | grep -v hint | cut -c1-200
  .venv/bin/python -I scripts/funcdiff.py work/weaparr/weaponArray_p9.obj '@Weapon@forceTrigger$qqrv' 0x498768 2>&1| head -1
done
cp work/weaparr/p9.bak recon/program/code/weaponArray_p9.cpp
echo done
