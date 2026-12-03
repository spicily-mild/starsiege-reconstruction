# b_chatrecv 2026-12-03: GuiChatController::onClientAdded (0x4f59f0), blocker of simGuiChatRecieve_p2

Result: no match, stop rule reached (2 rounds, 5 variants), nothing integrated. Only onClientAdded was worked; onClientChanged and onMessage were NOT WORKED.
Strict state: 16 differing lines (try_func.py); this and rep are in swapped registers (retail this=esi, rep=ebx; ours this=ebx, rep=esi); size 297 vs 322 B (retail spills id and rep).
Round 1: iterator declared outside the for (v1), local `GuiButton *q` in the loop (v2), addObject(b, Point2I(0,0)) (v3), `it != end` (v4): first difference unchanged.
Round 2: pm and rep declared at function top (v5): 18 lines strict, 14 with -S; no better.
Variants: work/b_chatrecv/v1..v5.cpp (not backed up; none better than the original).

```records
log
  session: b_chatrecv 2026-12-03
  text: onClientAdded 0x4f59f0 two more rounds (iterator hoist, loop local, addObject point arg, != end, locals at top) did not move the first difference (this/rep register swap, 297 vs 322 B); onClientChanged and onMessage not worked
```
