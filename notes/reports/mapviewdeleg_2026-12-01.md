# mapviewdeleg (SimGui::MapViewDelegate), 2026-12-01

Bounds: 0x5471dc-0x547b64 (2440 B), data 0x6e6708-0x6e68e4. Starts at the constructor 0x5471dc (first user of vtable 0x6e680c; the 288 B before it, 0x5470bc, are SmkCinDelegate vfunc 29 = previous file); ends with the three 8-byte Responder thunks 0x547b4c/54/5c; 0x547b64 is InputConfigDelegate's constructor (swapped inputConfigDelegate_p1 file). No ".sae/.dtb/.dtf" header literals. Includes console.h: the object emits the Vector<const char*> communals (lead pins them).

Files: recon/include/mapViewDelegate_p.h, recon/program/code/mapViewDelegate.cpp (whole file, one swaps line), variants recon/program/tools_mapviewdeleg/v0-v3.txt.

Gate: tools/check_state --full printed ALL CHECKS PASSED (work/mapviewdeleg/check_full.log; the first run's log was cut at stage 3, the second passed). swap_preflight PASS, lib_extern_check 0 flagged, name_conflicts 0 UNRESOLVED-AFTER-SWAP.

Functions (10 written, 10 EXACT by port_file.py; the 3 thunks are compiler output):
- 0x5471dc ctor (guess name; vtable class verified) 100%: needs `canvas(0), large(0), lastSize(0,0)` in the mem-init list, help=0 in the body (Point2I member, retail inits the pair through one pointer).
- 0x547228 onMessage (slot 32) 100%: switch, case 0x23498 FIRST in source order (retail block order).
- 0x5472d8 preRender (23) 100%; 0x547324 onAdd (13); 0x547390 onGainDelegation (25); 0x5473a4 onLoseDelegation (24) 100%.
- 0x5473b4 onNewContentControl (29) 100% with a WORKAROUND: retail spills newGui (ecx) to a 4-byte slot (push ecx / mov [esp],ecx) never read; `Control *&keepSlot = newGui;` (or `Control **pp = &newGui;`) reproduces it. Real 1999 cause unknown (record in workarounds.csv).
- 0x547428 onKeyRepeat (33), 0x547438 onKeyDown (34) 100%: cases in retail block order 0xd3,0x4c,0x4a,0x4e,0x48,0x50,0x4b,0x4d,0x47,0x49,0x4f,0x51; no `content` local; `<= 0` tests.
- 0x547698 layout (guess name, 0.4) 100%: Point2I::set(x,y) for every position/extent write (arguments evaluated right to left), `- gap - gap`, `large == 1 ? 0x24a4b : 0x24a4a`.

Layout (0x6c): +0x58 canvas, +0x5c int large (hudCanvasLarge), +0x60 Point2I lastSize, +0x68 GuiSPHelpCtrl *help. All member/function names guesses 0.3-0.4. Control tags: 0x23493 map (HudMapView), 0x23494 scroll, 0x23495 text (GuiTextFormat), 0x23496 zoom in, 0x23497 zoom out, 0x23498 back, 0x23499 frame, 0x2349a spacer, 0x2349b centre.
New function names (guesses): HudMapView::zoom(bool) 0x50e154 (0.3), MapViewDelegate::layout 0x547698 (0.4). 0x50bdd0 is called as HudPalModCtrl::HudPalModCtrl (0x27c B, setPalMode at +0x278); simGuiHud.h calls the same address HudPopList's constructor: one of the two names is wrong (resolved by the relink only by address; both link).

Compiler notes: Point2I member initialised through one pointer = mem-init list / set(); a dead reference to a fastcall register parameter forces a spill slot; switch case body order follows source order and the jump table labels reveal it (retail table "ecfbda").

Requests: header: SimGui::ScrollCtrl::scrollByRegion is protected in recon/include/simGuiScrollCtrl.h (line ~148, "protected:" at 145); retail's delegate calls it, so public. Meanwhile mapViewDelegate_p.h has a GuiScrollCtrl stand-in with an inline forwarder (compiles to the same bytes).
Not written: none. Lab proposals: none.

```records
class_run
  file: recon/program/code/mapViewDelegate.cpp
  retail_range: 0x5471dc-0x547b64
  runs: 1
  written: 10
  exact_swapped: 10
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/mapviewdeleg_2026-12-01.md
workaround
  kind: spill-slot
  files: recon/program/code/mapViewDelegate.cpp
  what: dead reference Control *&keepSlot = newGui in onNewContentControl
  what_it_may_mean: the 1999 source took the address of or passed newGui on in code that retail optimised away
  evidence: retail 0x5473b6 push ecx / mov [esp],ecx, slot never read
  resolution: open
header_request
  header: recon/include/simGuiScrollCtrl.h
  change: make ScrollCtrl::scrollByRegion public (now protected)
  evidence: retail 0x547438 MapViewDelegate::onKeyDown calls 0x5c9bfc on a GuiScrollCtrl
```
