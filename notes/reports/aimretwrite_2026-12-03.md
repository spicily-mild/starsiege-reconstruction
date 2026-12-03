# aimretwrite 2026-12-03: HudMtrAimReticle::drawNavPoint 0x51d428

Finding: the lead's premise ("about a quarter written") is out of date. recon/program/code/simGuiHudAimRet.cpp:528-765 already holds the whole function (aimret2 second pass,
GUESS 0.2: arrow to the vehicle's nav marker, edge clamp by rotating the view-edge direction about the vehicle up vector, "%s (%i m)" / "nav point", ESNavMarker 0x4885a8 call).
I checked it against the Ghidra export function by function (all branches present).

Draft: recon/program/code/simGuiHudAimRet_drawNavPoint.draft.cpp = whole simGuiHudAimRet.cpp plus `#include "hudManager_p.h"` (needed: without it onRender gives COMPILE-ERROR
'Undefined structure HudManager'), text[1024] -> text[256] (retail frame shows the sprintf buffer 0x100 B at -0x41c..-0x31c).
Symbol: @SimGui@HudMtrAimReticle@drawNavPoint$qqrp10GFXSurfacep9TS@Camerap7Point2I

Result: DIFF 21.6% (try_func.py strict, 0x51d428). Compiled 4132 B / 991 insns vs retail 5256 B / 1176 insns.
First difference: frame size (add esp 0xfffffc98 vs retail 0xfffffba4) then retail keeps `this` at [ebp-4] and re-reads it for every mode[] field (ours loads through [ebp-8]);
retail has ~185 more instructions = many inline Point3F temporaries (the decompile's local_17c.. local_f8 copy blocks after each len/normalise/lazy-TOS inline), not reproduced.
Not done: no variant rounds (time box). Next step: write the Point3F normalise/dot steps as inline helpers taking by-value copies, and re-check where `this` is spilled.

## Lab proposals
none

```records
log
  session: aimretwrite 2026-12-03
  text: drawNavPoint 0x51d428 was already fully written in simGuiHudAimRet.cpp; draft simGuiHudAimRet_drawNavPoint.draft.cpp compiles at 21.6% (try_func.py strict), 4132 B vs 5256 B, frame and inline-temporary differences
```
