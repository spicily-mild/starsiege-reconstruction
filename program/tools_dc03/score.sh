#!/bin/bash
# dc03: score only cases 021-024 (+ standins.h) against stubs for all other cases (other agents' .inc files may not compile at the moment).
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=work/dc03
D=$SS_WORK/code/datCC
rm -rf $D; mkdir -p $D
sed "s/char pad1cc\[0x1cc - 0x1cc\];//" recon/program/code/datCC/standins.h > $D/standins.h
for f in recon/program/code/datCC/*.inc; do b=$(basename $f)
  case $b in 02[1-4]_*) cp $f $D/$b;; *) printf 'break;\n' > $D/$b;; esac; done
sed 's|^   switch (id)|   if (id == 0x7fffffff) con->printf(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8], argv[9], argv[10], argv[11], argv[12], argv[13], argv[14], argv[15], argv[16], argv[17], argv[18], argv[19], argv[20], argv[21], argv[22], argv[23], argv[24]); if (id == 0x7ffffffe) con->printf((char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this, (char *)this);   // SCORING COPY ONLY\n&|' recon/program/code/DatPlugin_cc.cpp | sed "1i ${PRAGMA:-//}" > $SS_WORK/code/DatPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/DatPlugin_cc.cpp consoleCallback 0x41092c | head -8
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp "$@" | grep -v MISSING | grep -E "^(6[3567]|case|@@|[!+-])|rror" | head -${HEAD:-80}
