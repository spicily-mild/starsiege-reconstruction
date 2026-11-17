#!/bin/sh
# Build the two-file test program for the delinker (docs/DELINK.md stage 2) in work/delink2/ with the project's compiler
# flags and ILINK32. Result: work/delink2/t.exe + t.map (ground truth: we know both objects). Run from the repo root.
# NOTE: ILINK32 must be driven by a RESPONSE FILE (as BORLAND.MAK does). On the command line the object right after
# `c0w32.obj+` is silently dropped ("Unresolved external WinMain").
set -e
R=$(cd "$(dirname "$0")/../.." && pwd); W=$R/work/delink2; mkdir -p $W; cp $R/scripts/delink_test/t*.cpp $R/scripts/delink_test/t*.h $W/
cd $W
F='-5 -O2 -a4 -f- -ff -k- -x- -pr -Jg -V -P -tWE -DBORLAND -DSTRICT -DEXPORT= -DWIN32'
for f in tmain tbody; do $R/tools/bcc32 $F -c $f.cpp 2>&1 | grep -v '^wine:' | grep -i error || true; done
printf '%s\r\n' '-LC:\BC5\LIB -c -w-dup -V4.0 -s -m -v -Tpe -aa c0w32.obj+' 'tmain.obj+' 'tbody.obj' 't.exe' 't.map' 'import32.lib cw32mt.lib' > t.rsp
rm -f t.exe t.map t.il* t.tds
$R/tools/ilink32 @t.rsp 2>&1 | grep -v '^wine:' | grep -v 'Turbo Incremental' || true
ls -la t.exe t.map
