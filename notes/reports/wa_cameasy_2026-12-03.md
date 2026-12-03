# wa_cameasy 2026-12-03 (SimCameraEasy, 0x4088ec-0x40b74c; short run)
Parts written (preflight PASS, work/wa_cameasy): 
- recon/program/code/simCameraEasy_x1.cpp  40b41c  startMode4 (GUESS name 0.3) 100% (port/preflight strict; try_func). Fix: local copy `Point3F *qq = q` makes retail's allocation (q in edi, p spilled).
- recon/program/code/simCameraEasy_x2.cpp  40b570  groundZ (GUESS 0.3) 100%; Point2F temporary built in the call (`Point2F(pos->x,pos->y)`), not a named local.
- recon/program/code/simCameraEasy_x4.cpp  409860  onSimObjectTransformQuery 100%.
Exact, NOT swappable: simCameraEasy_x3.cpp 40a1cc onDeleteNotify 100% (try_func), literal "focusCamera(\"player\");" at 0x6b53b3 not dword aligned (preflight FAIL; `_DATA=6b53c2` form accepted by the placement pass but the line as given fails).
DIFF at stop rule: loadSae 0x4090f8 93.5% (try_func, variant D/E: alias to &sae); retail hoists lea esi,[ebx+0x3d4] and manager into ebp; 6 spellings tried.
Not worked: ctor 0x4089ac (1792 B), dtor 0x4090ac, processEvent 0x409220 (9.5 KB incl. tail), tickMode4 0x40a1f8 (796 B, draft 65%), 0x40a51c, 0x40a9c0, 0x40898c-region type data, 0x4088ec (160 B, no code calls: type data).
Lab proposals: none
```records
class_run
  file: recon/program/code/simCameraEasy.cpp
  retail_range: 0x4088ec-0x40b74c
  runs: 1
  written: 5
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 1
  left: 12
  report: recon/notes/reports/wa_cameasy_2026-12-03.md
```
