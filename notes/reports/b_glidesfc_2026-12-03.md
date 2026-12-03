# b_glidesfc 2026-12-03
No change; 0 functions newly exact. Time box (23:47-23:58) too short; blocker needs shared headers (glidetx.h, g_bitmap.h GlideCacheInfo).
port_file.py glidesfc: 96 functions, 80 EXACT/CALLS, 16 to fix.
- fxSetAlphaVertHaze 0x627034: not in 1.000 (retail has SetShadeSource there); the existing note stands. 9.5% (funcdiff.py).
- hack* (11 UNPLACED): Tribes-only, absent in retail (same cause as the cache layout).
- EmitPolyTwoPass 0x627664: 83.0% (funcdiff.py -s); first difference +0x2c: retail calls a 0x62977c helper (texture-cache lookup, old TextureCache without tmu[]: ecx=[ebx+0x48], eax=[0x701918]) where the Tribes form calls the tmu[] form. Same cause for EmitPoly2pDualTMU +0x7a.
- hackDrawPoints 22.4% (port_file.py): differs at +0 (push 0 vs push ebp), probably a different frame/inline; not examined.
No variants run: the difference is a layout one (C9), not a spelling.
```records
log
  session: b_glidesfc 2026-12-03
  text: glidesfc blocker re-read; first differences are the old TextureCache lookup helper 0x62977c (EmitPolyTwoPass +0x2c, EmitPoly2pDualTMU +0x7a); no variant rounds; needs retail-shaped glidetx.h/g_bitmap.h
```
