# mainmenudele run 2026-11-27e: SimGui::MainMenuDelegate (retail 0x53a82c-0x53b974)

## Bounds and evidence
The brief's range is TWO 1999 files. File 1 = 0x53a82c-0x53b32c (MainMenuDelegate members, no ctor/vtable here; data 0x6e4acc..0x6e4e00: 3-int tab array,
".dtb .dtf .sae", literals). File 2 = 0x53b32c-0x53b974 (PlayDelegate: ctor 0x53b32c, own ".sae .dtb .dtf" at 0x6e4e08 in another order = another TU, statics
0x6e4e00/04, vtable 0x6e4fa4, Responder table 0x6e5034, last thunk 0x53b96c). File 2 NOT WORKED (budget; functions 0x53b370-0x53b8fc and the vfunc_29 at 0x53b8fc).
File 1 tail 0x53b238-0x53b32c holds six small out-of-line inline-function bodies (new function starts 0x53b238 float getter, 0x53b24c(?),
0x53b258, 0x53b268, 0x53b290(?), 0x53b2d4, 0x53b2f0: header inlines with float constants in code); not written.

## Functions (guess names 0.3 unless noted; file mainMenuDelegate.cpp, parts p1-p3)
| addr | name | verdict |
| 0x53a82c | onMessage (slot 32) | EXACT (p1) |
| 0x53aa24 | selectTab (tab array 0x6e4acc) | EXACT (p1) |
| 0x53aac8 | onAdd (default RecPlayTimeOut 287.0f) | EXACT (p1) |
| 0x53abc8 | preRender (slot 23) | DIFF 98.6%: frame -0x20 vs -0x1c; retail does `getCurrentTime()` into a stack temp then `fsubr` (t - lastTime), ours keeps t in a named float and uses a second slot. Tried: !=, ==, direct compare, 8 spellings of the elapsed expression (stop rule). Written in mainMenuDelegate.cpp only |
| 0x53ad88 | onNewContentControl (slot 29) | EXACT (p2) |
| 0x53afb4 | loadInputConfig (inline ctor of GuiComboTextList, KeyMaps\*.cs scan) | NOT WORKED (needs guiCombo_p.h and the inlined ctor; vtable 0x6d6a5c is the combo file's) |
| 0x53b13c | onSimMessageEvent | EXACT (p3) |
| 0x53b154 | onSimTimeEvent (type 0x400 = SimTimeEventType) | EXACT (p3) |
| 0x53b188 | processEvent | EXACT (p3, copied from twin) |
| 0x53b1a8 | beginLaunch(BitSet32 mode): CD check with struct CDInfo cdInfo | EXACT (p3) |

Compiler notes: a 4-byte class by value (BitSet32) is passed on the stack as `add esp,-4 / mov [esp],imm` with eax=this and edx/ecx untouched (this is how retail
shows a one-register-arg method whose 2nd arg is on the stack); `Point2I` temporaries from an inline getCursorPos give the [esp]/[esp+4] stores of onAdd.
Case-body order of the switch in onMessage is source order (0x1fee4, 0x186c1, 0x1fc3a, 0x1fcea, 0x1fcec, 0x1fd0f, 0x1d4c1).
Real names found: 0x460e10 flushSearchPath, 0x509350 hudSetMode, 0x55aa48 getRedbookObj, 0x5a4b20 Redbook::close, 0x71d394.. struct CDInfo cdInfo,
0x6f4bc4 Redbook::desiredVolume (default CDAudioVolume = 1 - desiredVolume).
Files that include netStats_p.h / console.h: none emit pinned communals that I saw; the lead should check.

## Twin
Drop `recon/twins/int/code/MainMenuDelegate_g_53b188.cpp 53b188` from tools/swaps.txt (processEvent is in p3; my work swaps list has it removed).

## Pending cleanup (header edit was blocked by the check lock)
recon/include/mainMenuDelegate_p.h still holds first-draft stand-in names (setMusicList, setMenuMode, getRedbook, stopRedbook, gMenuMode/gMenuMask/gMenuBusy,
gCDVolumeBias, gConsoleHooked); the .cpp files declare the real names themselves and include netStats_p.h. Nothing in a swapped part depends on the stale
declarations (unused externs emit nothing). Remove them when the header can be edited.

## Lab proposals
none

```records
class_run
  file: mainMenuDelegate.cpp
  retail_range: 0x53a82c-0x53b32c
  runs: mainmenudele 2026-11-27e
  written: 9
  exact_swapped: 8 functions in 3 parts
  exact_waiting: 0
  functional: 0
  diff: 1
  left: loadInputConfig 0x53afb4 not written; preRender DIFF; six inline bodies 0x53b238-0x53b32c; file 2 (PlayDelegate 0x53b32c-0x53b974) not worked
  report: recon/notes/reports/mainmenudele_2026-11-27e.md
```
