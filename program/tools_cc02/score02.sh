#!/bin/bash
# cc02 private scoring: copies fearCC to work/cc02/code/fearCC, keeps only cc02's .inc files (orders 036-039, 042-046), others become stubs.
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc02
rm -rf $SS_WORK/code/fearCC; mkdir -p $SS_WORK/code/fearCC
for f in recon/program/code/fearCC/*.inc; do
  b=$(basename $f); n=${b:0:3}
  case $n in 036|037|038|039|042|043|044|045|046) cp $f $SS_WORK/code/fearCC/$b;; *) printf '// stub\nbreak;\n' > $SS_WORK/code/fearCC/$b;; esac
done
grep -v "Delegate_p.h" recon/program/code/fearPlugin_cc.cpp | sed 's|^   bool flag = false;.*|&\n   if (id == 0x7fffffff) scoreTouch(\&clientManager, \&serverManager, \&pm, \&clientPM, \&serverPM, \&flag);|; s|^const char \*ESBasePlugin::consoleCallback|void scoreTouch(void *, void *, void *, void *, void *, void *);\n&|' > $SS_WORK/code/fearPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 | head -8
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/fearPlugin_cc.obj @ESBasePlugin@consoleCallback 0x4afd38 --frame --regs --ids recon/program/code/fearPlugin.cpp "$@" | grep -v MISSING
