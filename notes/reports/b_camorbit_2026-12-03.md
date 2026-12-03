# b_camorbit 2026-12-03: simCameraOrbit p9 (0x404fd0)
Cause of the trap-18 failure: onSimActionEvent's `dynamic_cast<Vehicle *>(target)` pulled @$xt$7Vehicle and ~15 more communals (456 B).
Retail uses the SimMovement descriptor (0x40764c), as restoreTarget (p8) does. With `SimMovement *v = dynamic_cast<SimMovement *>(target)`
try_func strict SAME-SHAPE (604 B, 100%), p9 4/4 exact; find_pins: 171 communals, only findObject (p7 copy, dropped) left.
swap_preflight PASS except overlap with p2 (replace p2's line). Source: recon/program/code/simCameraOrbit_p9.new.cpp.
Gate: check_state --full FAILED with the line (prep 0 of 1144 fail, relink 1.3 MB differ), but it FAILS EQUALLY on the unchanged tools/swaps.txt
(work/b_camorbit/check0.log) at 23:52: another agent's state; relink_triage names p9.new "17 B differ" (same as netStats etc., a shift). Rerun when the list is quiet.
Swaps: delete `recon/program/code/simCameraOrbit_p2.cpp 405090` and the parked p9 line; add `recon/program/code/simCameraOrbit_p9.new.cpp 404fd0 6b508d` (or rename to simCameraOrbit_p9.cpp).
Lab proposals: none
```records
blocker
  file: simCameraOrbit.cpp
  blocker_addr: 0x404fd0
  update: 2026-12-03 b_camorbit: cause = dynamic_cast<Vehicle*> in onSimActionEvent (retail SimMovement); p9.new.cpp preflight passes; relink check inconclusive (baseline also fails)
```
