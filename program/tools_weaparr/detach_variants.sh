#!/bin/bash
# tries inline-helper spellings of the useAmmo == 0 test of Weapon::detachFromReactor in a scratch copy (weaponArray_pv.cpp, not a part)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/weaparr SS_SWAPS=work/weaparr/swaps.txt
for e in '(unsigned)*(const char *)&d->useAmmo < 1' '((unsigned)*(const char *)&d->useAmmo < 1) ? 1 : 0'; do
  cat > recon/program/code/weaponArray_pv.cpp <<EOT
#include "Weapon.h"
extern void reactorDetach(void *reactor, float *value);
static inline int noAmmo(WeaponData *d) { return $e; }
void Weapon::detachFromReactor(void *reactor)
{
   if (noAmmo(data) && reactor)
      reactorDetach(reactor, &charge);
   attached = false;
}
EOT
  echo "== $e"
  .venv/bin/python -I scripts/port_file.py recon/program/code/weaponArray_pv.cpp 2>&1 | grep detach | cut -c1-210
done
rm -f recon/program/code/weaponArray_pv.cpp
echo done
