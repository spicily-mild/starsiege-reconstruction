# helper for the vehicleOrders loop: source this, then use pf / fd
export SS_WORK=work/matcher5 SS_SWAPS=work/matcher5/swaps.txt
R=/home/olli/claude/transfer/linux_kit/starsiege
pf() { (cd $R/work && ../.venv/bin/python -I ../scripts/port_file.py ${1:-vehicleOrders} --all 2>&1 | tail -${N:-40}); }
fd() { (cd $R/work && ../.venv/bin/python -I ../scripts/funcdiff.py ${OBJ:-matcher5/vehicleOrders.obj} "$@" 2>&1 | head -${N:-40}); }
