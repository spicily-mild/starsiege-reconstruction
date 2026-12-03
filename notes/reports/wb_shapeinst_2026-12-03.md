# wb_shapeinst 2026-12-03 (ESShapeInstance, 0x4bc000-0x4bd5bc)
0x4bc248 | wildMatch (guess 0.5) | 157 | EXACT (try_func strict, 100%); new part esShapeInstance_x2.cpp, PREFLIGHT PASS. Fix: `return a || (b && c)` / `return x && y` forms instead of if-return-true (retail xor/jmp/mov eax,1).
0x4bc574 | getSkinName | 213 | EXACT (try_func strict 100%); part esShapeInstance_x3.cpp, PREFLIGHT PASS. Fix: `n` first, then shapeMats, and a local `const char *src = baseMats[i].fParams.fMapFile; strcpy(out, src);`.
0x4bc158 | setSkin | 240 | DIFF 62.4% (try_func). Retail this=esi, skinMats ptr ebx, i ebx, ptr edi; ours this=ebx. TSMaterialList *sm local = 75.3% but 220 B. Permuter would not run (symbol not found, file outside recon). Stop rule.
0x4bc330 | loadSkin | 577 | DIFF 76.9% (try_func; variant recon/program/tools_wb_shapeinst/l2.txt: i declared outside both loops). Remaining: retail keeps ro in a stack slot [esp+0x10] and pushes the return value across the dtor; and retail reads GFXBitmap::attribute at +0x34, our g_bitmap.h gives +0x30 (layout difference, C9: GFXBitmap in retail 1.000 has 4 more bytes before attribute, probably in cacheInfo).
0x4bc64c | getSkinNameBase | 176 | DIFF 81.2%, stop rule (src local, ptr-m, while loop: no change; retail i=ebx, m=esi, out hoisted add esi,0x1c).
0x4bc6fc | hasSkinTexture | 134 | DIFF 96.4% (strict and -S; variant h1.txt). Retail does `lea eax,[esi+0x108]` before `mov edx,ebx` and spills i later. Stop rule.
0x4bcae8 | resetObjectAnim | 194 | DIFF 76.3% (try_func, file cut before dumpShape; r1t.txt): `dynamic_cast<>(ni->fObjectList[0])` directly (no ref local) fixes the cast sequence; remaining register allocation (retail ni=edi, temp/obj=ebx).
0x4bcbac | dumpShape | 624 | NOT WORKED. 0x4bd0d0 / 0x4bd2a4 untouched (drafts in esShapeInstance2.cpp at stop rule per PREV).
Requests: swaps lines below; header request: GFXBitmap::attribute is at +0x34 in retail (loadSkin 0x4bc4df reads [bm+0x34]); recon g_bitmap.h gives +0x30.
Also: esShapeInstance.cpp wildMatch/getSkinName may be replaced by x2/x3 text. wildMatch return type stays bool.
Lab proposals: none
```swaps
recon/program/code/esShapeInstance_x2.cpp 4bc248
recon/program/code/esShapeInstance_x3.cpp 4bc574
```
```records
class_run
  file: esShapeInstance_x2.cpp
  retail_range: 0x4bc248-0x4bc2e5
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 2
  functional: 0
  diff: 5
  left: 1
  report: recon/notes/reports/wb_shapeinst_2026-12-03.md
header_request
  header: g_bitmap.h
  change: GFXBitmap attribute at +0x34 in retail, recon gives +0x30
  evidence: loadSkin 0x4bc4df reads dword [bitmap+0x34] compared with -1 and sets 8
```
