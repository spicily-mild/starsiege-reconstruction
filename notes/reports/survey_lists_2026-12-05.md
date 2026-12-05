# Survey: GuiCompList and GuiFancyList (2026-12-05, 174th session)

Windows 0x4e83ac-0x4eac30 (GuiCompList, 21 rows, 9424 B) and 0x4f7950-0x4fa900 (GuiFancyList/ScrollList rows, 62 rows, 12116 B). Measured with try_func.py strict and -S; tu_report.py placed the whole simGuiFancyList.cpp.

## Summary

- GuiFancyList: the status table's `unstarted` is wrong for 48 of 62 rows. The whole file recon/simgui/code/simGuiFancyList.cpp holds a body for every function; 43 of its 50 publics are SAME-SHAPE now. 7 are open (below). The file is parked as a whole (tools/swaps.txt line 295, literals end mid-dword at 0x6d9fc6, vtables after the file data); no second_tier row.
- Open 7 (strict/-S): onMouseDown 0x4f830c 92.6/98.0; findColumnHit 0x4f8f0c 42.4/93.4; scrollSelectionVisible 0x4f90a4 90.6/99.3; onRender 0x4f91e0 67.5/93.7; renderColumn 0x4f953c 32.1/81.7; onRenderColumnHeader 0x4f9914 98.9/98.9 (strict equals lenient: a one-byte jump distance, not a register); GuiFancyScrollList resizeChildren 0x4fa0c4 70.5/91.2. About 4156 retail bytes.
- Tail 0x4fa788-0x4fa8c4 (Vector<Column> communals, sort, ten Responder thunks, 316 B): compiled into the object as COMDATs but not addressable by try_func.py; not measured.
- GuiCompList: allowedTypes 0x4e85f0 is exact (x1) and was never placed; buildComponentList and onRenderCell are drafts; 0x4e87c8, 0x4e8c84, 0x4e9b0c, the Vector instances and 12 tiny thunks are unwritten (7096 B).

