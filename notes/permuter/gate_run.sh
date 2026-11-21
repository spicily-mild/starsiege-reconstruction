cd /home/olli/claude/transfer/linux_kit/starsiege
# The plants are kept as *.cpp.txt (a .cpp under recon/ confuses port_file.py, which finds files by name); copy them to work/perm_gate/<g>/program/code/<name>.cpp before a rerun.
P=".venv/bin/python -I scripts/cpp_permuter.py"
for g in orig1 g1; do f=$( [ $g = orig1 ] && echo recon/program/code/tank_p1a.cpp || echo work/perm_gate/g1/program/code/tank_p1a.cpp ); $P $f "Tank::tick(" '@Tank@tick$' 0x42ef94 --depth 2 --out work/perm_gate/out_$g 2>&1 | grep -E "^start|^best|EXACT" ; done
$P work/perm_gate/g2/program/code/herc_p1.cpp "Herc::initialize(" '@Herc@initialize$' 0x49b5ec --depth 5 --out work/perm_gate/out_g2 2>&1 | grep -E "^start|^best|EXACT|better"
$P recon/program/code/Weapon_p1.cpp "WeaponArray::applyList(" '@WeaponArray@applyList$' 0x495794 --depth 1 --max 1 --out work/perm_gate/out_orig3 2>&1 | grep -E "^start"
for g in g3 g4; do $P work/perm_gate/$g/program/code/Weapon_p1.cpp "WeaponArray::applyList(" '@WeaponArray@applyList$' 0x495794 --depth 2 --out work/perm_gate/out_$g 2>&1 | grep -E "^start|^best|better" ; done
