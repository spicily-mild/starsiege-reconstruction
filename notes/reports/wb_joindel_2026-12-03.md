# wb_joindel 2026-12-03 (SimGui::JoinDelegate 0x535478-0x537ea8)
Parts written from the exact functions of joinDelegate.cpp (sliced by line range, same includes + the three extern lines). swap_preflight PASS (SS_WORK=work/wb_joindel):
- joinDelegate_x1.cpp 535b58 6e33bb: AddressBook::load 0x535b58 (298 B), saveDefault 0x535c84, save 0x535c94 (3 exact, strict try_func; O3b header stripped, MIDDW widened)
- joinDelegate_x2.cpp 536080 6e3633: onAdd, onRemove, setupConnectionCombo (3 exact, 404 B)
- joinDelegate_x4.cpp 536a44 6e375a: pingAll 138 B
- joinDelegate_x5.cpp 536eac 6e3813: pickServer 599 B
- joinDelegate_x6.cpp 53780c 6e3920: saveConnectionType 54 B
Exact but NOT swappable alone (files kept, preflight FAIL, reason = literal block starts mid-dword because the previous function's literal shares the dword; needs the DIFF neighbour in the same part):
- joinDelegate_x3.cpp updateButtons 0x536514 (579 B): data starts 0x6e36be (unaligned; neighbour showList 0x536214 is DIFF)
- joinDelegate_x7.cpp preRender 0x536870 (468 B, SAME-SHAPE strict 100%): literals start 0x6e372f (unaligned, after pollMaster) and the statics statusBlink/lastBlinkTime sit at 0x6e3394 (two-piece _DATA, placement asserts)
- joinDelegate_x8.cpp joinSelected 0x536ce8 (181 B, SAME-SHAPE): literals start 0x6e37c5 (unaligned, after checkSelected)
So pollMaster+preRender, checkSelected+joinSelected, showList+updateButtons each need the DIFF function matched first.
Not in a part: JoinDelegate ctor 0x535f74 (C30).
DIFF / functional:
0x536758 | pollMaster | 280 | functional (REGISTERS-ONLY, try_func -S; strict 90.4%): retail cDel in edi, master/address in esi, ours reverse. Variants: cDel declared first/late, master+address merged (structure moves to 72.6%): no change. Permuter started, result not read.
0x536ad0 | checkSelected | 536 | DIFF (95.9% best by try_func strict with a spill pad `char *junk[2]` after buf, code/w3.cpp in work/wb_joindel/code; the committed file is 89.7%): retail frame 0x10c vs ours 0x104; retail stores hasPassword=true BEFORE the `add esp,0x10` that follows the sscanf (ours after); with the `int row = phones->selectedRow` split (v3, 94.0%) edx/ecx scheduling of the phone row and the passworded test (dl/cl) still differ. Stop rule.
NOT WORKED: readQuoted (prev. report, stop rule), showList 0x536214 (21%), onGameInfo 0x537104 (5%), setupAddDialog 0x537900 (67.7%), addFromDialog/onDialogPop (p5 swapped), onNewContentControl 0x537194, onMessage 0x537324 (draft present, unplaced).
Requests: add the five lines above to tools/swaps.txt (check_state not run, by brief). Names are the draft's guesses. onDialogPush skipped (p4).
```records
class_run
  file: recon/program/code/joinDelegate.cpp
  retail_range: 0x535478-0x537ea8
  runs: 2
  written: 8
  exact_swapped: 8
  exact_waiting: 3
  functional: 1
  diff: 2
  left: 6
  report: recon/notes/reports/wb_joindel_2026-12-03.md
```
