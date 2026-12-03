# b_entertext: drawFrame 0x4bf000 (guiEnterTextEdit)
Result: not exact; stays at the stop rule. Two further rounds, 7 variants, strict try_func.py (work/b_entertext/):
- v1 `const RectI &r = *rect; a = r.lowerR;` 97.1% (same as the earlier const-pointer form; frame right, lea loads)
- v2 set(lowerR.x-1, lowerR.y-1) 91.1%; v3 two assignments 91.6%
- w1 x/y copy then -- 91.1%; w2 set(x,y) then -- 92.6%; w3 90.5%; w4 pre-decrement 94.2% (= original)
First difference unchanged: retail spills colour for the last two drawPoint2d (frame 0x18). Nothing waits on it.

```records
blocker
  file: guiEnterTextEdit.cpp
  addr: 0x4bf000
  rounds: 5 (3 earlier + 2 b_entertext, 7 variants; best 97.1% with a reference to lowerR, lea loads)
  status: stop rule, register/spill only
```
