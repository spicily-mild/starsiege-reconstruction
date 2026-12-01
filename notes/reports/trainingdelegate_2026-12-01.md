# SimGui::TrainingDelegate class run, 2026-12-01
Files: recon/program/code/trainingDelegate.cpp (name GUESS 0.6), recon/include/trainingDelegate_p.h (private; helpers in recon/program/tools_trainingdelegate/).
Bounds: retail 0x54a408 (ctor, first vtable user) - 0x54aa48; data 0x6e6c50 (header literals .sae/.dtb/.dtf via the C38 includes) on; the Vector<TrainingMission*> triple and Responder thunk 0x54aa40 are emitted by the compiler (not separate functions in port_file).
Functions (8, all EXACT, port_file.py 100%): ctor 0x54a408; onNewContentControl (slot 29) 0x54a44c (guess name; Tribes Delegate virtual); onAdd 0x54a4b0; updatePlayButton 0x54a4ec (guess 0.4); showPicture 0x54a58c (0.4); startMission 0x54a628 (0.5); onMessage (slot 32) 0x54a744; fillList 0x54a7bc (0.4).
Layout: +0x58 Canvas*, +0x5c Vector<TrainingMission*> (0x6c total = RTTI). TrainingMission (0x34 B, script_fields) declared in the private header; 0x54a3bc is its ctor (Type7Obj, other file). persistent_p.h's TrainingDelegate (p58 int, no onMessage/onNewContentControl) is a different TU view; headers owner may unify it with trainingDelegate_p.h.
Compiler notes: fillList's `bool completed = A && B && stricmp(..)==0;` (ternary/if forms differ); the push_back arg must be a local `TrainingMission *mission` inside the loop (no register left -> spilled, matches retail's [esp+8]); onMessage is a switch with case order 0x1fbe0, 0x223bc, 0x186ad; startMission needs `int selected` before `missions[selected]`.
HEADER REQUEST (blocking): recon/include/SaveGame.h `struct DatRegistry` needs `void deleteAll();   // 0x551b5c` (datRegistry_p.h already has it; it also has lists[9], SaveGame.h lists[6]; the file indexes lists[7]). I tested with the line added (gate passed), then removed it again: without it trainingDelegate.cpp does not compile.
Gate (with that one line added): tools/check_state --full ALL CHECKS PASSED, 1089 swaps. name_conflicts: 0 UNRESOLVED-AFTER-SWAP.
Lab proposals: none.
```records
class_run
  file: recon/program/code/trainingDelegate.cpp
  retail_range: 0x54a408-0x54aa48
  runs: 1
  written: 8
  exact_swapped: 8
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/trainingdelegate_2026-12-01.md
header_request
  header: recon/include/SaveGame.h
  change: DatRegistry: add void deleteAll(); // 0x551b5c (and lists[9] as datRegistry_p.h)
  evidence: 0x54a7bc calls 0x551b5c = DatRegistry::deleteAll (datRegistry.cpp:52); TrainingDelegate::fillList does not compile without it
```
