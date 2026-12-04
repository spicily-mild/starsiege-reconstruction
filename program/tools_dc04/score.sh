#!/bin/bash
# dc04: scores only dc04's cases; every other .inc is replaced by a stub in a private copy under $SS_WORK (so other agents' half-written files do not break it).
cd "$(dirname "$0")/../../.."
export SS_WORK=work/dc04
rm -rf $SS_WORK/code; mkdir -p $SS_WORK/code/datCC
cp recon/program/code/datCC/standins.h $SS_WORK/code/datCC/
[ -n "$EXP" ] && python3 -I recon/program/tools_dc04/exp.py $SS_WORK/code/datCC/standins.h
for f in recon/program/code/datCC/*.inc; do b=$(basename $f); n=${b%%_*}
  case " 025 026 027 029 030 031 035 036 042 047 048 055 058 059 063 065 066 067 069 " in *" $n "*) cp $f $SS_WORK/code/datCC/$b;; *) echo "break;" > $SS_WORK/code/datCC/$b;; esac; done
sed 's|^   switch (id)|   if (id == 0x7fffffff) con->printf(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);\n&|' recon/program/code/DatPlugin_cc.cpp > $SS_WORK/code/DatPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/DatPlugin_cc.cpp consoleCallback 0x41092c 2>&1| head -4
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp "$@" | grep -v MISSING
