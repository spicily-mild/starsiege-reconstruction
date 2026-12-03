# wa_guibutton (SimGui::GuiButton, 0x4d7154-0x4d8db0)
Open: setBack 0x4d7270 (96 B, draft in simGuiButton.cpp, part file simGuiButton_x1.cpp): 80.0% (try_func.py). Retail loads eax=ebx right after the first store and reuses ecx/edx differently; 5 spellings (order, this->, local) did not move it (best 80.0%). DIFF at stop rule.
NOT WORKED: 0x4d78d0-0x4d87d0 (3 fns, 3840 B), 0x4d8878 (1336 B): time budget.
```records
class_run:
  file: simGuiButton_x1.cpp
  retail_range: 0x4d7270-0x4d72d0
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 4
  report: recon/notes/reports/wa_guibutton_2026-12-03.md
```
