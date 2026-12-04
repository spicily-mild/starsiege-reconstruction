# bf_hudbase_a, 161st run, HudMapView file 0x50e500-0x50f804 (2026-12-03)

0x50e500 | iconRange (GUESS 0.2: sets the icon's sensor range +0x3c and name +0x20) | 328 | EXACT (try_func.py strict, SAME-SHAPE 100%) | file simGuiHudBase_vc1.cpp, PREFLIGHT PASS (text 0x50e500-0x50e648 incl. the 8 B literals)
0x50e648 | nearestEnemy (GUESS 0.2: adds the nearest hostile vehicle's icon) | 676 | DIFF 97.4% (try_func.py strict) | simGuiHudBase_vc2.cpp (draft, not swapped)
0x50e8ec | collectIconsAll (GUESS 0.2: per-frame icon list rebuild) | 3864 | DIFF 12.0% (try_func.py strict), skeleton draft only | simGuiHudBase_vc3.cpp (NOT WORKED beyond the skeleton: helpers 0x50d438, 0x50dc4c, 0x54d938, 0x488bd0 undeclared, FPU/sensor sections unmatched)

vc2 difference: retail tests `!isRemoved()` as setne/and/test/jne; every spelling tried (inline method, direct, nested, ==0, hidden()) gives the je/xor/mov-1 materialisation or worse; also `mov edx,7` (findObject id) comes before `mov eax,[esi+0x44]` in retail. Permuter not run (symbol pattern did not match).
Compiler notes: `v *= c` twice gives fld c / fmul v / fst v / fstp st(0) (the `v = c*v` forms give plain fstp); a BitSet32 local copy gives `lea eax,[obj+0x48]; mov edx,[eax]; test edx,mask; mov [ebp-4],edx` for the flag test; Turret/Vehicle dynamic_cast must name the real class (xt check), a derived stand-in gives UNMAPPED.
Stand-ins used (not real names): RangeSensor::sub_54d6ac (0x54d6ac float member of Sensor), RangeTurret +0xffc cap (Turret member unknown), MapAccess::mgr (protected manager), EnemyView (protected type/flags), iconFill 0x50d438, mapCheat static (0x6dd775).
Requests: declare `float Sensor::sub_54d6ac()` in sensor.h; Turret float member at +0xffc; HudMapView members for these free functions (as earlier reports).
Lab proposals: none.

```records
class_run
  file: simGuiHudBase_vc
  retail_range: 0x50e500-0x50f804
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 2
  left: 0x50e8ec
  report: recon/notes/reports/bf_hudbase_a_2026-12-03.md
```
