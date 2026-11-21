# cpp_permuter.py on the stop-rule functions (2026-11-20, after the gate passed 4/4); results in recon/notes/permuter/<tag>/
cd /home/olli/claude/transfer/linux_kit/starsiege
P=".venv/bin/python -I scripts/cpp_permuter.py"
run() { echo "== $3 $4"; $P "$@" --depth 3 --beam 3 2>&1 | grep -E "^start|^best|EXACT"; }
run recon/program/code/SaveGame.cpp "SaveGame::loadSlotFile(" '@SaveGame@loadSlotFile$' 0x556b4c
run recon/program/code/Weapon_p1.cpp "WeaponArray::applyList(" '@WeaponArray@applyList$' 0x495794
run recon/program/code/herc_p1.cpp "Herc::tick(" '@Herc@tick$' 0x49afbc
run recon/program/code/tank_p3.cpp "Tank::read(" '@Tank@read$' 0x4369f0
run recon/program/code/tank_p2.cpp "Tank::sub_431064(" '@Tank@sub_431064$' 0x431064
run recon/program/code/tank_p2.cpp "Tank::getEyePosition(" '@Tank@getEyePosition$' 0x430cc4
run recon/program/code/tank_p3.cpp "Tank::readPacketControlled(" '@Tank@readPacketControlled$' 0x436914
run recon/program/code/tank_p3.cpp "Tank::packUpdate(" '@Tank@packUpdate$' 0x435b7c
