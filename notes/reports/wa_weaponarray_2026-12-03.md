# wa_weaponarray (WeaponArray/Weapon/WeaponMount 0x496204-0x499ff4)
Draft: recon/program/code/Weapon_p1.cpp (77 fns, 28 DIFF). No swaps lines.
- getTotalMass 0x495c58, getTotalCombatValue 0x495cf0: 100% exact (port_file/try_func strict) with `int i = 0; unsigned char *p = l->ids; for (; i < l->count; i++, p++)`; BUT swap_preflight shows 0x495c58 already owned by weaponArray_p6.cpp (line 711): nothing to add.
- onRemove 0x496330: 91.3% (register only, 3 variants no move). removeMultiplier 0x4973b0: 93.6%, retail has extra `mov eax,ecx` before the ammo store; 4 spellings 46-90%.
- getList 0x495af0 88.5->92.3% (p declared before for(int i...;i++,p++)); retail inits i then lea p after the count store; readIds 0x495f6c 72.2%.
- WeaponGroup::next/prev 93.0/93.7%: retail keeps the modulo result in esi before the store; temp variants no change.
- applyList 0x495794 95.5% (strict), diff at +0x215 (cond order of the nested null tests).
Scratch copy of draft with the loop fix: recon/program/tools_wa_weaponarray/Weapon_p1_x1.txt.
## Lab proposals
none
```records
class_run:
  file: Weapon_p1.cpp
  retail_range: 0x496204-0x499ff4
  runs: 1
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 7
  left: 28
  report: recon/notes/reports/wa_weaponarray_2026-12-03.md
```
