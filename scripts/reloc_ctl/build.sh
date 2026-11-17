#!/bin/sh
# Control experiment for .reloc order: 5 objects (3,9,5,13,7 functions) linked 1-2-3-4-5 and 3-1-5-2-4 into work/reloc_ctl/L<order>/.
# Run from repo root. Then: .venv/bin/python scripts/reloc_ctl/runs.py 12345 31524 ; .venv/bin/python scripts/reloc_ctl/by_object.py 12345 31524
R=$(pwd); W=$R/work/reloc_ctl; mkdir -p $W; cp $R/scripts/reloc_ctl/o?.cpp $W/; cd $W
F='-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32'
for f in o1 o2 o3 o4 o5; do $R/tools/bcc32 $F -c $f.cpp 2>&1 | grep -v '^wine:' | grep -i error; done
for ord in "1 2 3 4 5" "3 1 5 2 4"; do
 n=$(echo $ord|tr -d ' '); rm -rf L$n; mkdir L$n; cp o?.obj L$n/; cd L$n
 { printf '%s\r\n' '-LC:\BC5\LIB -c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+'; set -- $ord; while [ $# -gt 1 ]; do printf 'o%s.obj+\r\n' $1; shift; done; printf 'o%s.obj\r\n' $1; printf '%s\r\n' t.exe t.map 'import32.lib cw32mt.lib'; } > t.rsp
 $R/tools/ilink32 @t.rsp 2>&1 | grep -v '^wine:' | grep -v 'Turbo Incremental'; cd ..
done
