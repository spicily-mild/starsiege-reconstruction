# wd_cameasy 2026-12-03 (SimCameraEasy, 0x4088ec-0x40b74c)
All names are guesses; everything is a reconstruction.

| function | result |
|---|---|
| 0x4088ec | easyHeading (GUESS 0.3) | 154 B | EXACT (try_func strict 100%), PREFLIGHT PASS, file recon/program/code/simCameraEasy_z1.cpp |
| 0x4098cc | SimCameraEasy::tickMode0 (GUESS 0.3) | 1248 B | DIFF 80.4% (try_func similarity), draft recon/program/code/simCameraEasy_zt0.cpp; frame 0x100 vs 0xac (temporaries), bool-temp registers |

z1: atan2 (m_atan) of (1,0,0) transformed by the 40-byte RMat3F copy (m_Point3F_RMat3F_mul 0x64d7c0), 0 if x or y is 0 (condition is &&). Same family as vehicle_p1e tmatHeading but a different form (by-value matrix).
tickMode0 mapping: preRotateY(dt*spd4), preRotateX(dt*spd3), postRotateZ(dt*spd5) of TMat3F (p zeroed first), vel = spd*tmat, p += dt*spd*tmat, "alt" floor over terrain (dynamic_cast<SimTerrain*>(findObject(8))); EasyCameraSpeed default is gEasyGain0 (0x6b52c8); "bVar3" test is pm && pm->isRecording().
Not touched (earlier stop rule): tickMode4, onEasyEvent, onSimCameraQuery draft, constructor/dtor (C30).
Requests: none (header: spd0..2 act as a Point3F at +0x84, cast used). Add `recon/program/code/simCameraEasy_z1.cpp 4088ec` to swaps.

```records
class_run:
  file: simCameraEasy
  retail_range: 0x4088ec-0x40b74c
  runs: 4
  written: 2
  exact_swapped: 1
  exact_waiting: 0
  functional: 0
  diff: 1
  left: 11
  report: recon/notes/reports/wd_cameasy_2026-12-03.md
```
