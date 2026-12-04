# bf_hudmtr_b 2026-12-03 (161st run; HudMtrDamage::renderShape, HudMtrWeapDisplay::onRender)

0x521794 | SimGui::HudMtrDamage::renderShape | 5000 B | DIFF (try_func.py strict 99.4%; -S REGISTERS-ONLY -> functional). The brief's "0x521678, 5188 B" is the compiled size of the old draft (retail 0x521794, 5000 B; 0x521678 is onRemove).
  Was 52.9% (try_func.py strict) in simGuiHudDamage.cpp as written. Four forms closed the gap, now 5000 B / 1036 insns like retail:
  `RectF(-s, s, s, -s)` (4-float ctor, no Point2F temporaries), `RectI(0, 0, 64, 64)`, the projectionDistance() result not stored in a local
  (`mat.p.y = mat.p.y - (damageCam->projectionDistance(...) + radius * 1.3f)`), `Point3F lightpos; lightpos = mat.p;` (assignment, not init).
  Left: the getStatus pushes begin in eax in retail, in edx here (register order only). Tried: q.thread->getStatus, local order of the ints
  (3 variants), thread reassigned: none moved it (stop rule). Draft: recon/program/code/simGuiHudDamage_p1_vb1.cpp (not a part; DIFF, not swapped).
0x51fea8 | SimGui::HudMtrWeapDisplay::onRender (vtable slot 30, GUESS 0.3) | 3676 B | DIFF (try_func.py strict 48.0%; -S 83.8%; 975 insns vs 971). First draft: no earlier file held it.
  Draft: recon/program/code/simGuiHudWeapDisp_p1_vb1.cpp, structure complete (header row, weapon rows with group boxes / ammo text or charge bar,
  current-weapon frame, group cursor, status-part rows with capacitor/booster bar or tag text). Open: Resource<T> conversions spill `this`
  into locals in retail (3 pairs: res0, bmpA, bmpB; bmpB is loaded and unused, I added a dead local for it); retail's rect locals are
  each followed by a dead copy (assignment form `RectI r; r = RectI(...)` reproduces the count; the inner bar rect is the constructor form);
  stack slot order of the locals (frame 0x228 retail vs ours) and the `systems` local reload (`mov ecx,[ebp-8]; test ecx,ecx`) not reproduced.
  Variants tried: HudSystemInfo local vs WeaponArray cast, operator GFXFont*() spellings, copy-in-place vs assignment of the rects, if/else order of the ammo branch.

Stand-ins: reinterpret_cast of HudVehicle::systems to WeaponArray (Weapon.h; systems is the player's WeaponArray, retail calls getCurrentWeapon/getCurrentMode/
getGroup on it); disp[].bmpA read as Resource<GFXFont> (the shared header types it GFXBitmap; retail draws text with it: the font for not-ready weapons);
HudVehicleSys (offsets +0x3e4, +0x3fc, +0x5d4, CapacitorState +0xab0/+0xac0, BoosterState +0xad0) in recon/program/code/hudmtr_vb.h;
ComponentDefinition { int w[5]; } (w[1] = component kind) as DatPlugin_p.h. Guessed names: onRender override (0.3), HudVehicleSys (0.2).

Requests to the lead:
1. simGuiHud.h, class HudMtrWeapDisplay (after `virtual void onPreRender();`): add
   `virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x51fea8`
   (the draft includes a private copy of the header with this line: recon/program/code/simGuiHudWd_vb.h; it must switch to "simGuiHud.h" afterwards).
2. Nothing is swappable yet: both functions are DIFF. No swaps lines.

Files written: recon/program/code/simGuiHudWeapDisp_p1_vb1.cpp, simGuiHudDamage_p1_vb1.cpp, simGuiHudWd_vb.h, hudmtr_vb.h; work/bf_hudmtr_b/code/ (variants).
Lab proposals: none.

```records
class_run
  file: simGuiHudWeapDisp.cpp / simGuiHudDamage.cpp
  retail_range: 0x51fea8-0x520d04, 0x521794-0x522b1c
  runs: 1
  written: 2
  exact_swapped: 0
  exact_waiting: 0
  functional: 1
  diff: 1
  left: 0
  report: recon/notes/reports/bf_hudmtr_b_2026-12-03.md
```
