# beamrenderim run, 2026-11-27 (ESBeamRenderImage / ESBeam, retail 0x4909f8-0x494248)

## Bounds and evidence
File (GUESS 0.5): 0x4909f8 (ESBeamRenderImage::render, first vtable user) to 0x494248. 0x49045c-0x4908ac are helpers called from Tank/Flyer/Projectile
pack code and SimCameraWaypoint (xref.py): other files, not written. The tail 0x494040-0x494248 is the TaggedClass<ESBeam> block.
ESBeam: RTTI 0x548, base SimContainer (0x94 B). Layout in recon/include/esBeamRenderImage_p.h (new; offsets asserted by typedef checks).
Retail finds: SimGame::getManager(1) is SERVER here (recon enum SERVER=1); +0x48 is SimObject::type (not netFlags, +0x4c is); the retail code
uses inline Point3F::set/*=/+=/-= and a by-value min/max helper pair (by-reference compare `a < b ? a : b`, `a > b ? a : b`).
Tribes: projLaser.cpp BeamRenderImage::render not read (render 2460 B not reached; budget).

## Functions (guessed names, confidence 0.2-0.3)
0x491504 resetState  EXACT | 0x491660 pickMode EXACT | 0x4929c4 stepA EXACT | 0x492acc stepB EXACT | 0x492bf4 setupNode EXACT
0x493170 processEvent EXACT (twin copy) | 0x493194 onAdd EXACT | 0x4931d0 onRemove EXACT | 0x493200 onDeleteNotify EXACT | 0x49324c EXACT
0x493360 onTimeEvent EXACT | 0x4933b0 processQuery EXACT
0x49328c onMessageEvent DIFF (esBeamRenderImage_p3m.cpp, unswapped): compiled 208 B vs 212 B. Retail compares getManager(SERVER) with a fresh
 `mov ecx,[ebx+0x44]` and reloads manager for the time; ours caches manager in esi. Tried: manager/getManager() in compare and time, a named
 SimTime temp (worse, 220 B). Inlined SimMessageEvent::post(this, now+1.0f, 1) is right. Stop rule reached for the register choice.
NOT WORKED (23): render 0x4909f8, 0x491394, ctors/dtor 0x4913a8 0x491470 0x4914ac, 0x4916c0, 0x491d64, 0x49234c (24 B, ++idx % count), 0x492364,
 0x492cf8, 0x492f58, 0x4931d0.. done, 0x4933c8, 0x493a98, packUpdate 0x493aa0, unpackUpdate 0x493d28, 0x493fe8, 0x494040.. tail.
 0x49234c is a one-liner worth a fresh agent's first minute: `int r = nextNode + 1; nextNode = r % nodeCount; return r / nodeCount;` (Ghidra).

## Parts
p1 0x491504-0x4916c0 444 B; p2 0x4929c4-0x492cf8 820 B (code-segment float 1.0f at 0x492cf4 is produced by the compiler itself);
p3 0x493170-0x49328c 284 B (contains twin 0x493170: DROP the line `recon/twins/int/code/ESBeam2_493170.cpp 493170` from tools/swaps.txt);
p4 0x493360-0x4933c8 104 B (onTimeEvent has the double 0.0001 in-code constant, produced by the compiler).
Total 1652 B. Gate: ALL CHECKS PASSED with the twin line removed from work/beamrenderim/swaps.txt (807 files). name_conflicts: 0 UNRESOLVED.
Files: recon/include/esBeamRenderImage_p.h, recon/program/code/esBeamRenderImage.cpp (index only), _p1.._p4.cpp, _p3m.cpp (draft).
Compiler notes: a by-value BitSet32 copy `BitSet32 t = target->typeMask(); if (t & mask)` gives retail's `test ecx,mask / mov [esp],ecx`
(BitSet32::test() gives setne). Unexamined by us: 0x4487dc (delinked, any name), 0x645878 / 0x447160 sub-objects of ESBeam (opaque pads).
New function starts: none beyond the brief.

## Lab proposals
none

```records
class_run:
  file: ESBeamRenderImage+ESBeam (esBeamRenderImage_p1..p4.cpp; file and names are guesses 0.3)
  retail_range: 0x4909f8-0x494248
  runs: beamrenderim 2026-11-27 (part 1)
  written: 13
  exact_swapped: 12 in 4 parts (esBeamRenderImage_p1..p4; 1,652 B)
  exact_waiting: 0
  functional: 0
  diff: 1
  left: render 0x4909f8, ctors/dtor 0x4913a8-0x4914ac, 0x4916c0, 0x491d64, 0x49234c, 0x492364, 0x492cf8, 0x492f58, 0x4933c8, pack/unpackUpdate, tail 0x493fe8-0x494248; onMessageEvent 0x49328c at the stop rule (register)
  report: recon/notes/reports/beamrenderim_2026-11-27.md
```
