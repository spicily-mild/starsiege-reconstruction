# hiddenbutton run, 2026-12-01
Bounds: 0x5003e4-0x500570 (5 functions, 396 B, no literals). 0x500380-0x5003e3 is GuiPriorityDlgCtrl's onMessage (Ghidra: its vtable slot 51, calls Responder::onMessage), not ours; 0x500570 on is helperSet_500570.cpp. Class has no constructor in range (inline elsewhere).
Files: recon/include/guiHiddenButton_p.h, recon/program/code/simGuiHiddenButton.cpp. Names are guesses (0.3): consoleOnAction (+0x1bc, bool).

| addr | function | verdict |
|---|---|---|
| 0x5003e4 | onAction (if flag setConsoleEnabled(true) else ActiveCtrl::onAction) | EXACT 100% (port_file.py) |
| 0x5003fc | write (3 zero Int32 from one variable `zero`, then the bool, then Parent::write) | EXACT |
| 0x50047c | read (3 reads into one dummy, `sio.read(&consoleOnAction)` inlined, Parent::read) | EXACT |
| 0x50050c | inspectRead (field 0x62251) | EXACT (twin code) |
| 0x500538 | inspectWrite | EXACT (twin code) |

Compiler notes: write with one shared `Int32 zero` gives the shared esi zero and `this` spilled; three separate variables or casts do not. read's inlined StreamIO::read(bool*) with the member address directly reproduces the dead sete.
Twin line to drop from tools/swaps.txt: `recon/twins/int/code/GuiHiddenButton_50050c.cpp 50050c` (replaced by the new line).
Gate: tools/check_state --full ALL CHECKS PASSED (one run). name_conflicts: 0 UNRESOLVED-AFTER-SWAP. lib_extern_check: 0 flagged.
Lab proposals: none. The three persisted Int32 (written 0, read and dropped) are probably retired fields of the 1998 SimGui::HiddenButton (guess).

```records
class_run
  file: simGuiHiddenButton.cpp
  retail_range: 0x5003e4-0x500570
  runs: 1
  written: 5
  exact_swapped: 5
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none (constructor inline elsewhere)
  report: recon/notes/reports/hiddenbutton_2026-12-01.md
```
