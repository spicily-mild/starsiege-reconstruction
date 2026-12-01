# gwtreeview run, 2026-12-01 (retail 1.000, 0x4a95e4-0x4a99b4)

## Bounds and evidence
The brief's 4 "functions" are 2 functions and 2 type-descriptor blocks (code segment data): 0x4a95e4-0x4a96dc (248 B, descriptors incl. GWTreeView),
0x4a9724-0x4a9978 (596 B, descriptors GWTreeList, Vector<Resource<GFXBitmap>>, ...: the tail of the previous TU). Real code:
- 0x4a96dc (72 B): GWTreeView deleting dtor, vtable 0x6eb6c4 slot 0: ~Vector at +0x264 (0x4e7e94, flag 2), ~GWWindow of the GWTreeList member at +0x12c
  (called directly, no vptr store), ~GWWindow base, delete (0x448508). Layout from tribes GWTreeView.h: GWTreeList 304 B at +300, hDragItem +604,
  state +608, Vector<Resource<GFXBitmap>> +612, size 628 (matches retail).
- 0x4a9978 (44 B): GWTreeList deleting dtor, vtable 0x6c9028 slot 0 (vptr store, ~GWWindow, delete).
- 0x4a99a4 (16 B): GWWindow::update (inline in gwBase.h: UpdateWindow(hWnd at +0x108)), vtable-emitted inline of the GWTreeList TU.
Both dtors are out-of-line copies of header inlines in a mission-editor-side TU; the window-lib file (0x56afec) does not own them. Likely TU:
[~GWTreeList 0x4a9978, GWWindow::update 0x4a99a4], ends at 0x4a99b4 (helper set of the next file). ~GWTreeView at 0x4a96dc belongs to the TU
whose descriptor block precedes it (0x4a95e4); its file is not decided.

## Functions
| addr | name | conf | verdict | first difference |
| 0x4a9978 | GWTreeList::~GWTreeList (out-of-line) | verified (RTTI vtable) | EXACT (funcdiff: identical after normalisation, 43 B; port_file `_TEXT x10`: ten identical twins, so placed by hand) | none |
| 0x4a96dc | GWTreeView::~GWTreeView | verified | DIFF 80% (funcdiff), 92% -S, 72 B vs 70 B | retail has no vptr store at entry, keeps &treeList in esi and the flag in edi; mine stores the vtable ptr and uses esi for the flag |
| 0x4a99a4 | GWWindow::update | verified | NOT WRITTEN | inline of gwBase.h; no spelling found that emits it out of line (an inline virtual is not emitted with the vtable or by an explicit call) |

Tried for 0x4a96dc: out-of-line explicit dtor, `treeList.~GWTreeList()` in the body (98 B), inline-in-header, implicit (never emitted in the TU),
cpp_permuter (0 candidates, 3 rounds). Stop rule reached. Hypothesis: retail emits the implicit compiler-generated dtor (no vptr store) from a TU
that owns the GWTreeView vtable; a way to make Borland emit an implicit dtor out of line is not known.

## Files
recon/program/code/gwTreeView_p1.cpp (0x4a9978), recon/include/gwTreeView_p.h (copy of tribes GWTreeView.h plus `~GWTreeView();` and GWTreeList dtor out of line;
nothing else includes it), recon/program/tools_gwtreeview/ (variants). Gate: ALL CHECKS PASSED (work/gwtreeview/check_full.log). gwTreeView_p1 pulls no communals.

## Lab proposals
none

```records
start
  addr: 0x4a9978
  evidence: GWTreeList deleting dtor out-of-line, vtable 0x6c9028 slot 0, exact 43 B (guess-free: RTTI)
log
  session: gwtreeview 2026-12-01
  text: 0x4a95e4 and 0x4a9724 are type-descriptor blocks, not code; ~GWTreeList 0x4a9978 exact and swapped as gwTreeView_p1; ~GWTreeView 0x4a96dc 80% (no vptr store in retail); GWWindow::update 0x4a99a4 (16 B) is a header inline not reproducible
class_run
  file: gwTreeView
  retail_range: 0x4a96dc-0x4a99b4
  runs: 1
  written: 2
  exact_swapped: 1
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 1
  report: recon/notes/reports/gwtreeview_2026-12-01.md
```
