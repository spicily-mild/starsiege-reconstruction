#!/bin/bash
# usage: tryfd.sh FILE VARIANTS SYM ADDR SIZE label...   (repo root; SS_WORK/SS_SWAPS set by caller)
# applies each variant with try_variants --keep, prints the funcdiff -S head (SHOW lines), restores FILE and the headers from backups.
F=$1; V=$2; SYM=$3; ADDR=$4; SZ=$5; shift 5
NAME=$(basename $F .cpp)
cp $F $SS_WORK/_bk.cpp; mkdir -p $SS_WORK/_bkh; cp recon/include/simGuiHud*.h $SS_WORK/_bkh/
for l in "$@"; do
  .venv/bin/python -I scripts/try_variants.py $NAME $F $V --keep $l >/dev/null 2>&1
  echo "== $l"
  (cd work; ../.venv/bin/python -I ../scripts/funcdiff.py ${SS_WORK#work/}/$NAME.obj "$SYM" $ADDR $SZ ${FD:--S} 2>&1 | head -${SHOW:-1})
  cp $SS_WORK/_bk.cpp $F; cp $SS_WORK/_bkh/*.h recon/include/
done
