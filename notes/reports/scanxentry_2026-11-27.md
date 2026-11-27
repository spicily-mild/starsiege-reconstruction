# scanxentry report, 2026-11-27 (SimGui::GuiScanxEntry, retail 0x5012e4-0x501cf0 of a file 0x5011fc-0x501e34)

## Bounds and evidence
- ONE 1999 file. Head: constructor 0x5011fc (first and only user of vtable 0x6db348; xref/queue label it GuiEncyEntry, RTTI of the vtable says GuiScanxEntry: table clash, not mine to fix) and 0x5011fc-0x5012e4 (ctor, 232 B) is OUTSIDE my limits.
- Tail: nine 8-byte Responder thunks 0x501cf0-0x501d38, then the compiler's 252 B inline block 0x501d38-0x501e34 (last thunk + Control inline virtuals incl. Timer helpers; same as guiScanXList.cpp 0x507de4-0x507f20). Both belong to the vtable-emitting head part, so not written (C30).
- 0x501e34 is the constructor of GuiHeadAnimate (vtable 0x6db4e8, literals 0x6db49f..): a SEPARATE file. Queue row GuiHeadAnimate (0x502040-0x502db0) is NOT the same file as GuiScanxEntry; decided from the ctor at 0x501e34 and the data order.
- The 0x500758-0x5010b8 block is a near-identical sibling class (same setUpdate/wrapText/editResized/resize/onMessage shape): not in my limits, can copy these spellings.
- Class shape: a scan entry box (icon by kind from the scan list's tag table, title = makeFileName(scanId), wrapped text via SimGui::wrapText, frame while pressed). Names are guesses 0.3. Header recon/include/guiScanxEntry_p.h (new).

## Functions (all GUESSED names, 0.3)
| addr | name | verdict |
|---|---|---|
| 0x5012e4 | setEntry | EXACT (p1) |
| 0x501404 | layoutText | EXACT (p1) |
| 0x501460 | editResized (slot 31) | EXACT (p1) |
| 0x501474 | setFont | EXACT (p1) |
| 0x5014b4 | resize (slot 32) | EXACT (p1) |
| 0x5014c8 | onMessage (slot 62, new virtual) | EXACT (p1) |
| 0x5014f0 | measureHeight | EXACT (p1) |
| 0x50158c | onRender (slot 30) | EXACT (p1) |
| 0x5015cc | drawIcon | EXACT (p1) |
| 0x501638 | drawTitle | DIFF 78% -S 91.1%: retail keeps an extra callee-saved register (edi), our compile spills sfc; permuter (3 rounds) found nothing |
| 0x5016f0 | drawLines | EXACT (p2) |
| 0x501814 | drawFrame | DIFF: retail frame 0x70 B, 725 B; ours 796 B. Retail's eight points overlap in 4-byte steps (Ghidra: p2=(esp+0,4), p3=(esp+4,8), p4=(esp+8,0xc)), so they are not separate Point2I locals; spelling not found (one round: named locals as drawSelection of guiScanXList.cpp) |
| 0x501aec | onAdd (slot 13) | EXACT (p3) |
| 0x501b3c | onAction (slot 52) | EXACT (p3) |
| 0x501b5c | inspectRead (slot 11) | EXACT (p3) |
| 0x501bcc | inspectWrite (slot 12) | EXACT (p3) |
| 0x501c44 | write (slot 1) | EXACT (p3) |
| 0x501ca0 | read (slot 0) | EXACT, written in simGuiScanxEntry.cpp; the swapped twin recon/twins/int/code/GuiScanxEntry_501ca0.cpp stays (NOT dropped: p3 ends at 0x501ca0) |

Not written (outside limits or C30): ctor 0x5011fc, thunks 0x501cf0-0x501d38, inline block 0x501d38-0x501e34.
Finding: Vector<Int32> member order: lineStart at 0x1e0, lineLen at 0x1f0; Borland pushes wrapText's stack args left to right (4th param first). The first draft had them swapped; drawLines' third strncpy arg is the 0x1fc array.
Compiler notes: `if (!(n && (bool)font)) return 0;` with `n` cached in a local reproduced measureHeight; the `max` came out as `Int32 *r = (b > a) ? &b : &a; a = *r; return a;`.
Files: recon/include/guiScanxEntry_p.h, recon/program/code/simGuiScanxEntry.cpp (whole, with drawTitle/drawFrame DIFF), simGuiScanxEntry_p1/p2/p3.cpp. No shared header changed; includes of editor/darkstar strings only.
Gate: ALL CHECKS PASSED (807 recon files swapped, work/scanxentry/check_full.log). name_conflicts: 0 UNRESOLVED-AFTER-SWAP.

## Lab proposals
none

```records
class_run:
  file: GuiScanxEntry file (tail, ctor excluded)
  retail_range: 0x5012e4-0x501cf0
  runs: scanxentry 2026-11-27
  written: 18
  exact_swapped: simGuiScanxEntry_p1,p2,p3 (15 functions, 1,580 B)
  exact_waiting: read 0x501ca0 is the swapped twin
  functional: 0
  diff: drawTitle, drawFrame at the stop rule
  left: ctor 0x5011fc-0x5012e4 and thunks/inline block 0x501cf0-0x501e34 (head part, not in this run's limits); 0x501e34 is GuiHeadAnimate's own file
  report: recon/notes/reports/scanxentry_2026-11-27.md
```
