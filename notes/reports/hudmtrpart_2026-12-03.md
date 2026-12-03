# hudmtrpart 2026-12-03
The gap in the HudMtrCtrl file was two runs (p1 ends 0x513b74, p2 0x513c14-0x513db0, p3 0x513e00), so two parts, cut from simGuiHudMtrCtrl.new.cpp (not edited).
PREFLIGHT PASS simGuiHudMtrCtrl_p7.cpp 513b74 (slots 69, 70; 2/2 exact, 158 B)
PREFLIGHT PASS simGuiHudMtrCtrl_p8.cpp 513db0 (playSound, slot 65; 2/2 exact, 79 B)
No check_state run (time box). Swaps lines:
```
recon/program/code/simGuiHudMtrCtrl_p7.cpp 513b74
recon/program/code/simGuiHudMtrCtrl_p8.cpp 513db0
```
Note: preflight "not checked" for externals in hudManager_p1, soundFX, simGuiHudBase_p4 (objects missing in my work folder).
```records
log
  session: hudmtrpart
  text: HudMtrCtrl parts p7 (0x513b74) and p8 (0x513db0) cut from .new.cpp, preflight PASS, not integrated
```
