# wa_hudbase 2026-12-03 (SimGui::HudBaseCtrl / HudMapView file, 0x50c378-0x5134c0)

Range state: of the 82 "unstarted" functions most are 8 B thunks / type data (0x50c920-0x50c968, 0x50d160-0x50d1bc: this-adjusting thunks, array-element ctor 0x50d160) or large HudMapView bodies (>600 B).
Existing drafts in recon/program/code/simGuiHudBase.cpp are mis-placed stubs in port_file (getMouseCursorTag 0x50c708 is exact at 117 B; port_file's retail size 208 B is a twin-gap artifact, see file header).

## Functions
- 0x50d2b8 HudMapIcon comparator `hudMapIconCompare(const HudMapIcon*, const HudMapIcon*)` (cdecl, GUESS 0.2): 100% (try_func.py strict), EXACT 97 B, PREFLIGHT PASS. File recon/program/code/simGuiHudBase_x1.cpp. Spelling: ranks inline (r=2; if 0x1000 r=1; if 0x80000 r=0), fa loaded before fb, `fa == fb` test, `ra > rb`, `ra < rb`.
- 0x50e2a4 HudMapView::centerMap (GUESS 0.2): DIFF, 32.0% (try_func.py), permuter best 63.0% (-S, ref_local), stop rule; file simGuiHudBase_x2.cpp (NOT swappable). Retail keeps four Point2I temporaries in a 0x1c frame (c at +8, rounded origin temp at +0x10/+0x14, t at +0x14/+0x18, d at +0/+4); our spellings produce 0x30-0x38 frames. Not matched.
- 0x50d6a4 (20 B dispatcher: if (icon->int50) drawX(0x50d9b8) else drawY(0x50d6b8)): not written, needs the two callee members declared in hudBase_p.h (shared header).

## Lab proposals
none

```records
class_run
  file: simGuiHudBase_x1.cpp
  retail_range: 0x50c378-0x5134c0
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 1
  left: most of 0x50d31c-0x5134c0 (large HudMapView bodies)
  report: recon/notes/reports/wa_hudbase_2026-12-03.md
```
