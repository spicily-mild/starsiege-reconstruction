# saveload run, 2026-11-27e: SimGui::SaveLoadDelegate

## Bounds and evidence
File = retail code 0x541950-0x5423f0 (ctor .. thunk of slot 32 at 0x5423e8) plus the Axis/Timer inline helper block 0x5423f0-0x5424e4
(communal-style inline functions, float constants in the code stream; not written, the delinker keeps it, as in hudManager.cpp);
data 0x6e62b8 (".sae" ".dtb" ".dtf" header literals, C38) .. 0x6e641c literals, vtable 0x6e6428, Responder vtable 0x6e64b4.
- Start: Omniweb (ctor 0x54155c, vtable 0x6e61e8 + Responder vtable 0x6e6274) has no literals and its code ends at 0x541950 (thunk
  0x541854). The header literals at 0x6e62b8 are the first data after its vtables: SaveLoad's _DATA starts there.
- End: DebriefDelegate ctor 0x5424e4 starts the next file: its vtable 0x6e660c lies behind its own literals (0x6e6507-); vtable, literals,
  vtable is a TU boundary (a TU's literals precede its vtables). So 0x541950-0x5424e4 is one file; the brief's range 0x541950-0x546e24 is
  at least three (SaveLoad, Debrief with the 14 KB vfunc_29 0x543478, GuiTextFormat 0x5432f4...). Not written: Omniweb 0x54155c-0x541950
  (another file), DebriefDelegate onward.

## Functions (all names GUESSES, 0.3-0.5; no Tribes/fork file exists)
| addr | name | verdict |
| 541950 ctor | SaveLoadDelegate() | EXACT (in the draft; C30: emits vtable, not a part) |
| 541988 | onNewContentControl (slot 29) | EXACT (p1) |
| 541a64 | onAdd (slot 13) | EXACT (p1) |
| 541aa0 | setPage(int) | DIFF 85%, 240 B = retail; switch(p) right; this/content registers swapped (retail this=ebx, content=esi), and retail loads the Responder vptr before the lea (mov ebp,[edi+6c]; lea eax,[edi+6c]); tried: switch, declaration order, ActiveCtrl cast (wrong slot 0xf4), Responder* local, cast |
| 541b90 | refreshFileList | EXACT (p2) |
| 541c34 | getFileName | DIFF 95.6%, 158 B = retail; retail emits "jne +2; xor eax,eax; jmp end; mov eax,esi; jmp end" (return 0 first, then the buffer); tried ternary, if/else forms, result variable |
| 541cd4 | showInfo(SaveGame*) | EXACT (p3) |
| 541e64 | doSave | EXACT (p3) |
| 541eb8 | selectionChanged | EXACT (p3) (needs GuiButton cast, RTTI 0x4c834c) |
| 5420bc | onSave | EXACT (p3) |
| 542174 | onLoad | EXACT (p3) |
| 5421e4 | onDelete | EXACT (p3) |
| 542238 | leave(bool) | EXACT (p3) |
| 542260 | onCancel | EXACT (p3) |
| 54228c | onMessage (slot 32) | EXACT (p3) (case order 2335e,23355,23356,2335b,2335d,2335c) |
| 542330 | onDialogPop (slot 28) | EXACT (p3) (bool confirmDelete; bool delayedSave = !confirmDelete) |
| 5423b4 | preRender (slot 23) | EXACT (p3) |
| 5423e8 | thunk of slot 32 | emitted with the vtable (ctor part), not a function of a part |
Parts: p1 0x541988-0x541aa0 (+ data 0x6e62b8-0x6e62e0 with the three header literals), p2 0x541b90-0x541c34 (data 0x6e62e0-0x6e6300),
p3 0x541cd4-0x5423e8 (data 0x6e6300-0x6e641c).

## Compiler notes
- Responder slot 15 is loseFirstResponder, 16 becomeFirstResponder (Tribes order) : retail calls slot 0x40 = becomeFirstResponder.
- `bool x = !f(); if (f-result) ... if (x)` : retail onDialogPop keeps !confirm in ebx (cmp/sbb/neg).
- A branch pair printed in retail order (non-null / success branch first) matched in showInfo, selectionChanged.
- `Vector::last()` is what 0x541cd4 uses for the last inventory name.

## Layout (saveLoadDelegate_p.h): +0x58 Canvas*, +0x5c int page (0 save, 1 load), +0x60 char name[0x34]; RTTI 148 B.
Files written: recon/include/saveLoadDelegate_p.h, recon/program/code/saveLoadDelegate.cpp, saveLoadDelegate_p1..p3.cpp, recon/program/tools_saveload/ (fd.sh, pf.sh, variants).
GuiButton (RTTI 0x4c834c) is declared in the draft and p3 (class GuiButton : public SimpleText {}); the header edit was refused while a gate ran: move it into the header when convenient.

## Gate and swaps lines
Gate 2 of 2 (2026-11-27): `ALL CHECKS PASSED` (841 swaps). Gate 1 failed on p3: the onMessage jump table pointed at the case blocks in a different
order (funcdiff and port_file mask table entries; the placement check does not): retail source order of the cases is 0x2335e, 0x23355,
0x2335c, 0x2335b, 0x2335d, 0x23356 (table: 0x23355 -> 5422d9, 0x23356 -> 542310, 0x2335b -> 5422f2, 0x2335c -> 5422e2, 0x2335d -> 542301, 0x2335e -> 5422d0).
```
recon/program/code/saveLoadDelegate_p1.cpp 541988 6e62b8
recon/program/code/saveLoadDelegate_p2.cpp 541b90 6e62e0
recon/program/code/saveLoadDelegate_p3.cpp 541cd4 6e6300
```
Permuter (getFileName, 3 rounds, recon/program/tools_saveload/perm_getFileName.txt): no improvement (-S 98.4%, raw 96.8%). setPage: register-only (-S 96%), no permuter run.
Blocker: ctor 0x541950 (53 B, exact) waits for a whole class (C30); setPage 0x541aa0 and getFileName 0x541c34 are DIFF at the stop rule.

## Lab proposals
none

```records
class_run
  file: saveLoadDelegate.cpp (SimGui::SaveLoadDelegate)
  retail_range: 0x541950-0x5424e4
  runs: saveload 2026-11-27e
  written: 17
  exact_swapped: 14
  exact_waiting: 1
  functional: 0
  diff: 2
  left: ctor 0x541950 (C30), setPage, getFileName; Omniweb 0x54155c-0x541950, DebriefDelegate, GuiTextFormat after it
  report: recon/notes/reports/saveload_2026-11-27e.md
```
