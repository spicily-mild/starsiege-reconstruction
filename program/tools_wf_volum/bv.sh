#!/bin/bash
# usage: bv.sh "<BitSet16 extra members>"   (header local: flagsGet original)
cd /home/olli/claude/transfer/linux_kit/starsiege
C=work/wf_volum/code
cp recon/include/simVolumetric_p.h $C/simVolumetric_p.h
cp tribes/darkstar/Core/inc/bitset.h $C/bitset.h
python3 - "$1" <<'PY'
import sys
p='work/wf_volum/code/bitset.h'
s=open(p).read()
a="   BitSet16(BitMask16 s)                  { bset = s; }"
assert a in s
s=s.replace(a,a+"\n   "+sys.argv[1],1)
open(p,'w').write(s)
PY
for s in "drawCube 0x65e618" "inspectWrite 0x65fce0" "inspectRead 0x6600a0" "write 0x660cd0"; do set -- $s; echo "$1: $(.venv/bin/python -I scripts/try_func.py $C/simVolumetric2.cpp $1 $2 2>&1 | head -1 | cut -c1-100) $(.venv/bin/python -I scripts/funcdiff.py work/wf_volum/tf/simVolumetric2.obj $1 $2 --slots 2>&1 | head -1| cut -c1-20)"; done
