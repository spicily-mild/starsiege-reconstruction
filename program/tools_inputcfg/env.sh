# helper for the inputConfig loop: source this, then use pf / fd
export SS_WORK=work/matcher6 SS_SWAPS=work/matcher6/swaps.txt
R=/home/olli/claude/transfer/linux_kit/starsiege
pf() { (cd $R/work && ../.venv/bin/python -I ../scripts/port_file.py ${1:-inputConfig} --all 2>&1 | tail -${N:-60}); }
fd() { (cd $R/work && ../.venv/bin/python -I ../scripts/funcdiff.py ${OBJ:-matcher6/inputConfig.obj} "$@" 2>&1 | head -${N:-40}); }
