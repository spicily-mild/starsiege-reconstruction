# wg_hudbase_a, 160th run, HudMapView 0x50c378-0x50fa00 (reconstruction; names are guesses)

0x50dce8 | HudMapView::updateHover(bool, Point2I) (GUESS 0.2) | 988 | DIFF (try_func.py strict 75.5%). File recon/program/code/simGuiHudBase_uh1.cpp.
  Differs: retail spills the bool dl to [ebp-1] and reloads it; frame 0x38 vs ours 0x24 (retail keeps the Point2I temp [ebp-0x10] then copies to d at [ebp-0xc]; the inline getRealIndex result is stored at [ebp-0x14]); abs(d.x)>10 / abs(d.y)>10 tests are in different order. Permuter could not compile the file (private header path). Stop rule reached.
  Structure found: whole body is inside `if (icons.size() != 0)`, icons walked from the end, flag 0x1000 skips, |d|<3 picks at once, else bitmap (first bitmap of iconBma[1,2,4,3,0,5] by flag bits 0x8000, 0x200000, 0x2000000, 0x800000, 0x80000, flag48, later tests override) is hit-tested with maskAt(bmp, icon+0x5c, d + size/2), then the label boxes of iconPtrs.
0x50e41c | projectAndPlace(HudMapView*) (GUESS 0.2: icon x,y * pixelsPerUnit -> screen, then labelPlace per label) | 228 | DIFF (try_func.py strict 38-42%). File uh2.cpp. Retail builds Point2I through two extra stack copies (+8/+0xc args, +0x10/+0x14, +0x18); icon pointer kept in edi (+8). Stop rule.
0x50e500 (328 B), 0x50e648 (676 B), 0x50e8ec (3864 B): NOT WORKED (0x50e500 needs unnamed globals DAT_0050e640/44, 0x54d6ac, 0x46fca4, StringTable insert; budget).
Private header recon/program/code/hudHover_p.h (copy of tools_wd_hudbase/hudMapIcons_p.h.txt with iconBma[11]/arrowBma, Point2I lastHover at 0x240, HudMapIcon pos/screen as Point2F/Point2I, updateHover). Not swappable: both DIFF.
Requests: hudBase_p.h could take iconBma[11]/arrowBma (0x1d0-0x200) from tools_wd_hudbase/hudMapIcons_p.h.txt and Point2I lastHover at 0x240.
```records
class_run
  file: simGuiHudBase
  retail_range: 0x50c378-0x50fa00
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 2
  left: 0x50e500, 0x50e648, 0x50e8ec
  report: recon/notes/reports/wg_hudbase_a_2026-12-03.md
```
