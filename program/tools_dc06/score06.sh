#!/bin/bash
# dc06: score only my cases (093-098) in a private copy of datCC where every other .inc is a `break;` stub (other agents' files may not compile). usage: score06.sh [--case V]
cd "$(dirname "$0")/../../.."
export SS_WORK=${SS_WORK:-work/dc06}
rm -rf $SS_WORK/code; mkdir -p $SS_WORK/code/datCC
cp recon/program/code/datCC/standins.h $SS_WORK/code/datCC/
for f in recon/program/code/datCC/*.inc; do b=$(basename $f)
  case $b in 09[3-8]_*) cp $f $SS_WORK/code/datCC/;; *) printf 'break;\n' > $SS_WORK/code/datCC/$b;; esac; done
sed 's|^   switch (id)|   if (id == 0x7fffffff) con->printf(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);   // SCORING COPY ONLY\n&|' recon/program/code/DatPlugin_cc.cpp > $SS_WORK/code/DatPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/DatPlugin_cc.cpp consoleCallback 0x41092c | grep -E "^Error" | head
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp "$@" | grep -E "^ *(90|76|79|118|119|120)\b|table|case|hunk|insert|delete|replace|SIZE"
