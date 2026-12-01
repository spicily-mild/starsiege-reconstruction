# shapeinstanc run, 2026-12-01: the object-helper file after ESShapeInstance, retail 0x4bcff4-0x4bd620

## Bounds and evidence
- 0x4bcff4 starts a different file from ESShapeInstance (tables/class_runs.csv 2026-11-23 already says so; helper set 0x4bcf00-0x4bcff4 is helperSet_4bcf00.cpp). All 7 functions read SimObject::type (+0x48) of a Vehicle / StaticShape-like object and are called only from Vehicle::aiChooseTarget / chooseManeuver / OrderAttack::process / aiUpdateVisible. 0x4bd620 is ESPalette vtable slot 5 (next file). No data of its own; two floats (0.0f, 1.0f) at 0x4bd29c are in the code of targetHealth. Whole-file bounds 0x4bcff4-0x4bd620.
- Files: recon/include/esShapeInstance_p.h (TargetObj view of the object, partial Vehicle and StaticShape views for Vehicle::getZoneClass, isHostileTo), recon/program/code/esShapeInstance2.cpp (all functions), parts esShapeInstance2_p1/p2/p3.cpp, variants recon/program/tools_shapeinstanc/esShapeInstance2_v1..v4.txt.

## Functions (verdicts: port_file.py / funcdiff.py)
| addr | name (GUESS) | verdict |
|---|---|---|
| 0x4bcff4 | zoneClassOf (name of vehicleOrders.h) | EXACT 100% (port_file.py), part p1 |
| 0x4bd058 | targetWeapons (0.2) | EXACT 100%, part p1 (needed an explicit `else return 0` at the end: the dead jmp of the chain) |
| 0x4bd0d0 | sub_4bd0d0 (name of vehicle_p.h) | DIFF 43.8% (port_file.py), 99.x% -S-like: see below |
| 0x4bd1e4 | targetHealth (0.3) | EXACT 100%, part p2 (0x4bd1e4-0x4bd2a4 with the two float literals) |
| 0x4bd2a4 | sideClear (0.2; not in the brief's list: the brief's 984 B "function" is two) | DIFF 28.6% (port_file.py); -S 99.4% (cpp_permuter start; permuter 3 rounds, no candidate better) |
| 0x4bd5bc | Vehicle::getZoneClass (name of vehicleOrders.h) | EXACT 100%, part p3 |

- sub_4bd0d0: retail returns `out` after copying through a stack temporary, like `Point3F f(SimObject*)` (return by value; same machine code at the swapped caller vehicle_p2d.cpp, other mangled name). By-value form matches except the temporary of the `def->off48` argument (retail copies from [edx+0x48]; ours does `add edx,0x48` first; tried Point3F off = ..., via DefRef *d, per-float ctor (worse)). Pointer form (keeps the name the swapped caller links) differs in the tail (all three dwords stored before `mov eax,ebx`). Stop rule.
- sideClear: differences left: the inline SimObjectTransformQuery constructor (`mov [ebp-0x74],0x401`) is emitted before `mov eax,ebx` (retail after the lea), and the loop element `list[i]` stays in eax in retail (a local pointer takes edi; using list[i] at each use was worse, 65%). The list elements' `isRemoved()` test in retail is a single-level inline test.
- Compiler notes: `if (...) return a; else return b;` chains matter for the dead trailing `jmp` (targetWeapons); the isHostile inline and BitSet32 temp copies (`getType().test(m)`) reproduce the `setne/and/test` idiom.

## Header requests / names
- vehicle_p.h declares sub_4bd0d0 as `void (SimObject*, Point3F*)`; retail returns the pointer: if the by-value form is made exact later, vehicle_p.h and its swapped callers (vehicle_p2d.cpp, vehicle_p2z.cpp) need `Point3F sub_4bd0d0(SimObject*)`.
- vehicleOrders.h Vehicle::getZoneClass is defined here with my own partial Vehicle view in esShapeInstance_p.h (the real callees Vehicle::sub_46fc80 and StaticShape::findTarget need vehicle_p.h/staticShape_p.h's classes; vehicleOrders.h's Vehicle does not declare them). If vehicleOrders.h got `int sub_46fc80(int)` the view could go.

## Gate
tools/check_state --full (one run, list = lead's current list + 3 lines): stage 3 and M4+ FAIL, not for these parts: relink_triage names simGuiBulletSimpleText (3 bytes in data 0x6ccfac), p_scane and p_rastdc (data), all at swaps lines already in tools/swaps.txt (the lead's list is unchanged since my copy). 0 UNRESOLVED-AFTER-SWAP in name_conflicts; lib_extern_check 0 flagged for the three parts. So the three lines are listed unproven.

## Lab proposals
none

```records
class_run
  file: esShapeInstance2.cpp (0x4bcff4-0x4bd620, object helpers after ESShapeInstance)
  retail_range: 0x4bcff4-0x4bd620
  runs: 1
  written: 6
  exact_swapped: 4
  exact_waiting: 0
  functional: 0
  diff: 2
  left: sub_4bd0d0, sideClear
  report: recon/notes/reports/shapeinstanc_2026-12-01.md
```
