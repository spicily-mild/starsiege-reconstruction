# b_phonelist 2026-12-03: GuiPhoneList::removeEntry 0x4e6cf4

Result: no change, still DIFF (208 vs 200 B, strict -S 100% SAME-SHAPE), stop rule. Source copy in work/b_phonelist/.
Two rounds, 7 new spellings, all without moving the jump threading (retail first inline-strcmp jne -> second jne at 0x4e6d2a; ours threads to the increment):
- round 1: continue-form (`if (strcmp) continue;`), `int r = strcmp; if (r==0)` (a different mismatch in the call at 0x4e6d63), `==0` with i declared outside, `++i`.
- round 2: find loop then `if (i<size)` (diverges at the epilogue), while loop with return (same 208 B), for with `&& strcmp` condition and empty body (diverges in register use).
Lab proposals: none.

```records
blocker
  blocker_file: simGuiPhoneList.cpp
  blocker_addr: 0x4e6cf4
  what_differs: unchanged: first inline-strcmp jne threaded to increment, retail goes via second jne (208 vs 200 B)
  tried: +7 spellings (continue, int r, ++i, find-then-test, while+return, empty-body for), 2 rounds, b_phonelist 2026-12-03
```
