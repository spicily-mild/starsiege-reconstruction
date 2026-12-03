# wa_recording 2026-12-03
Range 0x54d000-0x54dfc4 is no RecordingController code. recordingController.cpp (0x54c770-0x54c917, 4 functions) is already EXACT.
0x54c918 on is linker-merged communal helper code (DeltaTimer set, Vector-like helpers 0x54d16c/0x54d234/0x54d254/0x54d2a0, a SimCollisionInfo user 0x54d938)
called from other classes (see the header of recordingController.cpp). 0x54d354-0x54d448 is helperSet_54d354.cpp (swapped-state helper set). Nothing written.
Lab proposals: none
```records
not_run:
  range: 0x54d000-0x54dfc4
  name: SimGui::RecordingController tail
  why: not class code; communal helper functions of other files (recordingController.cpp header), owner files unknown; 0x54d354 already helperSet
```
