# Fixture: the records block of the shields run, transcribed from the hand-written rows of 2026-11-25 (gate of scripts/record_run.py).

```records
start:
  addr: 0x519fc0
  evidence: push ebx/esi/edi prologue after the 20 B constant pool 0x519fac-0x519fbf inside the 0x519cf0 row; tickHighlight (guess 0.2), DIFF draft in simGuiHudShields.cpp (matcher shields report 2026-11-25; retdis)
blocker:
  file: simGuiHudShields_p3.cpp (makeLabels 924 B exact) + whole file (ctor/vtable/thunks)
  exact_bytes_waiting: 924
  blocker_addr: 0x519fc0
  blocker: HudMtrShields::tickHighlight (276 B) and drawLabels 0x51a884 (264 B)
  what_differs: p3 line 51a4e8 6de327 shifts data by 4 B from 0x6de338: the drawGauge literal of the unswapped span is not supplied; an exact tickHighlight would let one part run drawGauge..makeLabels. tickHighlight -S 95.8 (retail esi/edi/ebx, ours ebp; permuter 3 rounds nothing); drawLabels -S 98.3 (argument addresses formed between the two point builds)
  rounds_spent: 2
  source: recon/notes/reports/shields_2026-11-25.md
class_run:
  file: HudMtrShields file (HUD meter run, part 3)
  retail_range: 0x519350-0x51aed8
  runs: shields 2026-11-25
  written: 20
  exact_swapped: 16 in 4 parts (simGuiHudShields_p1,p2,p4,p5; 4540 B)
  exact_waiting: 2 (makeLabels p3: 4 B data shift; ctor exact modulo BSS relocations, needs vtable/file-end block)
  functional: 0
  diff: 2 (tickHighlight, drawLabels: stop rule; blockers.csv)
  left: AimReticle 0x51aed8 next
  report: recon/notes/reports/shields_2026-11-25.md
workaround:
  kind: stand-in class
  files: recon/include/simGuiHudShields.h, simGuiHudShields_p4.cpp
  what: ShieldModulatorView stands in for ShieldModulatorState with an inline disabled() (retail inlines it at 0x51a99c); shieldNear duplicates vehicle_m3.h coordNear; header includes shieldState.h, not vehicle_p.h
  what_it_may_mean: shieldState.h ShieldModulatorState lacks the 1999 inline member disabled(); vehicle_p.h struct ShieldState and shieldState.h class ShieldState are two declarations of one object (Vehicle +0xa04)
  evidence: matcher shields report 2026-11-25, Stand-ins section
  resolution: headers: add disabled() to ShieldModulatorState, unify the two ShieldState declarations, one shared coordNear
quirk:
  text: **HudMtrShields (matcher shields, 2026-11-25; exact functions).** `if (!a || !b) return;` matches where two `if`s give eax/edx differences. Borland does not inline an inline function holding `if`/`goto` (it is called); a ternary-only member is inlined. `const T &t = arr[i]` (a reference, not a pointer) gives retail's induction base. A frame 24 B larger than needed came from three unused `Point2I` locals (leftover of an earlier version). `for (...; x++, d++, s++)` keeps that increment order. A one-case `switch (a) { case 9: }` gives `mov ecx,edx; sub ecx,9; jne`, `if (a == 9)` gives `cmp edx,9`. Not solved: tickHighlight 0x519fc0 register choice, drawLabels 0x51a884 address order (blockers.csv).
  files: simGuiHudShields_p1..p5.cpp, recon/notes/reports/shields_2026-11-25.md
log:
  session: 52nd
  text: **S1 class run, HUD meters part 3 (matcher shields): the HudMtrShields file 0x519350-0x51aed8** (ctor with vtable 0x6de344 to the 9 Responder thunks + 252 B block 0x51addc-0x51aed8; data 0x6de304 statics, ".dtb .dtf .sae", "%0.0f%%", "70", "%0.0f" x2, RTTI 0x6de338). 20 functions written (recon/program/code/simGuiHudShields*.cpp, private header recon/include/simGuiHudShields.h), 18 exact, 16 swapped in 4 parts (4,540 B; accept_run 100%; lead's check_state --full ALL CHECKS PASSED, 668 files, 54.394% bytes matching). makeLabels exact but its part p3 shifts data 4 B (blockers.csv); tickHighlight and drawLabels at the stop rule. New start 0x519fc0 (tickHighlight). Names guesses (0.2). W-021, quirks C77.
```
