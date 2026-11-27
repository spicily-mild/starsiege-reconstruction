# headanimate (SimGui::GuiHeadAnimate), 2026-11-27c, run by Sonnet 5.5 (pilot pair with ynbutton)

## Bounds and evidence
File = 0x501e34-0x502cbc. Starts at the constructor 0x501e34 (only user of vtable 0x6db4e8). Before it: 0x501cf0-0x501d30 nine 8-byte Responder thunks and the 252-byte block 0x501d38-0x501e33 end the GuiScanxEntry file (swapped parts simGuiScanxEntry_p3 and twin 0x501ca0). The file ends with the static initialiser 0x502c54 (RandomGen at 0x722294, seed 0x8377) and eleven 8-byte Responder thunks 0x502c64-0x502cb4. 0x502cbc-0x502daf (Timer getElapsed/reset helper copies, "MORE STARTS 502cd0 502cdc 502cec 502d94") belongs to the NEXT file (GuiVehIcon, first function 0x502db0, same pattern as vehicon's note on 0x50368c). Data 0x6db490: ".sae" ".dtb" ".dtf" (C38 header literals), "Ghostpilot_cybrid.bmp" 0x6db49f, "Ghostpilot_human.bmp" 0x6db4b5, "IDSMK_*" 0x6db4ca, "IDBMP_*" 0x6db4d2, then type descriptors and vtables 0x6db4e8 / 0x6db5f0.
Layout (RTTI 824 B = 0x338, base SmackerCtrl 0x30c, used as in recon/include/smackerCtrl.h): guiHeadAnimate_p.h, evidence in its comment. Sibling GuiVehIcon (simGuiVehIcon.cpp) gave onMouseEnter/onMouseDown/onAction/onMessage/drawFrame; SmackerCtrl::update gave loadPalette (0x5021c8). sources.py: no Tribes / fork / June 1999 hit for GuiHeadAnimate.

## Functions (all names GUESSES 0.2-0.4 unless a vtable override)
| addr | name | verdict | note |
| 501e34 | GuiHeadAnimate() | EXACT | emits vtable + thunks (C30): not in a part |
| 501edc | open(int tag) | EXACT | `if (smk) {...} else still = loadByTag` order matters |
| 501f78 | open(const char*) | EXACT | |
| 502040 | onAdd | EXACT | |
| 50215c | onMouseDown | EXACT | needs onMouseEnter declared BEFORE onMessage (slots 62, 63) |
| 502190 | onAction | EXACT | |
| 5021b0 | onMessage (Responder) | EXACT | |
| 5021c8 | loadPalette (0.3) | EXACT | palette half of SmackerCtrl::update |
| 502284 | setVisible | EXACT | |
| 5022d0 | onPreRender | EXACT | `if (isVisible() != 0)`: plain `isVisible()` emits a second setne/test pair |
| 502418 | onRender | DIFF 97.7% (-S 98.8%) | see below |
| 502624 | setForceEnd (0.2) | EXACT | |
| 50262c | drawFrame (0.3) | EXACT | flips NONE,Y,Y,NONE |
| 5028c4 | onMouseEnter | EXACT | |
| 5028fc | inspectRead | EXACT | noFrame read through a local `Int32 nf`, then copied |
| 5029bc | inspectWrite | EXACT | not in a part (literals share dword 0x6db4c8 with p1) |
| 502a90 | write | EXACT | |
| 502b84 | read | EXACT | |
Unwritten: the static initialiser 0x502c54 is `RandomGen headRandom(0x8377)` in the draft (compiled, not in a part); thunks are compiler output.
onRender first difference: the inline `RandomGen::getInt(unsigned max)` (as vehicle_m2 Vehicle::getMountPosition, same unsolved shape). Retail: `mov esi,4; call getInt; mov [ebp-0xc],esi; push -1; mov edx,[ebp-0xc]; mov edi,eax; push edx; push edi` (max in a stack slot, r in edi); ours: max in edi, r in the stack slot. Everything else (frame, the two Point2I temporaries written as `&Point2I(a, b)` in the call, order of branches) is identical. Tried: 4 spellings of the body in the header, 5 as free inline functions, locals instead of an inline, `const unsigned &`, `unsigned n=4` argument (the only one that gives the 0x34 frame), cpp_permuter (no candidate better). Stop rule reached.

## Parts (gate: ALL CHECKS PASSED, 819 swaps)
p1 0x501edc-0x502418 (9 functions, 1,340 B, data 0x6db490 mid-dword end at 0x6db4ca), p2 0x502624-0x5029bc (4 functions, 920 B), p3 0x502a90-0x502c54 (write, read, 452 B). inspectWrite (210 B) is left out because its literals "IDSMK_*" start at 0x6db4ca, the dword where p1's data ends (two parts cannot share a dword); onRender (524 B) and the constructor (168 B) are the other gaps. If onRender is made exact, p1+onRender+p2 become one part, inspectWrite goes in with it, and the constructor can follow as a part of the whole class.

## Compiler notes (for BORLAND_QUIRKS via the lead)
- `if (isVisible()) {...}` with a large body: second `setne/and/test` pair; `if (isVisible() != 0)` or `flags.test(Visible)` gives retail's single test.
- Address of a `Point2I` temporary as call argument (`&Point2I(x, y)`) compiles in bcc32 5.02 and initialises the temporaries after the bitmap conversion, as retail; named locals initialise earlier and change the frame.
- Slot numbering: a Responder override declared after another changes slot (onMouseEnter 62 before onMessage 63).

## Files written
recon/include/guiHeadAnimate_p.h (new), recon/program/code/simGuiHeadAnimate.cpp (draft), simGuiHeadAnimate_p1.cpp, _p2.cpp, _p3.cpp (cut by recon/program/tools_headanimate/cut_parts.py), variants v_*.txt and runvar.py in recon/program/tools_headanimate/. Console/communal pins: none (no console.h Vector instances seen; the header includes console.h, lead may check).

## Lab proposals
none

```records
class_run:
  file: SimGui::GuiHeadAnimate (file 0x501e34-0x502cbc)
  retail_range: 0x501e34-0x502cbc
  runs: headanimate 2026-11-27c
  written: 18 of 18
  exact_swapped: 15 (p1 9, p2 4, p3 2)
  exact_waiting: 2 (constructor 0x501e34, inspectWrite 0x5029bc)
  functional: 0
  diff: 1 (onRender 97.7%)
  left: static initialiser 0x502c54 and the 11 Responder thunks are compiler output
  report: recon/notes/reports/headanimate_2026-11-27c.md
blocker:
  file: simGuiHeadAnimate.cpp
  exact_bytes_waiting: 378
  blocker_addr: 0x502418
  blocker: GuiHeadAnimate::onRender (524 B)
  what_differs: inline RandomGen::getInt(max): max in a stack slot and r in edi in retail, the reverse in ours; the same shape as Vehicle::getMountPosition
  rounds_spent: 3
  source: headanimate 2026-11-27c
```
