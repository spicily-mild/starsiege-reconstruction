#!/bin/bash
# cc07 scoring copy: real fearPlugin_cc.cpp + stand-in lines for cases 111-144 + the head-local address line, under work/cc07 only. usage: cc07_score.sh [switch_cases args]
cd "$(dirname "$0")/../../.."
export SS_WORK=work/cc07
rm -rf $SS_WORK/code/fearCC; mkdir -p $SS_WORK/code/fearCC
for f in recon/program/code/fearCC/*.inc; do b=$(basename $f); n=${b%%_*}
  case " 111 112 113 114 118 119 120 121 122 124 125 127 128 129 130 131 135 136 " in *" $n "*) cp $f $SS_WORK/code/fearCC/$b;; *) echo "break;" > $SS_WORK/code/fearCC/$b;; esac; done
python3 -I - <<'PY'
s=open('recon/program/code/fearPlugin_cc.cpp').read()
add=open('recon/program/tools_cc_skel/cc07_standins.txt').read()
k='inline PlayerManager *findPlayerManager'
s=s.replace(k,add+'\n'+k,1)
s=s.replace('   bool flag = false;','   bool flag = false;\n   if (id == 0x7fffffff) scoreTouch(&clientManager, &serverManager, &pm, &clientPM, &serverPM, &flag);',1)
s=s.replace('const char *ESBasePlugin::consoleCallback','void scoreTouch(void *, void *, void *, void *, void *, void *);\nconst char *ESBasePlugin::consoleCallback',1)
open('work/cc07/code/fearPlugin_cc.cpp','w').write(s)
PY
.venv/bin/python -I scripts/try_func.py $SS_WORK/code/fearPlugin_cc.cpp consoleCallback 0x4afd38 2>&1 | head -${HEADN:-25}
