# 154th pass B: apply items 6-9 of requests_triage.md (headers owner)

Last check: ALL CHECKS PASSED, 67.507% (1872828 of 2774280). Stopped at the budget (47 requests, 85k context).

## Applied
- R25+R26+R35 (esDamage.h): setHealth/setHealthColor take `unsigned char fraction` (retail 0x463d02 `test cl,cl`).
  DamageBytes now has `unsigned char count` and an out-of-line `DamageBytes(int n)`. Retail ctor 0x463904 zero-extends the
  stored byte into new, and packBytes calls it. The definition is `inline` in esDamage_p2.cpp after packBytes, and also in
  p2.new.cpp. adjustAll is now `(bool flag, float amount)`, since retail 0x462e44 never reads ecx; esDamage_p2.cpp and the
  swapped p2x1 were changed to match. Added `clearDestroyed()` (GUESS 0.2). q1/q2/q3/rk2 include esDamage.h, and
  esDamage_q.h is deleted. header_change: 10 relink includers, all `same` except p2x1 (only names changed). PASSED.
  Commits: recon 952f7cb, main 2dee831.
- R10+R15 (flyer_p.h): merged flyer_q.h and flyer_qg.h into flyer_p.h: sndId/sndHandle +0xb34/+0xb38, watchB +0xbf4,
  modeD1c/flagD21/fD24/fD28, the processQuery/inspectRead/inspectWrite overrides, the tick callees, sub_4400a0, sub_440234
  and the stand-in sub_4ad0c8. Added the size check `Flyer_size_check` (0xf50, retail RTTI 3,920 B). flyer_qa..qg include
  flyer_p.h, and both copies are deleted. header_change: 19 relink includers, all `same` (flyer_p4b/p4b_x1 changed, but
  they are not in the relink). PASSED. Commits: recon 45af99f, main 4ee9c1c.
- R37: simCameraOrbit_p4_q calls hs404458::HsAxis::get, the helper-set copy 0x404460 in the swapped
  helperSet_404458.cpp (W-054, the same way as simCameraEasy_p2). Preflight PASS; unparked. PASSED, 67.505%.
  Commits: recon ca30dcc, main 57a8e0d.
- R40b: esBeamRenderImage_p1/p8/p9 and shieldState_p5 include projectile_p.h and call `(T *) Projectile::findDef(id)`.
  projectile_q1 is unparked. PASSED, 67.507%. Commits: recon ce8fdf1, main 7a7c630. The stand-in declarations at
  vehicle_p.h:285 and esDamage.h:25 stay for the drafts that are not swapped (vehicle_p1, vehicle_x3, esDamage_p2); they
  produce no externals.

## Skipped
- R12: no header change. onPreLoad 0x438fcc is already swapped (flyer_rb8.cpp 438f94, with the FlyerDefShapes overlay,
  which is the per-class view). The real fix is for VehicleDef to end at 0x188 and for aimRate..soundId to move into the
  Tank/Herc defs, and that belongs with the vehicle_p.h fan-out (R32-R34).
- R47: not reached. R49 (herc_p.h half): not reached. R32-R34: not reached (by the brief). Item 10 (R48, R53, R55): not mine.
- Open: flyer_rb.h is another copy of flyer_q.h, used by flyer_rb1..rb8. It can now become an include of flyer_p.h
  (header_change on the rb files).
