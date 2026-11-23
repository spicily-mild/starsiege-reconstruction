#!/bin/sh
# waitdel: one permuter run each on the three near-miss functions of waitRoomDelegate.cpp (results in recon/notes/permuter/)
cd /home/olli/claude/transfer/linux_kit/starsiege
export SS_WORK=work/waitdel SS_SWAPS=work/waitdel/swaps.txt
for x in "WaitRoomDelegate::preRender(|@SimGui@WaitRoomDelegate@preRender|0x53c6f8" "WaitRoomDelegate::onMessage(|@SimGui@WaitRoomDelegate@onMessage|0x53bc08" "WaitRoomDelegate::onNewContentControl(|@SimGui@WaitRoomDelegate@onNewContentControl|0x53c8c8"; do
  f=${x%%|*}; r=${x#*|}; s=${r%%|*}; a=${r#*|}
  timeout 1500 .venv/bin/python -I scripts/cpp_permuter.py recon/program/code/waitRoomDelegate.cpp "$f" "$s" $a --depth 2 --max 60 2>&1 | tail -6
done
