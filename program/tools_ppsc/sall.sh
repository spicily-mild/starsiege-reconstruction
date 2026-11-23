#!/bin/sh
# -S similarity of every function not exact
cd /home/olli/claude/transfer/linux_kit/starsiege
for f in "writePacket 0x419a88" "readPacket 0x419bc0" "onDeleteNotify 0x419cf8" "onRemove 0x419e0c" "onAdd 0x419f00" "onTimeEvent 0x41a014" "processEvent 0x41a064" "processRecorderStream 0x41a0c8" "onSimTimerEvent 0x41a39c" "sub_41a498 0x41a498" "beginRecording 0x41a4dc" "execRecordingScript 0x41aa70"; do
  set -- $f
  r=$(recon/program/tools_ppsc/fd.sh $1 $2 -S 2>&1)
  echo "$1 $2: $(echo "$r" | head -1 | sed 's/.*similarity//') $(echo "$r" | grep -c 'identical after')"
done
