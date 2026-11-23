cd /home/olli/claude/transfer/linux_kit/starsiege/work
export SS_WORK=work/esshape SS_SWAPS=work/esshape/swaps.txt
pf() { ../.venv/bin/python -I ../scripts/port_file.py esShapeInstance "$@"; }
fd() { (cd /home/olli/claude/transfer/linux_kit/starsiege && .venv/bin/python -I scripts/funcdiff.py work/esshape/esShapeInstance.obj "$@"); }
