#!/bin/bash
# dc05: private scoring copy. Other agents' .inc files are replaced by `break;` (they may be mid-edit); mine (070,073-076,078-092 + standins.h) live.
# usage (repo root): SS_WORK=work/dc05 recon/program/tools_dc05/score.sh [--case VALUE] [--all]
set -e
cd "$(dirname "$0")/../../.."
export SS_WORK=work/dc05
D=$SS_WORK/code/datCC; rm -rf $D; mkdir -p $D $SS_WORK/code
for f in recon/program/code/datCC/*; do b=$(basename $f); n=${b%%_*}
  case $n in 070|073|074|075|076|078|079|080|081|082|083|084|085|086|087|088|089|090|091|092) cp $f $D/$b;; *.h|README.txt) ;; *) echo "break;" > $D/$b;; esac; done
sed "/^#endif/,\$d" recon/program/code/datCC/standins.h > $D/standins.h; cat recon/program/tools_dc05/standins_dc05.h >> $D/standins.h; echo "#endif" >> $D/standins.h
sed 's#^   switch (id)#   if (id == 0x7fffffff) con->printf(argv[1], argv[2], argv[3], argv[4], argv[5], argv[6], argv[7], argv[8]);   // SCORING COPY ONLY\n   int hot = argc; if (id == 0x7ffffffe) { hot += hot * 3; hot ^= hot + 1; hot -= hot * 5; hot |= hot + 2; hot += hot * 7; hot ^= hot + 3; hot -= hot * 9; hot |= hot + 4; con->printf("x", hot, hot + 1, hot * 2); }   // SCORING COPY ONLY (a hot local takes edi, as in the whole function)\n&#' recon/program/code/DatPlugin_cc.cpp > $SS_WORK/code/DatPlugin_cc.cpp
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/DatPlugin_cc.cpp consoleCallback 0x41092c | head -3
.venv/bin/python -I scripts/switch_cases.py $SS_WORK/tf/DatPlugin_cc.obj @DatPlugin@consoleCallback 0x41092c --frame --regs --ids recon/program/code/DatPlugin_p1.cpp "$@" | grep -v MISSING
