# hercplugin run 2026-11-30 (HercPlugin, retail 0x4a4e6c-0x4a99b4)

## Bounds and evidence
- File starts at HercPlugin::init 0x4a4e6c (data 0x6c7d80, command names 0x6c7d80-0x6c804d; consoleCallback strings from 0x6c804e, mid-dword).
- Code ends at 0x4a8fb4: consoleCallback ends 0x4a8eb0, helper 0x4a8eb0 (428 B) + its float 0x4a8fb0. 0x4a905c and 0x4a9160 are NOT code
  (disassembly is type-descriptor data: "MissionEditor::SelectionSet" strings); the brief's "unstarted functions" there are RTTI blocks.
  0x4a93f8 (RenderImage dtor), 0x4a9414 (GWEditBox dtor), 0x4a943c (SelectionSet slot 7), 0x4a95e4.. 0x4a9978 are other TUs' code
  (MissionEditor / GW): not HercPlugin's. Not written (they are not this class).

## Functions
| addr | name | conf | verdict |
|---|---|---|---|
| 0x4a4e6c | HercPlugin::init | verified (RTTI vtable) | EXACT (part p1) |
| 0x4a5264 | HercPlugin::endFrame | verified | EXACT (p1) |
| 0x4a8eb0 | postCameraEasyEvent (static helper, guess 0.3) | guess | EXACT (p2) |
| 0x4a5268 | HercPlugin::consoleCallback 15432 B | verified | NOT WORKED (size; 47 cases, ids = init's ids) |
| 0x4a93f8-0x4a99a4 | MissionEditor/GW functions | - | not this class, not written |

## Notes
- p2: the helper adds obj1/obj2 of a SimCameraEasyEvent to the squad list of manager object 0x289 (range 30.0f), copies the event, time =
  now+0.25f, address 0x273, posts. Matched first try with `*ev = src`. Local Object289 stand-in as in PlayerManager.cpp.
- Header recon/include/hercPlugin_p.h is new (private). esMain.cpp/netStats.cpp keep their own 0xa4 stand-ins.
- consoleCallback continuation: cases call 0x4a8eb0 at 0x4a79e4, 0x4a7bb7, 0x4a7d72, 0x4a7f1b, 0x4a7f71 (the camera commands). It
  needs a fresh agent; work case by case from the Ghidra text in work/briefs/HercPlugin.md (line 330 on).
- Gate: ALL CHECKS PASSED (1066 files).

## Lab proposals
none

```records
class_run
  file: hercPlugin
  retail_range: 0x4a4e6c-0x4a8fb4
  runs: 1
  written: 3
  exact_swapped: 3
  exact_waiting: 0
  functional: 0
  diff: 0
  left: 1
  report: recon/notes/reports/hercplugin_2026-11-30.md
```
