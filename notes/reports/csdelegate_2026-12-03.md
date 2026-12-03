# Net::CSDelegate leftovers (2026-12-03, csdelegate agent)

Result: nothing authorable; no files written. No PASS lines.

Range 0x460a4c-0x460bd0 (9 functions, 388 B) is the tail of esCSDelegate.cpp (see csdelegate_2026-11-27f.md, escs_2026-11-22.md):
| addr | what | verdict |
|---|---|---|
| 0x460a4c | CSDelegate::processQuery, xor eax,eax; ret (4 B) | inline virtual (ESCSDelegate/CSDelegate vtable slot 9), no own TU; compiler-made inline |
| 0x460a50 | thunk this-0x4c -> CSDelegate::onConnection (DNet::Session secondary base) | compiler-made vtable thunk, emitted with the vtable in esCSDelegate.cpp; communal (C30) |
| 0x460a58 | same thunk -> onNotify | same |
| 0x460a60 | same thunk -> onReceive | same |
| 0x460a68, 0x460ae4 | type descriptor data in the code section | data, no function |
| 0x460ac8 | scalar-deleting dtor tail (test ebx; if flag&1 operator delete 0x448508) | implicit dtor, comes with owning class |
| 0x460b38 | StreamIO-like scalar dtor (calls 0x562220, delete) | implicit dtor |
| 0x460b60 | ~AbstractTaggedClass<ESCSDelegate> (112 B) | TaggedClass member, comes with esCSDelegate file |

netCSDelegate_p1/p2 (0x66be94.., 0x66cf14..) are already in tools/swaps.txt; the thunks sit in the esCSDelegate TU, not there.
Blocker: the whole esCSDelegate.cpp file (0x45c838-0x460b60) waits on communal pins (class_runs.csv ESCSDelegate row).
Tribes relative: tribes/darkstar/Sim/code/netCSDelegate.cpp (already used by p1/p2). Nothing new found.

## Lab proposals
none

```records
class_run
  file: netCSDelegate leftovers (tail of esCSDelegate.cpp)
  retail_range: 0x460a4c-0x460bd0
  runs: 1
  written: 0
  exact_swapped: 0
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 8 (3 vtable thunks, 3 implicit dtors/TaggedClass, 2 type-descriptor data blobs; processQuery 4 B inline)
  report: recon/notes/reports/csdelegate_2026-12-03.md
```
