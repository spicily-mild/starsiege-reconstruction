#!/bin/sh
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/shield SS_SWAPS=work/shield/swaps.txt
F=recon/program/code/shieldState.cpp
for x in "ShieldState::predictAction(|@ShieldState@predictAction$|0x466178" "ShieldState::applyAction(|@ShieldState@applyAction$|0x466238" "ShieldState::unpack(|@ShieldState@unpack$|0x466438" "ShieldState::hit(|@ShieldState@hit$|0x4658a4" "ShieldState::tick(|@ShieldState@tick$|0x465e34"; do
  fn=${x%%|*}; r=${x#*|}; sym=${r%%|*}; addr=${r#*|}
  echo "=== $fn"
  .venv/bin/python -I scripts/cpp_permuter.py $F "$fn" "$sym" $addr --depth 2 --beam 3 --max 60 --out recon/program/tools_shield/perm_$(echo $fn | tr -c 'A-Za-z' _) 2>&1 | tail -15
done
