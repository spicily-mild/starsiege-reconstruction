#!/bin/sh
# Run the 1.004 naming pipeline passes on the retail 1.000 exe. usage (repo root): sh scripts/run_retail_passes.sh
# Output goes to work/out1000/ (git-ignored: contains Tribes-derived source indexes). Log: work/out1000/passes.log
set -e
cd "$(dirname "$0")/.."
O=work/out1000; EXE=work/bin/Starsiege_1000_retail.exe; ASM=work/text1000.asm; P="python3 -I"
mkdir -p work/bin $O
[ -f $EXE ] || cp data/builds/Starsiege_1000_retail.exe $EXE
[ -f $ASM ] || objdump -d -M intel --no-show-raw-insn $EXE > $ASM
$P scripts/analyze_binary.py $EXE $ASM $O
$P scripts/extract_rtti.py $EXE $O
$P scripts/make_retail_function_list.py $O
$P scripts/index_source_strings.py tribes $O/src_strings.csv $O/src_functions.csv
$P scripts/parse_src_classes.py tribes $O/src_classes.csv
$P scripts/match_strings.py $O
$P scripts/verify_matches.py $O tribes $ASM
$P scripts/propose_sub_names.py $O
$P scripts/name_virtual_overrides.py $O $ASM
