# Pair the functions of retail 1.000 and the 1.002 patch exe (objdump, analyze_binary.py, extract_rtti.py, crossbuild_match.py) into work/p1/pairs_1000_1002.csv; input of patch_step_diff.py. usage: sh scripts/probes/patch_step_pairs.sh
set -e
cd /home/olli/claude/transfer/linux_kit/starsiege
for b in 1000_retail 1002_patch; do
  exe=data/builds/Starsiege_$b.exe; out=work/p1/out_$b
  objdump -d -M intel $exe > work/p1/$b.asm
  python3 -I scripts/analyze_binary.py $exe work/p1/$b.asm $out > work/p1/$b.analyze.log 2>&1
  python3 -I scripts/extract_rtti.py $exe $out > work/p1/$b.rtti.log 2>&1
done
python3 -I scripts/crossbuild_match.py work/p1/out_1000_retail work/p1/out_1002_patch work/p1/pairs_1000_1002.csv > work/p1/match.log 2>&1
tail -3 work/p1/match.log
