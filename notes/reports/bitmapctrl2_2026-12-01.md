# bitmapctrl2 class run, 2026-12-01 (SimGui::GuiBitmapCtrl, retail 0x4be084-0x4be44c)

Bounds: file starts at the ctor 0x4be084 (vtable 0x6cce48; 0x4bdbdc-0x4be084 are other classes: Timer helpers, thunks, ~Control dtors). Code ends 0x4be44c (RTTI/type descriptors, name string, then compiler Responder thunks 0x4be4ac-0x4be4e4); 0x4be558 is simGuiBulletSimpleText. No literals of its own.
Tribes file tribes/program/code/FearGuiBitmapCtrl.cpp (FGBitmapCtrl: alpha, onRender) is only the shape: retail has a palette colour range [palLo palHi] (+0x1cc/+0x1d0, ctor 0 / 0x100) and no onRender.
Files: recon/include/fearGuiBitmapCtrl_p.h, recon/program/code/FearGuiBitmapCtrl.cpp (full draft), _p1.cpp, _p2.cpp.

| addr | function (guess 0.3) | verdict |
| 0x4be084 | ctor | EXACT (waits for class, C30) |
| 0x4be0b4 | dtor slot 7 | EXACT (waits, vtable) |
| 0x4be0e8 | remapPalette(Resource<GFXBitmap>) | EXACT, p1 |
| 0x4be1f0 | setBitmap() | EXACT, p1 (function missing in the brief's list) |
| 0x4be240 | setBitmap(name) | EXACT, p1 |
| 0x4be2c8 | inspectRead | NOT written: Inspect::_read private in tribes inspect.h |
| 0x4be338 | inspectWrite | swapped twin GuiBitmapCtrl_4be338.cpp (not written: same private _write) |
| 0x4be3a0 | read | written in the draft (matches twin), twin covers it |
| 0x4be3f0 | write | EXACT, p2 |
Compiler note: remapPalette needs no explicit pal.unlock() (scope-end dtor gives retail's unlock+zero); setBitmap(name) needs b.unlock() inside the if.

Requests: header inspect.h: a public range read/write (type 3, size 8, ids 0x62267/0x62268, pair {0,value}) or friend access, then inspectRead 0x4be2c8 can be written and the class whole (ctor, dtor, vtable).
Lab proposals: none.

```records
class_run
  file: FearGuiBitmapCtrl.cpp (SimGui::GuiBitmapCtrl)
  retail_range: 0x4be084-0x4be44c
  runs: bitmapctrl2 2026-12-01
  written: 8
  exact_swapped: 4
  exact_waiting: 2
  functional: 0
  diff: 0
  left: 1
  report: recon/notes/reports/bitmapctrl2_2026-12-01.md
header_request
  header: tribes/darkstar/Sim/inc/inspect.h
  change: make a range overload of _read/_write public (type 3, size 8) or add friend access for SimGui::GuiBitmapCtrl
  evidence: retail 0x4be2c8 and 0x4be338 call Inspect::_read/_write(3, 0x62267/0x62268, 8, ptr)
```
