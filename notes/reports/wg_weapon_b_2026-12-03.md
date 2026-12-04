# wg_weapon_b 2026-12-03 (Weapon/WeaponArray 0x497e00-0x499b0c, 160th run)
Holes of range_state: 0x498188 Weapon ctor and 0x4982f4 dtor (C30, skipped), 0x498420/0x498464 attachToReactor/detachFromReactor (earlier stop rule, skipped), 0x498c40 weaponFireDirect (wf: DIFF 96.4%, its stop rule), 0x498f78 (NOT WORKED before: mine), 0x499204 (simGuiHudAimRet runs, skipped).

| address | name | size | verdict |
| 0x498f78 | weaponFireHoming (GUESS 0.2) | 648 B | DIFF 83.9% (try_func.py strict) |

Draft: recon/program/code/weaponArray_ug1.cpp (not swappable: DIFF); private header recon/program/code/weaponArray_ug_proj.h = copy of projectile_p.h plus ONE declaration `Projectile(int datId, TMat3F *tm, Point3F *vel, int owner)` (ctor 0x448810, declared only).
Findings: ctor args edx=id, ecx=tm, stack pushed left to right: vel then owner (retail pushes [target+0x194] first, then w+0x60). Target object (param 3, passed as int by the p10/p11 externs) has BitSet32 at +0x48, Point3F at +0x194, object at +0x204 with a flag at +0x110 (stand-in struct HomingTarget in the .cpp, GUESS 0.2). Zero velocity Point3F used when the dot product of the weapon's y axis and the target's +0x194 is negative; with a target point and WeaponData::converge the velocity is normalise(pos - tm->p) * projSpeed, plus the target's +0x194 when the dot is >= 0.
Remaining differences: (1) the target flags test: retail `lea eax,[edi+0x48]; mov edx,[eax]; test dh,2; mov [ebp-0x1c],edx` (a local copy of the bits), mine `mov eax,edi; test byte [eax+0x49],2` (BitSet32::test, or `(unsigned)flags & 0x200`, 79.6%); (2) the else branch copies the y-axis row straight into -0x48.. in retail; mine goes through a temp; (3) frame: retail has the three Point3F locals at -0x3c/-0x48/-0x54 and 12 scalar temps; mine with the `float c = charge` temp is 0x58 (4 B too many), without it 0x54 but the charge copy `mov [ebp-0x30],eax` is then absent (83.9% is the variant without it). Tried: reference/outer-declared vectors (worse, 43-60%), Point3F copy forms, scale as two passes (matches), BitSet32 forms. Stop rule reached (two rounds); permuter not run (budget).
Requests: (a) HEADER REQUEST projectile_p.h: `Projectile(int datId, TMat3F *tm, Point3F *vel, int owner);   // 0x448810`; (b) the p10/p11 externs declare `int target` for what is a pointer (would let the register allocation match).
Names guessed: weaponFireHoming (0.2, from the p10/p11 externs), HomingTarget (0.2).
Not worked: ctor/dtor 0x498188/0x4982f4 (C30), attach/detachFromReactor (stop rule earlier), 0x499204.

## Lab proposals
none

```records
class_run
  file: weaponArray_ug1 (Weapon/WeaponArray 0x497e00-0x499b0c)
  retail_range: 0x497e00-0x499b0c
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 5
  report: recon/notes/reports/wg_weapon_b_2026-12-03.md
header_request
  header: recon/include/projectile_p.h
  change: add `Projectile(int datId, TMat3F *tm, Point3F *vel, int owner);   // 0x448810` (declaration only)
  evidence: call sites 0x4990a3/0x49913f/0x499184 in 0x498f78: edx=id, ecx=tm, stack vel then owner pushed left to right
```