## Functions

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x4e83ac | 524 | GuiCompList::buildComponentList | draft_diff | 87.7 | 92.3 | program/code/wa_complist_x2.cpp | stores of 4th/5th stack args swapped to reach 87.7; header request names (guiCompList_p.h) pending; wa/wb 2026 |
| 0x4e85f0 | 168 | GuiCompList::allowedTypes | draft_same_shape | 100 |  | program/code/wa_complist_x1.cpp | exact, preflight PASS (wa report), never placed in tools/swaps.txt as a part; guiCompList.cpp holds an older c |
| 0x4e87c8 | 1212 | GuiCompList::buildSkinList | unwritten |  |  |  | fresh; Component ctor inlined, 2952 B with 0x4e8c84; layout in guiCompList_p.h; no sibling twin found in recor |
| 0x4e8c84 | 1740 | GuiCompList::addCell | unwritten |  |  |  | fresh; cell record ctor inlined; reads findWeaponData record |
| 0x4e9374 | 1636 | GuiCompList::onRenderCell | draft_diff | 76.8 | 92.4 | program/code/wb_complist_x3.cpp | drawLine2d inline arg temps, endpoint build order, frame 0xe4; text/stock tail unchecked; one round only |
| 0x4e9b0c | 3820 | GuiCompList::GuiCellList vfunc 68 (skins\%s) | unwritten |  |  |  | fresh, largest hole (3820 B), string-heavy; never reached by wa/wb |
| 0x4ea9f8 | 48 | Vector<Component*> dtor/ctor/resize | unwritten |  |  |  | template communals of the file tail, named only in guiCompList.cpp head comment; need Vector<T> group part |
| 0x4eaa28 | 28 | Vector<Component*> dtor/ctor/resize | unwritten |  |  |  | template communals of the file tail, named only in guiCompList.cpp head comment; need Vector<T> group part |
| 0x4eaa44 | 152 | Vector<Component*> dtor/ctor/resize | unwritten |  |  |  | template communals of the file tail, named only in guiCompList.cpp head comment; need Vector<T> group part |
| 0x4eaadc | 8 | inline virtual cellSize.x/.y (slots 47/48) | unwritten |  |  |  | inline; comment only |
| 0x4eaae4 | 8 | inline virtual cellSize.x/.y (slots 47/48) | unwritten |  |  |  | inline; comment only |
| 0x4eaaec | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eaaf4 | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eaafc | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab04 | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab0c | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab14 | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab1c | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab24 | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab2c | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4eab34 | 8 | Responder thunk | unwritten |  |  |  | 8-byte thunk, file-end marker; comment only (shapeview drafts list the same addresses in comments) |
| 0x4f7950 | 240 | SimGui::GuiFancyList::onAdd | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7a40 | 32 | SimGui::GuiFancyList::onRemove | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7a60 | 228 | SimGui::GuiFancyList::saveColumns | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7b44 | 392 | SimGui::GuiFancyList::loadColumns | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7ccc | 56 | SimGui::GuiFancyList::findColumn | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7d04 | 88 | SimGui::GuiFancyList::setNumRows | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7d5c | 36 | SimGui::GuiFancyList::setSelectedRow | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7d80 | 96 | SimGui::GuiFancyList::setColumnWidth | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7de0 | 100 | SimGui::GuiFancyList::setColumnLimits | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7e44 | 356 | SimGui::GuiFancyList::fitColumns | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7fa8 | 80 | SimGui::GuiFancyList::onColumnSelect | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f7ff8 | 4 | SimGui::GuiFancyList::onCellSelect | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f801c | 64 | SimGui::GuiFancyList::getScrollArea | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f805c | 100 | SimGui::GuiFancyList::getColumnsRect | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f80c0 | 116 | SimGui::GuiFancyList::getRowsRect | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8134 | 472 | SimGui::GuiFancyList::onKeyDown | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f830c | 528 | SimGui::GuiFancyList::onMouseDown | draft_diff | 92.6 | 98.0 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f851c | 648 | SimGui::GuiFancyList::onMouseDragged | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f87a4 | 188 | SimGui::GuiFancyList::findDropColumn | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8860 | 420 | SimGui::GuiFancyList::onMouseUp | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8a04 | 200 | SimGui::GuiFancyList::calcResizeLimits | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8acc | 564 | SimGui::GuiFancyList::resizeFixedColumn | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8d00 | 348 | SimGui::GuiFancyList::resizeColumn | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8e5c | 176 | SimGui::GuiFancyList::getMouseCursorTag | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f8f0c | 408 | SimGui::GuiFancyList::findColumnHit | draft_diff | 42.4 | 93.4 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f90a4 | 200 | SimGui::GuiFancyList::scrollSelectionVisible | draft_diff | 90.6 | 99.3 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f916c | 116 | SimGui::GuiFancyList::getContentExtent | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f91e0 | 860 | SimGui::GuiFancyList::onRender | draft_diff | 67.5 | 93.7 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f953c | 892 | SimGui::GuiFancyList::renderColumn | draft_diff | 32.1 | 81.7 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f98b8 | 92 | SimGui::GuiFancyList::onRenderCell | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9914 | 776 | SimGui::GuiFancyList::onRenderColumnHeader | draft_diff | 98.9 | 98.9 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4f9c1c | 228 | SimGui::GuiFancyList::write | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9d00 | 192 | SimGui::GuiFancyList::read | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9dc0 | 136 | SimGui::GuiFancyList::inspectWrite | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9e48 | 152 | SimGui::GuiFancyList::inspectRead | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9ee0 | 116 | SimGui::GuiFancyScrollList::ctor | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4f9f54 | 284 | SimGui::GuiFancyScrollList::onAdd | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa070 | 84 | SimGui::GuiFancyScrollList::setList | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa0c4 | 492 | SimGui::GuiFancyScrollList::resizeChildren | draft_diff | 70.5 | 91.2 | simgui/code/simGuiFancyList.cpp | one of the 7 open in the parked whole file (blockers.csv simGuiFancyList.cpp row); registers/spills/temporarie |
| 0x4fa2b0 | 44 | SimGui::GuiFancyScrollList::setActive | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa2dc | 508 | SimGui::GuiFancyScrollList::onPreRender | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa4d8 | 164 | SimGui::GuiFancyScrollList::onRender | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa57c | 44 | SimGui::GuiFancyScrollList::resize | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa5a8 | 44 | SimGui::GuiFancyScrollList::editResized | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa5d4 | 228 | SimGui::GuiFancyScrollList::write | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa6b8 | 192 | SimGui::GuiFancyScrollList::read | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa778 | 8 | SimGui::GuiFancyScrollList::inspectWrite | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa780 | 8 | SimGui::GuiFancyScrollList::inspectRead | draft_same_shape | 100 |  | simgui/code/simGuiFancyList.cpp | exact in the parked whole file (tools/swaps.txt line 295: literals end mid-dword at 0x6d9fc6, vtables follow t |
| 0x4fa788 | 48 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa7b8 | 28 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa7d4 | 156 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa870 | 4 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa874 | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa87c | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa884 | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa88c | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa894 | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa89c | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa8a4 | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa8ac | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa8b4 | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |
| 0x4fa8bc | 8 |  | not_checked |  |  | simgui/code/simGuiFancyList.cpp | communal/thunk of the whole file (Vector<Column> member, sort, Responder thunk): compiled into the object as C |

## Next units

1. whole_only, 4156 B: the 7 open functions of simGuiFancyList.cpp. Three rounds already; blockers.csv: the 5.3 oracle shows none of the seven, so the source is wrong, not compiler state. Needs spelling rounds on findColumnHit, renderColumn, onRender first (largest strict gaps); the file counts only whole.
2. fresh_write, 3820 B: GuiCompList 0x4e9b0c (skins) ; plus 0x4e87c8 + 0x4e8c84 (2952 B). Nothing written; layout in guiCompList_p.h.
3. spelling_round, 2160 B: GuiCompList onRenderCell 0x4e9374 (76.8), buildComponentList 0x4e83ac (87.7, header param-name request first).
4. swap_ready, 168 B: allowedTypes 0x4e85f0 exact; place as a part (preflight PASS recorded).
5. header_first/toolchain, 228+316 B: Vector<Component*> instances 0x4ea9f8-0x4eaa44, inline virtuals and thunks; Vector<T> group part needed.

## Stale records

- tools/swaps.txt line 295 says 41 exact and lists onMouseUp and ScrollList onPreRender among the open: both are SAME-SHAPE now; the open list is the 7 above (matches blockers.csv).
- class_runs.csv FancyList row (43 of 50) agrees with the measurement.
- open_functions.py states for these ranges (unwritten/named) are wrong: the FancyList rows are drafts in a whole file; allowedTypes is exact.
- guiCompList.cpp holds an older allowedTypes (strict 62.4), the exact one is wa_complist_x1.cpp.

## Not covered

Communals/thunks 0x4fa788-0x4fa8bc; the .new.cpp variant of the FancyList file; Tribes/sibling twin searches for the unwritten CompList functions.
