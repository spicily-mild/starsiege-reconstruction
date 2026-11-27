# Class run profilepack (2026-11-27e): SimGui::GuiProfilePack

Everything here is a reconstruction; names other than the RTTI class name are GUESSES (0.3).

## Bounds and evidence
File 0x4d63d4-0x4d6fb8 (retail 1.000), data 0x6d5dd4-0x6d5f9f (literals 0x6d5dd4-0x6d5e03, RTTI ptr, vtable 0x6d5e10, Responder vtable 0x6d5f2c).
- Start 0x4d63d4: the qsort compare function of loadProfiles (0x4d6740 pushes 0x4d63d4; it compares Entry::name with
  0x671af8 = _stricmp). The twin file recon/twins/int/code/J11Dbg_4d63d4.cpp holds it in the relink (left to it; part p1 calls it by the
  twin's name). Then the constructor 0x4d63f4 (ArrayCtrl ctor 0x5bdda4, vtables 0x6d5e10 / 0x6d5f2c).
- End: Vector<Entry*> triple 0x4d6e7c (dtor) / 0x4d6eac (ctor) / 0x4d6ec8 (resize), the eleven 8-byte Responder thunks 0x4d6f60-0x4d6fb0
  (GUI file-end marker); 0x4d6fb8 is GuiButton's constructor (simGuiButton.cpp, not mine).
- Data: 0x6d5dd0 is the previous file's last pointer; ".sae" (simAction.h default argument) at 0x6d5dd4, then faces\*.bmp, faces\,
  logos\*.bmp, logos\, %s%s up to 0x6d5e03 (dword end).

## Layout (recon/include/guiProfilePack_p.h, evidence in its comment)
512 B: ArrayCtrl (0x1e4, Tribes header) + Resource<GFXBitmapArray> frameBitmaps +0x1e4 (tag 0x29827) + Vector<Entry*> entries +0x1e8
(chunk 5) + bool ascending +0x1f8 + Int32 profileType +0x1fc (0 faces, 1 logos). Entry = {StringTableEntry name; Resource<GFXBitmap> bitmap} (8 B).

## Functions
| addr | name (guess conf.) | verdict | note |
|---|---|---|---|
| 0x4d63d4 | compareEntries (0.4) | twin holds it | written in simGuiProfilePack.cpp with stricmp (0x671af8 = _stricmp per name_conflicts); not compared |
| 0x4d63f4 | ctor | EXACT | not in a part (C30) |
| 0x4d6444 | dtor (slot 7) | EXACT | not in a part (vtable user) |
| 0x4d64a8 | onAdd | EXACT (p1) | |
| 0x4d6550 | onRemove | EXACT (p1) | |
| 0x4d6564 | clearEntries (0.3) | EXACT (p1) | `delete entries[i]` (no own null test) |
| 0x4d65b8 | loadProfiles (0.4) | EXACT (p1) | buffer declared before WIN32_FIND_DATA; cellSize.set before the pattern |
| 0x4d67cc | setAscending (0.2) | EXACT (p1) | reverses the entries |
| 0x4d6860 | onMouseMove | EXACT (p1) | = Tribes ActiveCtrl::onMouseMove line |
| 0x4d6888 | setSelected(const char*) (0.3) | EXACT (p1) | |
| 0x4d68e8 | getSelected (0.3) | EXACT (p1) | |
| 0x4d6928 | cellSelected | EXACT (p1) | |
| 0x4d6978 | onPreRender | EXACT (p1) | |
| 0x4d6980 | onRenderCell | DIFF (-S 98.3%) | retail has one more 4-byte frame slot (0xa0 vs 0x9c): the end point of the second drawLine2d stores y to a temp ([ebp-0x44]) and copies it; ours computes it in registers. Round 1: permuter (97 candidates, no move); round 2 none left in budget -> stop rule after the permuter only |
| 0x4d6c5c | inspectWrite | EXACT (p2) | |
| 0x4d6c9c | inspectRead | EXACT (p2) | |
| 0x4d6ce8 | read | EXACT (p2) | 8 unused dwords then the type |
| 0x4d6da4 | write | EXACT (p2) | `Int32 zero = 0; sio.write(zero)` x8 (keeps 0 in esi like retail) |
| 0x4d6e7c-0x4d6ec8 | Vector<Entry*> triple | compiler-generated | not compared |
| 0x4d6f60-0x4d6fb0 | 11 Responder thunks | compiler-generated | not compared |

## Parts (gate: ALL CHECKS PASSED, 840 lines)
- simGuiProfilePack_p1.cpp 0x4d64a8-0x4d697f (1240 B), _DATA 0x6d5dd4
- simGuiProfilePack_p2.cpp 0x4d6c5c-0x4d6e7b (544 B), no data

## Compiler notes
- write: eight zero dwords with a named `Int32 zero` give retail's `xor esi,esi` + per-call slot stores; `Int32(0)` temporaries do not.
- loadProfiles: `cellSize.set(...)` placed before the pattern assignment gives retail's `lea eax,[ebx+0x1cc]` before `mov esi, literal`.

## Requests
- Lead: the twin J11Dbg_4d63d4.cpp could be replaced by a part with compareEntries (real code in simGuiProfilePack.cpp, callee _stricmp); p1 then calls compareEntries instead of `J11Dbg_4d63d4`.

## Lab proposals
none

## Files written
recon/include/guiProfilePack_p.h, recon/program/code/simGuiProfilePack.cpp, simGuiProfilePack_p1.cpp, simGuiProfilePack_p2.cpp,
recon/program/tools_profilepack/permuter_onRenderCell.txt

```records
start:
  addr: 0x4d63d4
  evidence: qsort compare of loadProfiles (pushed at 0x4d6740), before the GuiProfilePack ctor 0x4d63f4; held by twin J11Dbg_4d63d4
class_run:
  file: recon/program/code/simGuiProfilePack.cpp
  retail_range: 0x4d63d4-0x4d6fb8
  runs: 1
  written: 18
  exact_swapped: 14
  exact_waiting: 2
  functional: 0
  diff: 1
  left: onRenderCell 0x4d6980 DIFF (one extra frame slot, stop rule); ctor/dtor wait for the whole class (C30); compare fn held by twin J11Dbg_4d63d4
  report: recon/notes/reports/profilepack_2026-11-27e.md
log:
  session: 2026-11-27e profilepack
  text: GuiProfilePack (profile faces/logos grid) 16 of 17 functions exact, parts p1 0x4d64a8 (1240 B, data 0x6d5dd4) and p2 0x4d6c5c (544 B) pass the gate; onRenderCell DIFF one frame slot
```
