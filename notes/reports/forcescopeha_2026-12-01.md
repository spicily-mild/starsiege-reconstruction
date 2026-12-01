# forcescopeha 2026-12-01 (ForceScopeHandler, retail 0x40c6a0-0x40c84c)
Bounds: file = 0x40c6a0-0x40c84c, three functions, no data; ctor/vtable are in esMain.cpp's file (0x402004); 0x40c84c is the SimMessageEvent type descriptor and 0x40c8a4 its deleting dtor (inputConfig's communals), not written.
Files: recon/include/forceScopeHandler_p.h, recon/program/code/forceScopeHandler.cpp.
| addr | name | conf | verdict |
| 0x40c6a0 | ForceScopeHandler::processEvent | RTTI/vtable 8 | EXACT 100% (port_file.py) |
| 0x40c720 | ForceScopeHandler::onDeleteNotify | vtable 18 | EXACT (119 of 120 B: pad) |
| 0x40c798 | Object289::addSquadMember (name from PlayerManager_p.h, guess 0.3) | | EXACT |
Notes: processEvent needs the message hoisted into a local before the loop; erase is list.erase(&list[i]). Object289 is the same class as ForceScopeHandler: swapped callers (PlayerManager_p*, hercPlugin_p2) link Object289::addSquadMember, so the part derives Object289 from ForceScopeHandler to keep the symbol.
Gate: ALL CHECKS PASSED (one run). name_conflicts: 0 UNRESOLVED-AFTER-SWAP.
Request: rename Object289 to ForceScopeHandler in PlayerManager_p.h, hercPlugin_p2/p3 and PlayerManager_wpmp.cpp, then drop the Object289 subclass here (and make esMain/netStats include forceScopeHandler_p.h).
Lab proposals: none
```records
class_run
  file: recon/program/code/forceScopeHandler.cpp
  retail_range: 0x40c6a0-0x40c84c
  runs: 1
  written: 3
  exact_swapped: 3
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 0x40c84c type descriptor and 0x40c8a4 SimMessageEvent dtor belong to inputConfig communals
  report: recon/notes/reports/forcescopeha_2026-12-01.md
```
