# csdelegate run 2026-11-27f (range 0x460b60-0x4616dc; the label Net::CSDelegate is wrong)

## Bounds (evidence)
- 0x460a4c-0x460bd0 is the tail of esCSDelegate.cpp (type-descriptor data inside the code, thunks, ~TaggedClass at 0x460ba8 which the ESCSDelegate block at 0x4609a8 points to). Not written.
- File A (guess name csDelegate.cpp, 0.3) 0x460bd0-0x4614e8: small inline accessor copies (0x460bd0-0x460cb?), measureCpuSpeed 0x460cc4 (+ __except handler 0x460d8a), flushSearchPath 0x460e10, CD-ROM test 0x460ea8, isVolumeOpen 0x460ed4, closeNetVolume 0x460fa8, static ctor 0x4610b8 (preference tables 9/4/7 entries of 36 B + netVolumes(5) at 0x71eef8), static dtor 0x461184, type-descriptor block 0x4611b4-0x4614e8.
- File B (csDelegate_p9.cpp) 0x4614e8-0x461748: SplineUpdateEvent file (inline getClass 0x4614e8, TaggedClass static ctor 0x4614f0 tag 0x473, dtor 0x461538, descriptors, communals create/dump/initFields, inline pack/unpack 0x4616dc/0x461714 = twin SplineUpdateEvent_g_4616dc.cpp).

## Functions
| addr | guess name | verdict |
| 0x460cc4 | measureCpuSpeed (0.2) | DIFF: registers match; local `speed` sits at [ebp-0x30] (retail -0xd8 below the table). Needs `#pragma option -x` (project uses -x-; __try is no keyword, `try`/`__except(1)` works with -x). Not swappable alone (data 0x6c4468 table, EH 0x6c4510) |
| 0x460e10 | flushSearchPath (verified name) | EXACT |
| 0x460ea8 | notOnCdRom (0.3), static, inlined into its file as separate fn | EXACT (inside p2) |
| 0x460ed4 | isVolumeOpen (name from missionBrief_p.h, 0.1) | EXACT |
| 0x460fa8 | closeNetVolume (0.1) | EXACT, returns bool (missionBrief_p.h declares void: request) |
| 0x4610b8/0x461184/0x4611b4 | static init/exit/descriptors | NOT WORKED |
| 0x460bd0-0x460cb8 | inline accessor copies | NOT WORKED (class unknown) |
| 0x4614e8..0x461548 | getClass+ctor+dtor (B) | EXACT (port_file) |

## Gate
Not proven. First gate run: csDelegate_p9 with inline pack/unpack made its text reach 0x461748 and overlap the twin 4616dc ("SWAP FAILED SplineUpdateEvent_g_4616dc.obj"). Fix prepared but not applied (guard hook blocked header writes while other agents' checks ran): in recon/include/csDelegate_p.h make pack/unpack declaration-only again (then p9 text is 0x4614e8-0x461548 as port_file showed), rerun the gate. csDelegate_p2 (3 EXACT) has no placeable data: its literals start at 0x6c4b64 but retail has "C:\" at 0x6c48d0 (static-init region) and the string pool after the preference-table strings; needs the whole file A (tables) to be swappable.

## Requests
- missionBrief_p.h: closeNetVolume returns bool (retail eax 0/1).
- esCSDelegate.cpp extern measureCpuSpeed: retail args are float*, UInt32*/int*, int*, bool* (my signature (float*,UInt32*,UInt32*,bool*)).

## Lab proposals
none

```records
class_run
  file: csDelegate.cpp
  retail_range: 0x460bd0-0x4616dc
  runs: 1
  written: 6
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 1
  left: static init/exit 0x4610b8/0x461184, type-descriptor block, inline accessor copies 0x460bd0-0x460cb8
  report: recon/notes/reports/csdelegate_2026-11-27f.md
```
