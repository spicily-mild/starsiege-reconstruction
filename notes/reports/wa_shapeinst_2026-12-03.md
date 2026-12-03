# wa_shapeinst 2026-12-03 (ESShapeInstance, 0x4bc000-0x4bd5bc)
- useAltMats 0x4bc784 (64 B): EXACT as new part recon/program/code/esShapeInstance_x1.cpp (early-return spelling `if (!force && &skinMats == fpMaterialList) return;` fixes the draft's register swap). swap_preflight PASS. Swaps line: `recon/program/code/esShapeInstance_x1.cpp 4bc784`. Draft esShapeInstance.cpp useAltMats may be replaced by it.
- getSkinNameBase 0x4bc64c: two spellings (const char* f; TSMaterial* m): 81.2% strict, 95.7% -S; retail hoists `add esi,0x1c` before the strcpy push. Stop rule.
- hasSkinTexture 0x4bc6fc: no-ref spelling worse (58.1% vs 64.3%); retail keeps n in edi, ours spills to stack. Stop rule not reached (1 round).
- 0x4bd0d0 / 0x4bd2a4: already drafts at stop rule in esShapeInstance2.cpp; not touched. Other drafts in esShapeInstance.cpp (setSkin, wildMatch, loadSkin, getSkinName, resetObjectAnim, dumpShape) NOT WORKED.
Lab proposals: none
```records
class_run
  file: esShapeInstance_x1.cpp
  retail_range: 0x4bc784-0x4bc7c4
  runs: 1
  written: 1
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 2
  left: 12
  report: recon/notes/reports/wa_shapeinst_2026-12-03.md
```
