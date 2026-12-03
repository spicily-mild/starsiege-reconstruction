# wa_hudbutton 2026-12-03 (SimGui::HudButton + HudForceExitButton, 0x50a548-0x50ad94)
- 0x50a57c HudButton::onMouseEnter (56 B, click sound, twin of GuiSlider::onMouseEnter): 100% (port_file/try_func strict), PASS preflight. recon/simgui/code/simGuiHudButton_x1.cpp. Class is a minimal non-virtual view over ActiveCtrl (no HudButton header exists); names GUESS 0.4.
- 0x50abe0 HudForceExitButton::onAction (12 B, exitToShell(byte +0x2e4)): 100% strict, PASS preflight. simGuiHudButton_x2.cpp (name GUESS 0.4).
- NOT WORKED: 0x50a5b4 onRender (1280 B, draws with surface vtable calls, large; no time); ctors 0x50a548, 0x50abbc (C30, vtables); 20 x 8 B type descriptors 0x50acf4-0x50ad94 (data, not code).
- Lab proposals: none
```records
log
  session: wa_hudbutton 2026-12-03
  text: HudButton::onMouseEnter 0x50a57c and HudForceExitButton::onAction 0x50abe0 exact in new parts simGuiHudButton_x1/x2 (minimal views); onRender 0x50a5b4 not worked
class_run
  file: simGuiHudButton
  retail_range: 0x50a548-0x50ad94
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 2
  functional: 0
  diff: 0
  left: 3
  report: recon/notes/reports/wa_hudbutton_2026-12-03.md
```
