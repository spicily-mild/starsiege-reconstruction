# wb_droppod 2026-12-03 (DropPod, retail 0x4ad994-0x4ae774)
Starting point: drafts recon/program/code/wa_droppod_x1..x5.cpp (previous run, local re-declared classes, wrong symbol names, not swappable).
New private header recon/program/code/dropPod_p.h re-declares the whole DropPod class (retail evidence: fxRenderImage embedded at +0x94
to +0x124, 0x134 total) because fearPlugin_p.h (shared) has only padding and no onAdd/onRemove/advance; do not include both.
Functions (0xADDR | name | size | verdict):
- 0x4add4c | DropPod::onAdd | 520 | EXACT (try_func.py strict, 100%) [dropPod_x1.cpp]; spellings: dir.normalize(), BitSet32::set(0x10,true), lastTime = lastAnimTime = t, `manager == getManager(SERVER)`
- 0x4adf54 | DropPod::onRemove | 104 | EXACT (try_func.py) [dropPod_x1.cpp]; deletes image.translucentShape/nonTranslucentShape (TS::ShapeInstance, virtual delete) and clears their threads
- 0x4adfd4 | DropPod::advance (guess 0.3) | 432 | EXACT [dropPod_x2.cpp]
- 0x4ae1b4 | DropPod::onTrigger (guess 0.3; header name) | 308 | EXACT [dropPod_x3.cpp]
- 0x4ae6d8 | DropPod::loadShape (guess 0.3) | 154 | EXACT [dropPod_x4.cpp]
- 0x4ae2e8 | DropPod::getRenderImage (guess 0.3) | 1008 | DIFF 36.6% strict, 78.9% -S (try_func.py) [dropPod_x5.cpp, not swapped]: retail copies both m_dot operands to stack temps (frame 0x6c vs 0x58) and reloads rc->getCamera() for getFarDist; two rounds, stop rule
- 0x4ad994 ctor (768), 0x4adc94 dtor (128), 0x4add14 deleting dtor (56): not written (C30, vtable/TaggedClass data). 0x4adfbc, 0x4ae184, 0x4ae19c already swapped (fearPlugin_p4/p5).
Requests: header fearPlugin_p.h DropPod: replace padding by dropPod_p.h members (fxRenderImage image at +0x94 etc.), add onAdd/onRemove/advance/loadShape/getRenderImage(SimRenderQueryImage*).
Names (guesses 0.3): advance, loadShape, getRenderImage, onTrigger, image; dropPodDefaultDir 0x6c9400, dropPodSpeed 0x6c9410 (0.2).
extern data used: dropPodDefaultDir, dropPodSpeed, softwareTranslucency (existing 0x715ea8).
Lab proposals: none
```records
class_run
  file: recon/program/code/dropPod_x1..x5.cpp
  retail_range: 0x4ad994-0x4ae774
  runs: 1
  written: 6
  exact_swapped: 5
  exact_waiting: 0
  functional: 0
  diff: 1
  left: ctor, dtor, deleting dtor
  report: recon/notes/reports/wb_droppod_2026-12-03.md
```
