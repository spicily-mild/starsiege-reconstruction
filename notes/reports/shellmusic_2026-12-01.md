# shellmusic class run, 2026-12-01 (CDAudio + ShellMusic, one 1999 file)

Files written: recon/program/code/cdAudio.cpp, recon/include/cdAudio_p.h (nothing else edited).

## Bounds and evidence
File = 0x55a65c-0x55b1fc (22 functions in port_file.py's count, whole file: `WHOLE cdAudio _TEXT 55a65c _DATA 6e9008`, code and data exact).
Start: CDAudio::Redbook constructor, first user of vtable 0x6e9170, right after ssircClient.cpp's type descriptors. End: base.cpp (0x55b1fc, swapped)
follows; 0x55b194-0x55b1fc are the communal Persistent::TaggedClass<ShellMusic> members the static `t` pulls in. CDAudioCommandEvent is NOT in this file
(PlayerManager_e7.h / PlayerManager files own it). Data 0x6e9008-0x6e9174; ".sae" ".dtb" ".dtf" literals needed grdBlock.h, grdFile.h (C38).

## Functions (guessed names 0.2-0.4; every one EXACT by port_file.py)
0x55a65c CDAudio::CDAudio; 0x55a69c playTracks(int, const UInt32*) (command 0; 0.3); 0x55a79c onPlayStopped (slot 28, vtable evidence); 0x55a7bc clearPlaylist (command 3);
0x55a7d4 stopFaded (command 2); 0x55a808 stop (slot 25); 0x55a83c beginFadeOut; 0x55a8d0 stopNow; 0x55a8f0 isFadingOut; 0x55a8f8 playNext;
0x55a930 processEvent (slot 8: 0x401 fade step, 0x428 = SimMIXNotifyEventType); 0x55aa48 getRedbookObj (returns CDAudio*, the first object of the Redbook set 0x2f = SimRedbookSetId,
via SimSet + dynamic_cast<CDAudio*>(*begin())); 0x55aacc CDAudio::focusChanged (saves/restores playlist on GWMain::foreground change; statics savedIndex 0x6e9008, savedPlaylist 0x74ef54);
0x55abbc ShellMusic getClass; 0x55abc4 ShellMusic ctor; 0x55abe4 onAdd (sets the instance 0x6e9010); 0x55ac00 startShellMusic; 0x55ac80 stopShellMusic; 0x55acd4 applyMusicSetting;
0x55ad1c updateShellMusicVolume(float); 0x55ad70 shellMusicDuck(bool); 0x55ae28 ShellMusic::processEvent (slot 8, fade steps 0.9x+1.5 / 0.6x); static init 0x55b03c, destructor 0x55b084,
deleting dtor 0x55b100, TaggedClass communals 0x55b194/0x55b1b0/0x55b1cc/0x55b1d4 generated.
Layout (retail evidence, in the header comment): CDAudio 0x88: Vector<UInt32> playlist +0x6c, int nextIndex +0x7c, bool fading +0x80, int stopped +0x84; id 0x28a stored in the constructor.
ShellMusic 0x54: SFX_HANDLE handle +0x4c, int fade +0x50 (0 / 1 out / 2 in); TaggedClass tag 'SHMC'.
Compiler notes: play->playNext must call play(track) virtually, so the member cannot be named `play` (name hiding); `playlist.clear()` not setSize(0); isPlaying() inline
for the sete/and/test shape; `float vol = getVolume(); vol = 0.05f + vol;`; shellMusicDuck `int mode = 2; if (!on) mode--;` (not the ternary); in ShellMusic::processEvent the
`return false` shared exit comes from `break` out of the switch, `return true` once at the end of the fade block.

## Gate
`tools/check_state --full` (SS_WORK=work/shellmusic): INTEGRATION FAILED because of ONE caller: relink_triage "unresolved externals from netStats_p3" =
UNRESOLVED-AFTER-SWAP 0x55ac80: defined as @stopShellMusic$qqrv (cdAudio), called as @shutdownA$qqrv by netStats_p3 (extern void shutdownA(), declared in esMain.cpp / netStats_p3.cpp).
Fix (outside my files): the callers of 0x55ac80 use `stopShellMusic` (mainMenuDelegate_p.h etc.); netStats_p3 (and esMain.cpp's `shutdownA` declaration) must say stopShellMusic.
With that line fixed nothing else fails from this part (name_conflicts: only that one UNRESOLVED-AFTER-SWAP; the p_scane/p_rastdc data lines of relink_triage are not mine).
work/shellmusic/swaps.txt holds the line below although the gate fails for the reason above.

## Requests for the lead (callers still using stand-ins; not edited)
- PlayerManager_p.h:166 and PlayerManager_wpmp.cpp:166 stand-in `class CDAudio : public SimObject` must go: include cdAudio_p.h instead (class CDAudio : public Redbook, 136 B).
  Callers: PlayerManager.cpp:1432 `cd->play(ev->count, ev->ids)` -> `cd->playTracks(ev->count, (const UInt32 *)ev->ids)` (command 0); `cd->stop()` stays; `fn55a7d4()` -> `stopFaded()`; `fn55a7bc()` -> `clearPlaylist()`.
  `fn55ac80()` (PlayerManager.cpp:1005, extern in PlayerManager_wpmp.cpp:65, PlayerManager_p.h:61) -> stopShellMusic().
- netStats_p3.cpp / esMain.cpp: `shutdownA` (0x55ac80) -> stopShellMusic. esMain.cpp's `FocusObj::focusChanged` + `getFocusObj` (0x55aacc, 0x55aa48) -> CDAudio::focusChanged(), getRedbookObj().
- guiSlider*.cpp / mainMenuDelegate_p.h / guiButton_p.h / guiCanvas_p.h declare 0x55aa48 as `Redbook *getRedbookObj()` / `getRedbook()`: same mangled name for getRedbookObj; getRedbook must be renamed getRedbookObj.
  mainMenuDelegate_p.h `gConsoleHooked` (0x75796c) is GWMain::foreground (gwMain.h static); fearGuiSmacker already uses that name (name_conflicts TWO-NAMES).
- Redbook (redbook.h Tribes copy): `Redbook::device_id` +0x4c is what getRedbookObj's old version read; no header change needed any more.

## Lab proposals
none

```swaps
recon/program/code/cdAudio.cpp 55a65c 6e9008
```

```records
class_run
  file: cdAudio.cpp (CDAudio + ShellMusic)
  retail_range: 0x55a65c-0x55b1fc
  runs: shellmusic 2026-12-01
  written: 22
  exact_swapped: 22 (whole file, gate waits on the netStats_p3 caller name shutdownA)
  exact_waiting: 0
  functional: 0
  diff: 0
  left: none
  report: recon/notes/reports/shellmusic_2026-12-01.md
start
  addr: 0x55a65c
  evidence: CDAudio::Redbook ctor, first user of vtable 0x6e9170, after ssircClient type descriptors; CDAudio::CDAudio
log
  session: shellmusic 2026-12-01
  text: cdAudio.cpp whole file exact (22 functions, 0x55a65c-0x55b1fc); guessed names 0.2-0.4 (playTracks, clearPlaylist, stopFaded, beginFadeOut, stopNow, isFadingOut, playNext, focusChanged, getRedbookObj returns CDAudio*, ShellMusic members handle/fade); relink blocked only by netStats_p3 calling 0x55ac80 as shutdownA
header_request
  header: PlayerManager_p.h
  change: remove stand-in class CDAudio (line 166) and fn55ac80 (line 61); include cdAudio_p.h; callers use playTracks, stopFaded, clearPlaylist, stopShellMusic
  evidence: retail RTTI CDAudio 136 B base Redbook; cdAudio.cpp exact at 0x55a65c-0x55b1fc
```
