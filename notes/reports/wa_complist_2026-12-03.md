# wa_complist 2026-12-03 (SimGui::GuiCompList, 0x4e83ac-0x4ead94)

Files: recon/program/code/wa_complist_x1.cpp (allowedTypes), wa_complist_x2.cpp (buildComponentList).

| addr | function (GUESS) | verdict |
|---|---|---|
| 0x4e85f0 | allowedTypes 0.3 | EXACT 100% (try_func.py strict), preflight PASS. Fix: the inline list718 accessor as a file-local free function taking `Vehicle *` (retail spills `this`), `i != slot`, and `PairB *m = ...; m->slot->mask` |
| 0x4e83ac | buildComponentList 0.3 | DIFF 87.7% (try_func.py strict), 92.3% (-S). m_fpuSetControlState(0xf7f) first (<m_base.h>). Left: retail's chain `sub 8;jb;sub 6;jb;je` for kind <8 / <14 / ==14 (mine cmp/jae twice; tried unsigned local, `k-8<6`, `j=k-8`), and addCell arg load order (retail `mov edx,[eax]; mov eax,ebx; mov edx,[edx]`) |

Not reached (open): 0x4e87c8 buildSkinList 2952 B, 0x4e9374 onRenderCell 1636 B, 0x4e9b0c.. 4144 B, 0x4e8c84 addCell.

Header request: guiCompList_p.h buildComponentList parameter names: retail stores the 4th stack arg at +0x2fc (mount) and the 5th at +0x2f4 (mountedId); declaration has them reversed (types int, MountInfo* kept).

Lab proposals: none

```records
header_request
  header: guiCompList_p.h
  change: buildComponentList parameter names: the 4th stack argument is stored at +0x2fc (mount), the 5th at +0x2f4 (mountedId); declared the other way round
  evidence: 0x4e83ac stores [ebp+8] at +0x2fc... see wa_complist_x2.cpp (stores swapped to reach 87.7%)
class_run
  file: guiCompList (range 0x4e83ac-0x4ead94)
  retail_range: 0x4e83ac-0x4ead94
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 1
  left: 0x4e87c8, 0x4e8c84, 0x4e9374, 0x4e9b0c-0x4eab3c
  report: recon/notes/reports/wa_complist_2026-12-03.md
```
