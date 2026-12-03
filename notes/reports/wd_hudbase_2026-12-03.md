# wd_hudbase 2026-12-03 (HudMapView, simGuiHudBase, 0x50c378-0x50fe6c, second pass)

All names are guesses (confidence 0.1-0.2); everything is a reconstruction.

## Functions
0x50d2b8 | icon sort comparator (x1, earlier draft by wb) | 97 | EXACT (port_file.py 100%), PREFLIGHT PASS, was not in swaps.txt
0x50d6a4 | drawIcon (GUESS 0.2: int50 != 0 -> 0x50d9b8 else 0x50d6b8) | 18 | EXACT (try_func.py strict), z2, PREFLIGHT PASS
0x50fbbc | mergeIcons(map, Vector<HudMapIcon>&) (GUESS 0.2) | 189 | EXACT (try_func.py strict, first spelling), z1, PREFLIGHT PASS
0x50fc7c | placeAllLabels (GUESS 0.2: labelMeasure 0x50fe6c, labelPlace 0x50fcdc, copy to labelX/labelY) | 95 | DIFF (try_func.py 64.7% best). Retail keeps the icon in edi, loads [ebx+0x1c8] twice before the call (second load dead) and stores through one reloaded ecx; 4 spellings (local ic, ic2, reload) did not move it. Draft: recon/program/tools_wd_hudbase/z1_with_placeAllLabels.txt
0x50e2a4 | centerMap | 181 | DIFF (try_func.py 34% after 3 more spellings; earlier x2 32%). Retail builds the rounded Point2I in [esp+0x14] with y spilled at [esp+0x10] first, `o += position` in place, copies to d at [esp], `d -= position` in place, then scalar `parent->extent/2 - d`. Variant: tools_wd_hudbase/x2_centerMap_variant.txt
0x50d6b8 | drawIconPlain (GUESS 0.1: sets bmp54/bmp58 from ten icon bitmap arrays by flag bits; inline GFXBitmapArray::getBitmap) | 768 | functional: REGISTERS-ONLY (try_func.py -S 100%; strict 91.7%): retail map=esi, kind index=edi; ours the reverse; 3 spellings (ternary, if, local) did not change. Needs private header copy with Resource<GFXBitmapArray> iconBma[11] at 0x1d0 (hudBase_p.h has Resource<GFXBitmap> res1d0 + pad). Not swappable. tools_wd_hudbase/z3_iconBitmaps_draft.txt + hudMapIcons_p.h.txt
0x50d9b8 | drawIconBitmap (GUESS 0.1: off-map icon clamped to the edge, arrow bitmap base by kind + direction from Resource at 0x200) | 659 | DIFF (try_func.py 43.1%, -S 83.5%): switch order right (1,2,4,8,0 -> jump table eabfcfffd matches), `base += 0` in cases 4,8,1; ours 601 B/181 insns, retail 659 B/195 insns, frame 0x2c vs 0x1c; the extra 14 insns not found. Same draft file.
0x50c378 onAdd, 0x50e0c8 maskAt, 0x50e154 zoomStep, 0x50f894 labelOverlapOf, 0x50fcdc labelPlace: earlier reports, stop rule, not touched.
0x50d438 (620 B icon fill: reads target object +0x3c/+0x48, query 0x401, query 0x493, Point2F temps, DAT_006b76c0/c4 origin), 0x50dce8 (hover, 1460), 0x50e41c (5096), 0x50d31c ctor, 0x50fe6c (label size from font: kind -> fontLarge/fontSmall, GFXFont slot 0x1c): NOT WORKED (target object class and query structs unknown; each needs several header lookups).

## Requests to the lead
- hudBase_p.h: replace `Resource<GFXBitmap> res1d0; char pad1d4[0x204-0x1d4];` by `Resource<GFXBitmapArray> iconBma[11]; // 0x1d0..0x1fc` + `char pad1fc[4];` + `Resource<GFXBitmapArray> arrowBma; // 0x200` (evidence: 0x50d6b8 and 0x50d9b8 call GFXBitmapArray::getRealIndex 0x648254 on these handles, the inline getBitmap).
- HudMapView members for z1/z2 free functions (mergeIcons 0x50fbbc, drawIcon 0x50d6a4) and 0x50fe6c labelMeasure, 0x50fcdc labelPlace, 0x50d6b8/0x50d9b8 (as earlier w1 requests).
- Hook blocked writes to recon/ and work/ from python for a while (check_state running); recon/program/tools_wd_hudbase has the saved drafts.

## Lab proposals
none

```records
class_run
  file: recon/program/code/simGuiHudBase_z1.cpp
  retail_range: 0x50c378-0x50fe6c
  runs: 1
  written: 7
  exact_swapped: 0
  exact_waiting: 3
  functional: 1
  diff: 3
  left: 5
  report: recon/notes/reports/wd_hudbase_2026-12-03.md
```
