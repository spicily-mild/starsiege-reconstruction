# wg_hudbase_b 2026-12-03 (HudMapView, 0x50fa00-0x5134b8, 160th run)
Worked only the three functions of 0x50fc7c-0x50fec0 (draft recon/program/code/simGuiHudBase_ui1.cpp); the 0x50ff94-0x512190 block (13 fn, 8700 B), 0x5121bc, 0x5125d8, 0x512a88, 0x512b94-0x5134b8 NOT WORKED (cap).
0x50fc7c | placeAllLabels (GUESS 0.2) | 96 | DIFF (try_func.py strict 58.0%, -S 89.9%); retail reads iconPtrs data twice and keeps the icon in edi (extra push edi); permuter 3 rounds no hit
0x50fcdc | labelPlace (draft of w4) | 398 | DIFF (strict 13.7%); jump table order matched with case order 0,4,7,1,5,3,6,2 and hh declared before hw; still: retail does not spill the unused first arg (frame 0x50 vs 0x54), loads `out` into eax early, uses edi as third register
0x50fe6c | measureLabel (GUESS 0.2) | 74 | DIFF (strict 74.6%, -S 98.5%); retail holds the Resource pointer in esi, extra mov eax,ebx
Font fields: fi.fontHeight*fi.scale.y >> 16 (GFXFont +0x24, +0x3c); string pointer is icon+0x20 (header names it `visible`: REQUEST rename, it is a name string).
Requests: HudMapView members placeAllLabels/labelPlace/measureLabel (free functions with control first for now).
```records
class_run:
  file: simGuiHudBase
  retail_range: 0x50fa00-0x5134b8
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 3
  left: 0x50ff94-0x512190, 0x5121bc, 0x5125d8, 0x512a88, 0x512b94-0x5134b8 not worked
  report: recon/notes/reports/wg_hudbase_b_2026-12-03.md
```
