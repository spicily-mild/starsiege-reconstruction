# wb_guibutton (SimGui::GuiButton, 0x4d7154-0x4d8db0), second pass
0x4d8878 | setStyle | 1334 B | EXACT (try_func.py strict, 100.0%); part recon/program/code/simGuiButton_x2.cpp, swap_preflight PASS. Form: `Int32 st = newStyle; style = st; switch (st)` (other spellings 94.5% / 91.7%).
0x4d78d0 | renderStyle7 | 1400 B | DIFF 72.3% (try_func.py). Fixes found (draft recon/program/tools_wb_guibutton/simGuiButton_draft_g6.txt): the text tag is Control::helpTag (+0x188, class_layout), not +0x84 / +0x1c8; locals DWORD col and Point2I at at function top (col at -8); in the multiFont block lineH, tp, txt, buf, then the two Vector<Int32> declared in that order (vectors then sit lowest, as in retail). Still differs: retail frame 0x1f4 vs 0x1c0 and retail keeps bool(multiFont) test without a stack temp, sfc spilled to [ebp-4] (ours takes esi), inline set() temps. Stop rule not yet reached (3 rounds on layout, no register fix).
0x4d7e4c | renderDefault | 1472 B | DIFF 78.5% (try_func.py), draft g6: `bool focus = this == root->getFirstResponder()` declared after `GFXBitmap *bmL,*bmR; DWORD col;`; `if (active) {...} else {...}` order; `col = focus ? 0xec : 0xef`, `getBitmap(focus ? 14 : 13)`, `a.y += extent.y - 1`. Still differs from 0x4d806b: retail stores b.x directly and b.y through a temp [ebp-0x44] (b.set form gave 78.5%, plain assign 78.8%); drawLine2d col temps (-0x48 / -0x4c).
0x4d8410 | renderPlain | 960 B | DIFF 63.3% (try_func.py). Retail spills every getBitmap index (inline temp [ebp-8..]) and the array pointer in the style 0 / default inactive path ([ebp-0x10]); ours puts the index in edi. 3 spellings (explicit index local, shared ix) did not help (64.4 / 55.7%). Permuter run timed out (600 s, no output).
Requests: swap line `recon/program/code/simGuiButton_x2.cpp 4d8878` (no DATA). The drafts in simGuiButton.cpp could take the helpTag change and the g6 forms (existing file, not edited here).
```records
class_run:
  file: simGuiButton_x2.cpp
  retail_range: 0x4d78d0-0x4d8db0
  runs: 2
  written: 4
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 3
  left: 0
  report: recon/notes/reports/wb_guibutton_2026-12-03.md
```
