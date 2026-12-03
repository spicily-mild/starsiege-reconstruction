# we_hudbase 2026-12-03 (HudBaseCtrl / HudMapView, 0x50c378-0x5134b8, second pass)
Everything is a reconstruction; names are guesses.
0x50fec0 | collectIcons(map, Vector<HudMapIcon>&) (GUESS 0.2: copies icons with visible != 0) | 114 | EXACT (try_func.py strict, preflight PASS), simGuiHudBase_z1q
0x50ff34 | collectIconPtrs(map, Vector<HudMapIcon*>&) (GUESS 0.2) | 95 | EXACT (try_func.py strict, preflight PASS), simGuiHudBase_z1q
0x5128a8 | HudMapView::onMouseMove (slot 55) | 43 | EXACT (preflight PASS), simGuiHudBase_m6q
0x512b64 | terrainHeightAt(SimTerrain*, Point2F) (GUESS 0.2, inline SimTerrain member, this in eax) | 41 | EXACT (preflight PASS), simGuiHudBase_m7q
0x5125d8 | HudMapView::getHelpTag (slot 41) | 314 | functional REGISTERS-ONLY (try_func -S 100%, strict 94.9%; permuter 3 rounds no change), simGuiHudBase_m8q_helptag.cpp
0x5112b4 | drawAllIcons (GUESS 0.2) | 196 | functional REGISTERS-ONLY (-S 100%, strict 89.2%), simGuiHudBase_w2q_drawall.cpp
Not swappable by rule C30: thunks 0x50c920-0x50c960, 0x50d160-0x50d1bc (ctor-emitted), ctor 0x50c968.
Not reached: 0x51201c onRemove, 0x511f34 onWake (need names for members 0x19c/0x1a0/0x1a4/0x1a8 and console strings), 0x512460, 0x512b94 (1848), 0x51157c, 0x51137c, 0x5101bc, 0x5102fc, 0x510840, 0x50e8ec etc.
Notes: Borland __fastcall pushes stack args left to right (Point2I before font pointer). Resource<T> operator T*() gives retail's `obj ? obj->resource : 0` (use plain assignment, not a cast with ?:). 0x6adc90 is the float-to-int helper, not rand.
## Requests
- hudBase_p.h: hoverIcon is +0x248, selIcon comment +0x24c is wrong for the 0x5112b4 use; add members at 0x19c/0x1a0 (map pos ints, onRemove saves them to $Gui::MapViewPosX/Y), 0x1a4/0x1a8; declare getHelpTag(float) uses manager->getCurrentTime.
- Rename: 0x50dce8 is a hover update (this, bool in dl, Point2I stack), not maskAt (0x50e0c8). Stand-ins used: updateHover, drawIconLabel (0x51137c).
## Lab proposals
none
```records
class_run
  file: simGuiHudBase_q
  retail_range: 0x50c378-0x5134b8
  runs: 1
  written: 6
  exact_swapped: 0
  exact_waiting: 4
  functional: 2
  diff: 0
  left: 30
  report: recon/notes/reports/we_hudbase_2026-12-03.md
```
