# tutorialdele 2026-12-04
SimGui::TutorialDelegate, retail 0x54abe4-0x54ad10 (4 functions, 300 B), data 0x6e6e58 ("simCanvas").
Bounds: starts at vfunc_32 0x54abe4 (0x54ab8c is another screen's helper, uses other members); ends at the 28-byte slot 29 0x54ad10 (snowfall_p1 starts 0x54ad2c). No constructor in range.
Source: recon/program/code/tutorialDelegate.cpp = the earlier draft wa_tutorial_x1.cpp, private header tutorialDelegate2_p.h (copy of tutorialDelegate_p.h). Names guesses 0.3.
Verdict (port_file.py): 4 of 4 EXACT, WHOLE _TEXT 54abe4 _DATA 6e6e58. lib_extern_check 0 flagged; name_conflicts 0 UNRESOLVED.
Gate: two check_state --full runs failed in the placement check on COMPILE FAILED vehicle_m2a..vehicle_p2j (another agent's files/headers), not this part.
Lab proposals: none
```records
class_run:
  file: tutorialDelegate.cpp
  retail_range: 0x54abe4-0x54ad10
  runs: 1
  written: 4
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/tutorialdele_2026-12-04.md
```
