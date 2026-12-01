# guicomplist run, 2026-11-30 (SimGui::GuiCompList, retail 0x4e80bc-0x4eab34)

## Bounds and evidence
File 0x4e80bc (ctor, vtable 0x6d8900, Responder vtable 0x6d8a1c) to the Responder thunks 0x4eaaec-0x4eab34. Before it: helperSet_4e7fc8 (swapped).
After it: helperSet_4eab3c (swapped), GuiShapeView ctor 0x4eac30 (next file). Tail: Vector<Component *> dtor/ctor/resize 0x4ea9f8/0x4eaa28/0x4eaa44
(48/28/152 B), inline virtuals 0x4eaadc/0x4eaae4 (slots 47/48: cellSize.x/.y), ten 8-byte thunks. Data 0x6d87c3-0x6d88e7 literals (not reached: no part with data).
Twin GuiCompList_4e99d8.cpp (write/read) stays in tools/swaps.txt unchanged (my parts do not hold write/read; its callee GuiCellList::write/read is blocked as in blockers.csv).

## Functions (verdict by funcdiff.py -s unless stated; port_file.py cannot place unnamed ones, they are checked by address)
| addr | guessed name (conf) | verdict |
|---|---|---|
| 0x4e80bc | GuiCompList ctor | EXACT 100% (funcdiff), NOT swapped (C30: ctor needs the whole class) |
| 0x4e8140 | onAdd (sets fontNameTagDisabled=0x24e04 at +0x1c4, loadFrame(0x29827)) | EXACT, in p1 |
| 0x4e816c | setVehicle (0.2, vehCust_p.h name) | EXACT, p1 |
| 0x4e81a0 / 0x4e81d0 | onRemove / onDeleteNotify | EXACT, p1 |
| 0x4e81f4 | loadFrame (0.3) | DIFF 89.3% (funcdiff): retail spills `this` to [esp] and the tag to [esp+4]; first diff +0x7 `mov [esp+4],edx` |
| 0x4e82b4 | clearList (0.3; the inlined Component dtor loop, Vector::clear) | EXACT, p2 |
| 0x4e83ac | buildComponentList | NOT WORKED (needs Vector copy ctor 0x402574 of the global lists 0x71e064/0x7208c0, 0x64d6a0 fpu call) |
| 0x4e85b8 | selectId (0.3) | EXACT, p3 |
| 0x4e85f0 | allowedTypes (0.3) | DIFF 91.2% (funcdiff): retail spills `this` (push ecx; mov [esp],eax; reload) around the inline list718 accessor; mine is a member `mountAt` |
| 0x4e8698 / 0x4e86e4 | getComponentStock / getVehicleStock (script names; the latter is the WEAPON stock, inventory a[]) | EXACT (needed `if (inv) {..return n;} else {..}`), p4 |
| 0x4e872c / 0x4e8780 | swapComponentStock / swapWeaponStock (0.3) | EXACT (dec then re-read, `oldId == newId`), p4 |
| 0x4e87c8, 0x4e8c84, 0x4e9374, 0x4e9b0c | skin list build, addCell, onRenderCell, 0x4e9b0c (3820 B, "skins\\%s") | NOT WORKED (call budget) |
| 0x4e9350 | getSelectedId (0.3) | EXACT, p5 |
| 0x4e9a48 / 0x4e9aac | inspectWrite / inspectRead | EXACT, p6 |
| 0x4ea9f8-0x4eaa44, 0x4eaadc-0x4eab34 | Vector<Component *> instances, inline virtuals, thunks | NOT WORKED (come with the whole class) |

Private header recon/include/guiCompList_p.h: Component (0x38 B), GuiCompList (0x328 B) layout from retail, with a WeaponRecView stand-in
for the 0x7208c0 weapon definition (offsets +0x10/0x30/0x50/0x70 names, +0x94 flags, +0x9c/0xa0 tags, +0xa4, +0xac, +0x178 allowed) -> header request below.
Compiler notes: Resource<> members need no `= 0` in the ctor (default member ctor stores 0); `if (inv) {...return n;} else {...}` reproduces the dead
`pop ebx; ret` after an early return, `else return` outside the else gives a jmp; `a--; if (a == 0)` re-reads where `--a == 0` does not.
Gate: ALL CHECKS PASSED (work/guicomplist/check_full.log), 6 parts, 1018 B.

## Lab proposals
none

```records
class_run
  file: guiCompList.cpp (SimGui::GuiCompList)
  retail_range: 0x4e80bc-0x4eab34
  runs: guicomplist 2026-11-30 (about 60 requests)
  written: 15
  exact_swapped: 13
  exact_waiting: 1
  functional: 0
  diff: 2
  left: 0x4e83ac buildComponentList, 0x4e87c8, 0x4e8c84, 0x4e9374, 0x4e9b0c, Vector instances 0x4ea9f8-0x4eaa44, thunks 0x4eaadc-0x4eab34
  report: recon/notes/reports/guicomplist_2026-11-30.md
header_request
  header: recon/include/Weapon.h
  change: WeaponData needs members at +0x10/+0x30/+0x50/+0x70 (four 0x20 bitmap names), +0x94 flags, +0xac allowed byte, +0x178 allowed byte (guiCompList_p.h WeaponRecView)
  evidence: 0x4e8c84 / 0x4e83ac read them from findWeaponData's record
```
