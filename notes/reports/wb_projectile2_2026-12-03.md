# wb_projectile2 2026-12-03 (Projectile 0x44c000-0x44f2d8)
No function exact; nothing swapped; no swaps lines.
0x44c5e4 | Projectile::hitTarget (guess 0.3; builds SimDamageEvent 0x433, delivers it to info->obj) | 315 | DIFF (try_func.py strict, 99.4%): one extra `mov [esp+0x54], esi` (retail keeps shooterId in esi from the early store; my spellings `int id` locals gave 91-96%). recon/program/code/projectile_w1.cpp (reads +0x194 as getLinearVelocity(), team from shooter +0x428/+0x360 as in ESBeam::sub_492cf8).
0x44c720 | sub_44c720 free function (guess 0.3; ESBeam p11 declares it) | 284 | SLOTS-ONLY (try_func.py -s 100%, strict 88.8%): retail slots d@4, lim@0x10, eye temp@0x14, e@0x20; mine lim@4, d@8; 8 declaration-order spellings no change. projectile_w2.cpp. Constants 0.75, 0.0, 800, 1, 200; global 0x716108 = SimExplosionCloud::detailScale (extern stand-in `explosionDetailScale`, needs the lead's pin).
0x44eee0 | Projectile::scoreTarget (guess 0.2; slot 23, returns float: (cos + alignment + (1000-len)*0.001L) * 0.33) | 524 | DIFF (try_func.py strict, 43.1%): retail has an ebp frame (ret 4, unused stack arg) and keeps objects in ebx/esi; I get esp frame. projectile_w3.cpp.
NOT WORKED: 0x44c83c (916 B), 0x44cc60 (768), 0x44d050.. (7 functions, 7344 B), 0x44f0ec/0x44f140/0x44f188/0x44f2b8 (static ctor/dtor, RTTI, create stub).
Requests: header copy projectile_w.h (new private header, includes vehicle_p.h) declares hitTarget/scoreTarget; if either goes in, projectile_p.h needs `void hitTarget(ProjHit*)` and `float scoreTarget(ProjScoreArg*, int)`. Pin for the detailScale global.
```records
class_run
  file: projectile
  retail_range: 0x44c000-0x44f2d8
  runs: 1
  written: 3
  exact_swapped: 0
  exact_waiting: 0
  functional: 1
  diff: 2
  left: 22
  report: recon/notes/reports/wb_projectile2_2026-12-03.md
```
