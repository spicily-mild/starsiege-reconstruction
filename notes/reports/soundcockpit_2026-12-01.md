# soundcockpit run, 2026-12-01 (SimSoundCockpit)
Bounds: file 0x54ee10-0x54f165 (one part, whole file), data 0x6e73b8-0x6e7470 (184 B). Start = constructor, first vtable user; helper set 0x54ed1c is its own swapped file. End: the communal TaggedClass<SimSoundCockpit> members (create 0x54f100, dump 0x54f11c, initPersistFields 0x54f138, deleting dtor 0x54f140) the static `t` pulls in; 0x54f168 is helperSet_54f168.
Files: recon/include/simSoundCockpit_p.h, recon/program/code/simSoundCockpit.cpp. Names GUESSES 0.2 (soundIndex +0x4c, soundParam +0x50, onFrameEnd 0x54ef0c); members are `long` (Inspect::read(long&) overload). Tag 0x105.
Functions (port_file.py, all 100%): ctor 54ee10, processEvent 54ee30, inspectRead 54ee44 (clamp `>= 32`), inspectWrite 54eeb4, onFrameEnd 54ef0c, getClass 54ef10, read 54ef18, write 54ef60, plus static init/dtor, descriptors, deleting dtor and communals (strict 8 of 8 + 853 B incl. communals). Needs grdBlock.h/grdFile.h/simAction.h before the header (C38 default literals).
Gate: ALL CHECKS PASSED. name_conflicts: 0 UNRESOLVED-AFTER-SWAP. Lab proposals: none.
```records
class_run
  file: recon/program/code/simSoundCockpit.cpp
  retail_range: 0x54ee10-0x54f165
  runs: 1
  written: 8
  exact_swapped: 8
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/soundcockpit_2026-12-01.md
```
