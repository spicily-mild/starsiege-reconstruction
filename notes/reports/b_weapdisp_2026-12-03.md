# b_weapdisp 2026-12-03 (blocker 0x51fea8, simGuiHudWeapDisp.cpp)
No match. render 0x51fea8 (3676 B) not written (no time in the 15 min box). onPreRender 0x51fd94 stays DIFF: two more
variants (named x/y temps before extent.set; Point2I temp with y assigned first then x then copy) did not move the
first difference (retail keeps the x extent in a stack temp [esp+0x10] and stores x,y after; ours keeps registers).
Nothing integrated; work copies in work/b_weapdisp/.

```records
log:
  session: b_weapdisp 2026-12-03
  text: HudMtrWeapDisplay::onPreRender 2 more variants (x/y named temps, Point2I temp), first difference unmoved; render 0x51fea8 not written
```
