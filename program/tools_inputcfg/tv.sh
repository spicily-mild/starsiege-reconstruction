# usage: tv.sh NAME VARIANTSFILE [regex]   (run from anywhere; paths under recon/program/tools_inputcfg)
R=/home/olli/claude/transfer/linux_kit/starsiege
cd $R/work && ../.venv/bin/python -I ../scripts/try_variants.py ${1:-inputConfig} $R/recon/program/code/${1:-inputConfig}.cpp $R/recon/program/tools_inputcfg/$2 --show "${3:-.}" 2>&1 | tail -${N:-30}
