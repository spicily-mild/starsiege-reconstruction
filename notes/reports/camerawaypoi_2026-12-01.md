# camerawaypoi 2026-12-01: PosCode functions, retail 0x49045c-0x490904

Bounds: 0x490378-0x49045c is the SimCameraSpline Vector<CamSegment> triple (not mine); 0x490904 starts helperSet_490904 (swapped). The five functions
in my range are not camera code: they are the position coder `PosCode` (recon/include/posCode_p.h, guessed name 0.2; used by Vehicle, Projectile, ESBeam).
File: recon/program/code/simCameraWaypoint2.cpp, header recon/include/simCameraWaypoint2_p.h (thin). Helper script recon/program/tools_camerawaypoi/t.sh.

| addr | function (guess) | size | funcdiff.py similarity | state |
|---|---|---|---|---|
| 0x490884 | PosCode::PosCode | 37 | 51.4% | DIFF: retail zeroes terrain, +0,+4,+8 via ecx, then decoded via edx=&decoded (lea first); mine xor/edx alternate |
| 0x4908ac | terrainHeight (PosCode member, 0.3) | 82 | 49.1% | DIFF: retail keeps this/pos/terrain in ebx/esi/edi, copies the Point2F twice with the arg setup interleaved |
| 0x49045c | PosCode::sub_49045c | 264 | 57.1% | DIFF: retail materialises each == as sete/and/test (inline int compare helper in the file, close), this->ebx and zoneChanged->edi first |
| 0x490564 | PosCode::sub_490564 | 184 | 100.0% | EXACT bytes (port_file reports UNPLACED because the file is not in the swaps list) |
| 0x49061c | PosCode::sub_49061c | 616 | 73.8% | DIFF: retail has two int locals v,w at [esp],[esp+4] and reads the old value once into a register |

Only 0x490564 is exact; a part must be contiguous, so nothing is swappable (swaps_lines empty). An exact-run split: 0x490564-0x49061c alone (184 B) could
be a partial file once the stand-in needs (PosCodeH, Int3) are not in the same object: it needs no helper, so it could be cut as its own part.
Compiler notes: a static/inline helper that returns through a PosCode member needs a member declaration (header request); file-local `Int3`
(three ints, inline operator== built from an inline int compare) reproduces the sete/and/test shape.
Header requests: posCode_p.h: lastSent as three ints (retail copies ints), add `float terrainHeight(const Point3F *pos); // 0x4908ac`.
Lab proposals: none.

```records
class_run
  file: recon/program/code/simCameraWaypoint2.cpp
  retail_range: 0x49045c-0x490904
  runs: 1
  written: 5
  exact_swapped: 0
  exact_waiting: 1
  functional: 0
  diff: 4
  left: 0
  report: recon/notes/reports/camerawaypoi_2026-12-01.md
header_request
  header: recon/include/posCode_p.h
  change: lastSent as three ints (Int3); add float terrainHeight(const Point3F *pos) member (0x4908ac)
  evidence: retail 0x49045c copies a local int triple into +0..+8 and compares them with ints; 0x4908ac takes PosCode this (terrain +0x18)
```
