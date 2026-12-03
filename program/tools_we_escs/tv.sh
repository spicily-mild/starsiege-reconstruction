#!/bin/bash
# usage: tv.sh 'python-replace-old' 'new' : apply to a fresh copy of esCSDelegate.cpp in work/we_escs/code/d.cpp and run try_func on SYM ADDR
cp recon/program/code/esCSDelegate.cpp work/we_escs/code/d.cpp
python3 - "$1" "$2" <<'PY'
import sys
s=open('work/we_escs/code/d.cpp').read()
o,n=sys.argv[1].encode().decode('unicode_escape'),sys.argv[2].encode().decode('unicode_escape')
assert o in s
open('work/we_escs/code/d.cpp','w').write(s.replace(o,n))
PY
.venv/bin/python -I scripts/try_func.py work/we_escs/code/d.cpp "$3" $4 2>&1 | tail -${5:-6}
