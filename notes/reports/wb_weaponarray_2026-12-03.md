# wb_weaponarray 2026-12-03 (WeaponArray/Weapon/WeaponMount, 0x496204-0x499ff4)
Work draft: recon/program/tools_wb_weaponarray/Weapon_p1_wb.txt (Weapon_p1.cpp with the fixes below; existing file not edited).
New parts: Weapon_x1.cpp 0x496ce4, Weapon_x2.cpp 0x4967e0, Weapon_x3.cpp 0x497230, Weapon_x4.cpp 0x496368 (all PREFLIGHT PASS).

0x496ce4 | WeaponArray::anyCooldownReady | 126 | EXACT (try_func.py, 100%): for loop, bound tested at the bottom (was do/while, 78%)
0x4967e0 | WeaponArray::selectInitial | 141 | EXACT (try_func.py, 100%): for loop + fall-out getCurrent; `int t = g; curGroup = t;`
0x497230 | WeaponArray::updateEffects | 224 | EXACT (try_func.py, 100%): Tribes inline IsEqual(arg, 1.0f) (types.h a*a < equal*equal) instead of d*d<1e-12f
0x496368 | WeaponArray::processEvent | 203 | EXACT (try_func.py, 100%): switch(ev->type){case 0x44a: ... break; default: return SimSet::processEvent(ev);} return true; setWeaponAt true-branch first
0x496434 | WeaponArray::processQuery | 190 | DIFF 96.0% (try_func.py): switch cases in order 0x492, collision, 0x402 (falls into default SimObject call), `return true` after switch. Left: retail `add esi,0xd0` before loading cq->count (ours after), loop bound in edx vs eax. 5 spellings of the store.
0x496f88 | WeaponArray::command | 644 | DIFF 90.7% (try_func.py), was 30.7% (port_file): jump-table case order a,c,b (0x7a124 before 0x7a123), temps `int g=3; curGroup=g`, `int t=g; curGroup=t`, arg>0 branch first. Left: case 0x7a126 mode store (retail mov ecx,edx; store ecx; push edx), case 0x7a127 gp/idx registers (esi/edi swapped).
0x497310 | WeaponArray::getMaxRange | 91 | DIFF 59.2%: retail i in ebx, m in ecx; 7 spellings (m/i declaration order, w outside, m++ in for) no move.
0x496e58 WeaponGroup::next | 74 | DIFF 93.0% (retail keeps modulo result in esi); 4 more temp spellings no move (stop rule).
0x4973b0 | removeMultiplier | 76 | DIFF 93.6%: retail `mov eax,ecx` before the ammo store; 9 spellings, best 93.9% different code.
Not worked / skipped: onRemove 0x496330 (earlier stop), applyList, selectBest, inspectRead/Write, getTotalMass etc. (owned by weaponArray_p6), Weapon ctor 0x498188 (ctor, C30), WeaponArray ctor/dtor, 0x498c40 block (Weapon::trigger etc.).
Compiler notes: IsEqual/IsZero inline from Tribes types.h reproduces float-near-constant tests (bool in dl); Borland switch: cases are laid out in source order, compares ascending, default after last case; a last case without break falls into default.
Requests: replace recon/program/code/Weapon_p1.cpp by the work draft (anyCooldownReady, selectInitial, updateEffects, processEvent, processQuery, command changes). Lead appends the four swaps lines.
## Lab proposals
none
```records
class_run
  file: Weapon_p1.cpp
  retail_range: 0x496204-0x499ff4
  runs: 2
  written: 4
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 4
  left: 20
  report: recon/notes/reports/wb_weaponarray_2026-12-03.md
```
