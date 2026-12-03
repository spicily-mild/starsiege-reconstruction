# b_headanim 2026-12-03: GuiHeadAnimate::onRender 0x502418

Result: EXACT (try_func.py strict SAME-SHAPE 100%, 524 B, 162 insns; was 97.5%).
Fix: write the inline of Random::getInt(max) out one level: `nextClip = m_muludiv(headRandom.getInt(), n, 0xffffffff);`
(with `unsigned n = 4;` kept) instead of `headRandom.getInt(n)`. The member inline put max in edi and r in the slot; the expanded
m_muludiv inline gives r in edi and max in the slot, as retail. Variants: named local a (86.9%), m_muludiv32 direct (85.4%),
`UInt32 m = n` (98.8%), `int m=n; getInt(m)` (96.3%). MAX_UINT is undefined in this file, hence the literal 0xffffffff.
Source: recon/program/code/simGuiHeadAnimate.new.cpp (whole file, original untouched).
Swaps: today p1 (501edc, 6db490), p2 (502624), p3 (502a90). With onRender exact, p1+onRender+p2 become one part
(501edc-0x5029bc) and inspectWrite 0x5029bc can join; the lead cuts that. swap_preflight not run (not a self-contained part).
Likely applies to Vehicle::getMountPosition (vehicle_m2.cpp 0x470218, `globalRandom.getInt(unk664)`) and other getInt(max) users:
write m_muludiv(rand.getInt(), max, 0xffffffff) in the caller.

## Lab proposals
none

```records
workaround
  kind: spelling
  files: recon/program/code/simGuiHeadAnimate.new.cpp
  what: Random::getInt(max) written out as m_muludiv(getInt(), n, 0xffffffff)
  what_it_may_mean: retail callers may have used the 3-arg m_muludiv form or a different Random::getInt inline than Tribes
  evidence: try_func.py SAME-SHAPE 100% 0x502418
  resolution: onRender exact; blocker 0x502418 lifted
```
