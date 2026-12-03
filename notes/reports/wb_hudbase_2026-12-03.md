# wb_hudbase 2026-12-03 (HudBaseCtrl / HudMapView, 0x50c378-0x50f800)

0x50c378 | HudBaseCtrl::onAdd | 268 | DIFF (try_func.py 90.5% best spelling; port_file.py 92.5% draft; permuter -S 97.8%) stop rule. Second layout/hudSlot63 block: retail tests `edx` (reloaded) and copies pos.y via eax; ours eax/ecx. Not moved by 3 spellings + permuter.
0x50e0c8 | HudMapView::maskAt | 139 | DIFF (try_func.py 96.8%) file simGuiHudBase_x4.cpp, not swappable. Retail args are y=[ebp+8]... actually x=[ebp+8], y=[ebp+0xc]: definition names swapped (x third? see file) + address-taken px/py (C79) + if/return true/false. Left: retail `cmp [ebp+0xc],0` straight from memory.
0x50e154 | HudMapView::zoomStep (GUESS 0.3) | 328 | DIFF (try_func.py 53.6%) file simGuiHudBase_x3.cpp + private header code/hudMapZoom_p.h (hudBase_p.h copy with zoomStep, centerInParent, time208 (SimTime at 0x208 = manager->getCurrentTime()), zoomRate float at 0x21c). Retail: 4 saved regs (ebx this, edi/ebp = parent extent/2, esi = &position), frame 0x28 of Point2I/Point2F temporaries; ours 0x38 or no register vars. Zoom table 0x6dd7c0 = 0.3,0.44,0.66,1,1.5,2.25,3.375,5; 0.25f constant at 0x50e298.
0x50e35c | centerInParent (GUESS 0.2) | 180 | NOT WRITTEN: calls virtual slot 0x80 (this, &position, &extent), centres each axis if smaller than parent, globalToLocalCoord on rounded cursor (0x6adc90 = float->int round), 0x50dce8(this,1) and setUpdate.
0x50dce8 | HudMapView hover update (blockmap mislabels it maskAt; 992 B, setHover(force, ?, x, y)) | NOT WORKED. 0x50e41c, 0x50e500.., 0x50d438, 0x50d6a4/b8, 0x50d9b8, 0x50d31c ctor: NOT WORKED (C30: ctor + large bodies).

## Requests to the lead
- hudBase_p.h: HudMapView: replace `char pad205[0x210-0x205]` by `char pad205[3]; SimTime time208; Int32 pad20c;`, `char pad21c[4]` by `float zoomRate; // 0x21c`; add `void zoomStep(bool in); // 0x50e154`, `void centerInParent(); // 0x50e35c`. maskAt declaration parameter names are (x,y) but retail's third stack word is the y: rename to (int y, int x).
- Rename blockmap/status label of 0x50dce8 (it is not maskAt).
## Lab proposals
none
```records
class_run
  file: simGuiHudBase_x4.cpp
  retail_range: 0x50c378-0x50f800
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 3
  left: 0x50d31c-0x50f800 large HudMapView bodies, ctor 0x50d31c
  report: recon/notes/reports/wb_hudbase_2026-12-03.md
```
