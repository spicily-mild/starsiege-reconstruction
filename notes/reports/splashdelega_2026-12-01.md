# splashdelega 2026-12-01: SimGui::SplashDelegate, first part (retail 0x537ea8-0x5380ac)

Bounds: file starts at 0x537ea8 (joinDelegate.cpp ends with Responder thunk 0x537ea0, Vector<AddrEntry> triple before it); the part ends at 0x5380ac where simGui.cpp (swapped) starts. Data 0x6e3a7c-0x6e3b76 (250 B: two function-local static arrays of restoreSoundSystem, then .sae/.dtb/.dtf, then the literals); simGui.cpp's data starts at 0x6e3b76 (mid-dword).

## Functions (all exact, port_file.py)
- 0x537ea8 SplashDelegate::loadDefaultPrefs (GUESS 0.3), 190 B: EXACT. Needs second parameter `int flag` (retail keeps ecx in edi and passes it whole to 0x460cc4; a `bool` param is spilled as a byte and gives 87.3% funcdiff).
- 0x537f68 onMessage (slot 32), 68 B: EXACT (`switch(msg){case 0x186ad: ...if (getTopDialog()) return 1; proceed(); return 1;}`).
- 0x537fb4 proceed (GUESS 0.2): EXACT. 0x537fe4 restoreSoundSystem (GUESS 0.3, reopens the sound manager per $pref::SoundSystem, same loop as OptionsDelegate::saveSoundSystem): EXACT.
- Extern 0x460cc4 declared as measureCpuSpeed(float*, int, int*, bool*) (esCSDelegate.cpp calls it under another signature; GUESS 0.2).

## Gate (check_state --full, run once): PLACEMENT CHECK FAILED
"SWAP FAILED simGui.obj: data at 0x6e3b74 overlaps or precedes splashDelegate.obj (data ends 0x6e3b78)": my data ends mid-dword at 0x6e3b76 where simGui.cpp's starts (HARNESS limit: two swapped parts cannot share a dword).
Also name_conflicts: UNRESOLVED-AFTER-SWAP 0x537ea8: defined as loadDefaultPrefs(float*,int,int*,bool*), simGui.cpp calls loadDefaultPrefs(float*,bool,int*,bool*).
Fix by the lead: either (a) merge simGui.cpp into this file as one part `splashDelegate.cpp 537ea8 6e3a7c` (code to 0x538444, data to 6e3d0c) and change simGui_p.h line 44 `bool flag` -> `int flag`, or (b) other cut. The swaps line is kept as unproven.

## Files
recon/include/splashDelegate_p.h (new), recon/program/code/splashDelegate.cpp, recon/program/tools_splashdelega/ (orig.txt, v1.txt).

## Lab proposals
none

```records
class_run
  file: recon/program/code/splashDelegate.cpp
  retail_range: 0x537ea8-0x5380ac
  runs: 1
  written: 4
  exact_swapped: 0
  exact_waiting: 4
  functional: 0
  diff: 0
  left: 0
  report: recon/notes/reports/splashdelega_2026-12-01.md
header_request
  header: recon/include/simGui_p.h
  change: line 44 loadDefaultPrefs second parameter bool -> int (and simGui.cpp's call passes 0)
  evidence: retail 0x537eb4 mov edi,ecx / 0x537ef6 mov edx,edi passes the register whole; a bool param is spilled as a byte (87.3% funcdiff.py)
```
