#!/bin/sh
# usage: tryteam.sh 'replacement for the team tie/less lines'; run from repo root; restores the file afterwards
export SS_WORK=work/playerlist1 SS_SWAPS=work/playerlist1/swaps.txt
F=recon/program/code/simGuiPlayerList.cpp
cp $F work/playerlist1/orig.txt
python3 - "$1" <<'PY'
import sys,re
p='recon/program/code/simGuiPlayerList.cpp'
s=open(p).read()
i=s.index('      case 1:\n')+len('      case 1:\n'); j=s.index('         break;',i)
open(p,'w').write(s[:i]+'         '+sys.argv[1]+'\n'+s[j:])
PY
(cd work; ../.venv/bin/python -I ../scripts/port_file.py simGuiPlayerList --all >/dev/null 2>&1; ../.venv/bin/python -I ../scripts/funcdiff.py playerlist1/simGuiPlayerList.obj comparePlayers 0x4e43a4 -s 2>&1 | sed -n 1p)
cp work/playerlist1/orig.txt $F
