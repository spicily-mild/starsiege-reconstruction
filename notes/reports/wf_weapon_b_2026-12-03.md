# wf_weapon_b 2026-12-03 (153rd; Weapon/WeaponArray 0x497e00-0x499b0c)

Holes of range_state: 0x498188 (Weapon ctor 364 B) and 0x4982f4 (dtor, 108 B): C30 (ctor/dtor), skipped. 0x498420/0x498464 attachToReactor/detachFromReactor:
blocker row exists (weaponArray_p1, usesReactor test), earlier stop rule. 0x498c40/0x498f78/0x499204 are the open large functions (0x499204 belongs to the simGuiHudAimRet runs).

| address | name | size | verdict |
|---|---|---|---|
| 0x498c40 | weaponFireDirect (free fn, name from weaponArray_p10/p11 externs; builds an ESBeam from the mount; GUESS 0.2) | 824 B | DIFF 96.4% (try_func.py strict); 96.8% under -S |
| 0x498f78 | weaponFireHoming (Projectile factory) | 652 B | NOT WORKED (needs the Projectile ctor 0x448810, not declared in projectile_p.h; target object +0x194/+0x204/+0x110 unknown) |

0x498c40 draft: recon/program/code/weaponArray_rg1.cpp (not swappable). Frame and slots match; the stack-argument reading is: __fastcall pushes stack args left to right, so
5th param (float charge) is [ebp+8] -> ESBeam +0x50c, 4th (int) is [ebp+0xc] -> ESBeam ctor's last argument (cast to SimObject*); mount->fixed's row 2 is the ctor's pac, the
muzzle +y row or the normalised vector to pos is the beam direction; TMat3F::inverse inlined and m_mul(tm->p, inv, &origin) gives the origin.
Remaining differences (two rounds, permuter failed to find the definition): (1) retail reads fixed row 2 as [eax+0x1c] with eax=&fixed computed up front; BCC folds it to
`add eax,0x1c; [eax]`; (2) the ctor's first two register arguments are evaluated data->projectileId (ecx/edx) before ownerId in retail, the reverse in mine;
(3) register allocation for the copy loop setup (lea edi/mov ecx,9 position) and 4 extra instructions. Variants tried: reference/pointer locals for fixed, Point3F ctor from floats,
copy via getRow-like, local id temp (worse), manager temp (+0.7%), component copy of dir (+0.7%).
Names used: ESBeam::f50c (existing), WeaponData::projectileId (existing), SimObject::getManager. No stand-ins.

Requests: none (the Projectile ctor 0x448810 declaration would be needed for 0x498f78: HEADER REQUEST projectile_p.h `Projectile(int id, int owner, TMat3F *tm, ...)`, signature not yet worked out).

## Lab proposals
none

```records
class_run
  file: weaponArray_rg1 (Weapon/WeaponArray 0x497e00-0x499b0c)
  retail_range: 0x497e00-0x499b0c
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 3
  report: recon/notes/reports/wf_weapon_b_2026-12-03.md
```
