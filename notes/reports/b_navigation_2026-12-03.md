# b_navigation: navigation.cpp addNode 0x486210 (blocker of the 2.4 KB run)

Result: NOT exact. addNode 932 B -> 1070 B vs retail 1218 B; funcdiff similarity 47.8-54.2% (try_func.py, strict). Rounds: about 8 compiles.
Best state: recon/program/tools_b_navigation/nav_f_addNode.txt (54.2%) and nav_g_addNode.txt (53.2%, bestD/best order swapped). Whole file copy was edited, no recon source touched.

Found (retail evidence, all applied in nav_f; none of this is in the recon draft yet):
- Noise index is NOT (int)p.x: retail does `(int)((p.x + 24576.0f) * (1.0L/49152.0L) * 255.0f)` (consts 0x4866b4 = 24576.0, xword at 0x4866b8 = 1/49152, 0x4866c4 = 255.0), then +0x200 mod 0x100; the pair (nx, ny) goes through a Point2I temp (`Point2I np(nx_expr, ny_expr)`; noise[np.y*0x100+np.x]); noise scale is the long double 2.0L/255.0L (xword at 0x4866c8).
- bestD init is 999999.0f (0x497423f0), not 1000000.0f. Locals: bestD declared first, then best (retail best at -0x54, bestD at -0x50).
- getSurfaceInfo gets a copy: `getSurfaceInfo(Point2F(p.x, p.y), &surf)` (matches the retail double copy).
- SpecialPoint slot: `SpecialPoint *sp = &pv->last(); new (sp) SpecialPoint;` (placement result discarded; sp stays the esi pointer) with `Vector<SpecialPoint> *pv = &points;` after `int id = points.size();` -> matches retail 0x48639d-0x4863e8 (edi=size, esi=&points).
- Point2I temps for nearest/addLink args: `Point2I c1 = Point2I(x, y+1)` (temp + copy, as retail's local_5c.. pairs), plus `Point2I d0 = Point2I(cell.x, cell.y)` for addLink(8,..).
Still differs (first difference): the duplicate-check loop. Retail spills i to [ebp-0x18] and id to [ebp-0x14] (id read through memory), frame 0xf4 vs ours 0xb0-0xcc. Tried: Point2F *pp=&points[id].pos, declaring i/id outside, VectorPtr local, `if (nearEq..) return id`. None changed it. Next: locals -0x3c/-0x40 (new-result temp and ctor this) shift the np/best slots by 4 B; the loop spills; vector resize call is out of line in retail (0x487b10).
Compiler notes: placement `new (sp) T;` with the result discarded keeps sp in its own register; Vector::last() inline taking a cached &points in esi.
Lab proposals: none.

```records
blocker
  file: navigation.cpp (ctor..blockRect)
  exact_bytes_waiting: 2400
  blocker_addr: 0x486210
  blocker: addLink, addNode (0x486210, 1070 of 1218 B written), removeNode not exact; the ctor emits the whole-class vtable
  what_differs: addNode: noise index consts, bestD 999999, Point2F/Point2I temps found (54.2% try_func); still differs in the dup-check loop (i,id spilled to memory in retail) and 4 B slot shift
  rounds_spent: b_navigation 8 compiles
  source: recon/notes/reports/b_navigation_2026-12-03.md
```
