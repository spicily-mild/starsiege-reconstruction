# wa_inputcfgdel 2026-12-03: SimGui::InputConfigDelegate 0x54862c-0x54a408

Draft inputConfigDelegate.cpp (existing) copied to recon/program/tools_wa_inputcfgdel/wa_icd_t.cpp.txt and fixed; exact functions cut into new parts.

Swaps lines (all swap_preflight PASS, no check_state run):
recon/program/code/inputConfigDelegate_x1.cpp 54862c 6e6a84
recon/program/code/inputConfigDelegate_x2.cpp 549480
recon/program/code/inputConfigDelegate_x3.cpp 549d4c 6e6ab0

Functions:
- onInputEvent 0x54862c (880 B, guess name 0.3): EXACT (was 95.6%). Fix: `showPage(hasAxial ? 2 : 3)` instead of next++.
- loadDefaults 0x549480 (286 B): EXACT (was 11%). Fix: early return form `dlg = getTopDialog(); if (!dlg || dlg->getTag() != 0x1adc4) return;` (frees edi, dlg not kept).
- checkConflict 0x549e18 (364 B): EXACT (was 91.2%, registers only). Same early-return form. parseFloat 0x549d4c (204 B) already exact, goes in x3.
- markMatchingOption 0x5495a4 (132 B): DIFF 57.7% (try_func). Retail spills `match` to [esp] (push ecx) and keeps a=edi, dlg/panel=esi, no ebp. Tried: loop i++ in for-header, const int& match (spills but ebp=esp), early return, *(&match); permuter best -S 94.8. At stop rule.
- layoutOptionButtons 0x549628: DIFF, retail spills `this` ([esp]) and uses ebp for iterator; register allocation, not tried further.
- activatePage 0x549850 (1276 B): DIFF 75%, retail frame 0x60 bigger (extra temporaries around struct copies and parseFloat arg order). Not worked beyond reading.
- showPage 0x54899c (2786 B): DIFF, not worked this run.
- onNewContentControl 0x549fc0: known no source form (see draft comment), 25%.
- Already swapped: 0x54a2c8 helperSet_54a2c8. 0x549f84, 0x549ff4, 0x54a100 exact in the draft (14 EXACT before; part not cut: contiguous with onNewContentControl DIFF between). 0x54a1d8-0x54a224 Vector triple and 0x54a3bc 76 B not worked.

Quirk (for lead): the early-return spelling `if (!dlg || dlg->getTag() != X) return;` removes the dlg register where the nested `if (dlg && ...) { }` form kept it (matches 3 functions of this file).

Lab proposals: none

```records
class_run
  file: recon/program/code/inputConfigDelegate.cpp
  retail_range: 0x54862c-0x54a408
  runs: 1
  written: 8
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 4
  left: showPage, activatePage, layoutOptionButtons, markMatchingOption, onNewContentControl, 0x54a1d8 Vector triple, 0x54a3bc
  report: recon/notes/reports/wa_inputcfgdel_2026-12-03.md
```
