# teamdelegate (2026-12-05)
File recon/program/code/theTeamDelegate.cpp + recon/include/theTeamDelegate_p.h, retail 0x54aa48-0x54abe4, data 0x6e6e3a. Whole file in one line.
Bounds: no constructor in the file (inline in persistent.cpp); starts at slot 32 right after TrainingDelegate's Responder thunk 0x54aa40, ends before TutorialDelegate::onMessage 0x54abe4.
Functions (names GUESSES 0.3): 0x54aa48 onMessage (switch 0x1ff1f/0x1ff20), 0x54aaa4 onAdd, 0x54aae4 onNewContentControl (teamPic*.bmp list, needs getResourceManager inline helper to match register use), 0x54ab8c showPicture. All 4 EXACT (port_file.py).
Gate: ALL CHECKS PASSED. Lab proposals: none.
```records
class_run
  file: recon/program/code/theTeamDelegate.cpp
  retail_range: 0x54aa48-0x54abe4
  runs: 1
  written: 4
  exact_swapped: 4
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/teamdelegate_2026-12-05.md
```
