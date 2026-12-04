# bf_hudmtr_a (161st run), HudMtrAimReticle drawNavPoint / drawLead

| addr | name | size | verdict |
|---|---|---|---|
| 0x51d428 | HudMtrAimReticle::drawNavPoint | 5256 | DIFF 21.6% (try_func.py), stop rule |
| 0x51b85c | HudMtrAimReticle::drawLead | 3096 | DIFF 54.4% (try_func.py), stop rule |

No part written (nothing exact).

## Findings
- drawLead argument order is wrong in the header: retail is (sfc, cam, out [ebp+8], pos [ebp+0xc], world [ebp+0x10], pa [ebp+0x14]); the caller onRender (0x51b3a0) pushes pa first. Draft: recon/program/code/simGuiHudMtr_va1.draft.cpp with header copy simGuiHudMtr_va_aimret.h. 53.5% -> 54.4%.
- drawLead keeps no local `v`: vehicle() is re-read ([ebx+0x1ec]) each time; retail's edi holds w, esi holds pa (not out). Ours puts out in esi and a param in edi: allocator weights differ, cause not found (two rounds).
- drawNavPoint: retail reads the five mode fields (c34,c38,c3c,c40,c44) each with a full reload of this and hudMode (no CSE). Taking the address of the locals reproduces that (prologue then matches to 0xa2) but no such address-taking is visible in retail; true cause unknown. Retail text buffer is 256 B (draft 1024; frame retail -0x45c). The retail also inlines many Point3F operators (extra temporaries), which explains 1176 vs 991 insns; not reproduced.
- cpp_permuter on drawNavPoint started (run once); no result read before the report.

## Requests
- HEADER REQUEST simGuiHudAimRet.h: drawLead signature (sfc, cam, Point2I *out, Point3F *pos, Point3F *world, TS::PointArray *pa) and onRender call `drawLead(sfc, cam, &lead, &pos, &world, ts->pointArray)`. Needs a check against the retail caller (pos/world assignment by the stack slots: pos = Ghidra param_5 [ebp+0xc], world = param_6).

## Lab proposals
none

```records
class_run
  file: simGuiHudMtr_va
  retail_range: 0x51b85c-0x51e8b0
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 2
  left: targetBox drawContacts not worked
  report: recon/notes/reports/bf_hudmtr_a_2026-12-03.md
header_request
  header: simGuiHudAimRet.h
  change: drawLead parameter order (sfc, cam, Point2I *out, Point3F *pos, Point3F *world, TS::PointArray *pa)
  evidence: retail 0x51b85c reads out at [ebp+8], pa at [ebp+0x14] (esi); caller 0x51b3a0 pushes the pointArray first
```
