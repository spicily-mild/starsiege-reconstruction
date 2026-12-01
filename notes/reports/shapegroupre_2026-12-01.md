# shapegroupre (2026-12-01), ShapeGroupRep, retail 0x44fa30-0x44fe80

Bounds: the file opens at the constructor 0x44fa30 (first user of vtable 0x6ba0ac; helper A 0x44fa18 before it is swapped as helperSet_44fa18) and ends at
0x44fe80 (the next file's header helper set, helperSet_44fe80); only type descriptors lie between the AbstractTaggedClass destructor thunk 0x44fdd0 and it.
Class layout: ShapeGroupRep 188 B = SimShapeGroupRep 188 B, no own data. Members used (all base): type (BitSet32 at +0x48: ctor |= 0x100000, resetUpdateRegions sets/clears 0x20000), manager +0x44, m_objectList count +0x94 / data +0xa0. List members read through GroupMember (byte at +0x1fc bit 1, int at +0x744; StaticShape fields, GUESS names 0.2).
Registration object t at 0x6b9fd0 (tag 'SGRE', 0x108); the data run starts with the default-argument literals .dtb/.dtf/.sae, so p2 includes grdBlock.h, grdFile.h, simAction.h (C38).

Files: recon/include/shapeGroupRep_p.h, recon/program/code/shapeGroupRep.cpp (all 10 functions, not swapped), shapeGroupRep_p1.cpp, shapeGroupRep_p2.cpp, recon/program/tools_shapegroupre/base.cpp.txt.

## Functions (all names GUESSES 0.2-0.4 except the RTTI class name and vtable slots)
| addr | name | verdict |
|---|---|---|
| 0x44fa30 | ctor | EXACT (in shapeGroupRep.cpp, not swappable: C30, needs onAdd) |
| 0x44fa4c | onAdd | DIFF 87.3% (port_file.py); retail has a dead second `pop ebx; ret` after `mov al,1; pop; ret` and the false return last; ours lacks the dead epilogue (55 vs 53 B). Tried 12 spellings (if/else, early return, z at top, bool ok, trailing return, ternary) and the permuter (3 rounds). Best 95.7% (funcdiff.py), stop rule |
| 0x44fa84 | processQuery | EXACT (p1) |
| 0x44fabc | resetUpdateRegions | EXACT (p1) |
| 0x44fb18, 0x44fb2c | _addObject, _removeObject | EXACT (p1; copied from twin) |
| 0x44fb40 | bestMember | functional: funcdiff -S identical after normalisation (85.9% port_file.py); retail keeps best in esi, rank in ebx, list pointer in edi, ours edi/esi/ebx. 6 spellings + permuter, nothing moves the registers |
| 0x44fb88-0x44fe80 | getClass, read, write, static init/dtor of t, descriptors, deleting dtor, create, dump, initFields, ~AbstractTaggedClass | EXACT (p2) |

Swapped twin to drop from tools/swaps.txt: `recon/twins/int/code/ShapeGroupRep_44fb18.cpp 44fb18` (p1 covers 0x44fb18).
Blocker: ctor+onAdd+bestMember (0x44fa30-0x44fa84, 0x44fb40-0x44fb88) not swappable: onAdd DIFF, bestMember registers, ctor C30.
Gate: ALL CHECKS PASSED (1109 swaps, SS_SWAPS = copy of tools/swaps.txt with the twin line removed and the two lines added). name_conflicts: 0 UNRESOLVED-AFTER-SWAP (10 TWO-NAMES, none mine). lib_extern_check: 0 flagged.
Compiler note: onAdd's dead epilogue unexplained. findObject(manager, 7, z) with `SimContainer *z = 0` local reproduces retail's `xor eax,eax; mov ecx,eax`.

## Lab proposals
none

```records
class_run
  file: shapeGroupRep.cpp
  retail_range: 0x44fa30-0x44fe80
  runs: 1
  written: 10
  exact_swapped: 8
  exact_waiting: 1
  functional: 1
  diff: 1
  left: 0
  report: recon/notes/reports/shapegroupre_2026-12-01.md
```
