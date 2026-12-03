# 154th, pass A of the 152nd requests triage (headers owner)

Applied
- R2+R3+R4: include/simGuiHudAimRet.h AimQuery494 = d04, byte d08, pad, d10, d14, box (0x1c, size check). tmat dropped: retail
  0x51e912 multiplies the target's +0x94 transform, not a query field. simGuiHudAimRet.cpp = the agent's targetBox variant with the
  header struct (compiles now; targetBox 10.4% still a draft). drawNavPoint.draft.cpp uses t->getTransform(). No relink bytes.
- R40+R41+R42+R43: include/projectile_p.h: projDefs VectorPtr, b128 (+0x128), onHit decl (0x44b5b8), bounce(Point3F *n, Point3F *at)
  (both callers pass ecx = surface+4; unused in the body), canExplode at 0x44b9ec. projectile_p6 defines the 2-arg bounce;
  projectile_q.h deleted (q1, q4, rd1 include projectile_p.h). Tables: names_export_retail 0x44b9ec size 136, false start 0x44b9ee
  dropped (also in function_starts_extra: its "call at 0x447974" is string data).
- R40b NOT settled: unparking q1 failed the check (Unresolved Projectile::findDef from DatPlugin_p1b). 0x4487dc has two caller names:
  Projectile::findDef (DatPlugin_p1b, flyer_p1a/p4b, herc_p1/p2/p2g/p2h) and free sub_4487dc(int) (vehicle_p.h:285, esDamage.h:25,
  esBeamRenderImage_p1/p9, shieldState_p5, esDamage_p2, vehicle_p1/x3). q1 re-parked with findDef; next: retarget the sub_4487dc
  callers (vehicle_p.h + esDamage.h: RISKY fan-out) to Projectile::findDef, then unpark.
- R22: no header change needed: 0x19c/0x1a0/0x1a4/0x1a8 are Control::position/extent (Control = 0x1ac, retail RTTI 428). Comment in
  hudBase_p.h. onRemove 0x51201c / onWake 0x511f34 can be written now with position.x/y (not done here).
- R23: hudBase_p.h declares HudMapView::updateHover(bool, Point2I) at 0x50dce8 (GUESS 0.2); simGuiHudBase_m6q calls the member;
  placeholder_names.csv row. The names table had no maskAt label at 0x50dce8 (empty name), so no table fix.
- R44: no simBase.h change. +0x48 is SimObject::type (protected), not flags (SimObject::flags is +0x10 in recon). turret_q4 uses
  type.set(0x10000): SAME-SHAPE 100%; swap line `recon/program/code/turret_q4.cpp 443054 6b9912` (preflight PASS). R46 can start.

Not reached: R13 (vcc q1/q2/q3, one line per check), R9, R31, R51 (docs-only).
