# apply155: APPLY-NOW rows of requests_verified.md (2026-12-03, not committed: the lead commits)

Gate: tools/check_state --full ALL CHECKS PASSED three times (after the header group, after the flyer_rb5 line, after R14); 1272 swaps.
header_change.py (SS_WORK=work/apply155): six headers (projectile_p.h esDamage.h Weapon.h simGuiHudTimerEvent.h actionCoordinator.h
playerPacketStream_p.h): 436 includers, 317 in the relink, all relink includers `same`; CHANGED only outside the relink
(actionCoordinator.cpp, esDamage_p2.cpp, esDamage_p2.new.cpp, fearPlugin_cc.cpp). hudBase_p.h (R14): 36 includers, all `same`.
simBase.h (C2, 1243 includers) was not run through header_change: an unused in-class inline; check_state passed.

Applied
- R6  projectile_p.h: pad404 -> `int f404` (+0x404), pad434 -> `Point3F p434` (+0x434); names GUESS 0.2. kill symbol untouched.
- R17 docs/BORLAND_QUIRKS.md row C129 (global Vector through a local pointer keeps its address in a register).
- R18 esDamage.h: addPart(int id, int kind, int tag, float health, int armorOf, int field8); esDamage_p2.cpp and esDamage_p2.new.cpp
      definitions re-ordered to match (bodies unchanged). vehicle_p.h:267 stand-in sub_463538 NOT touched (54 includers; its comment
      still quotes the old order: change it with the next vehicle_p.h edit).
- R19 esDamage_p2.cpp / esDamage_p2.new.cpp: firstNodeMaterial 0x4630a8 no longer static (esDamage_rk1.cpp calls it).
- R24 Weapon.h: WeaponArrayMountEvent() { type = 0x44a; flags.set(1); flags.set(8); }. Follow-up done: flyer_rb5.cpp (Flyer::processEvent
      0x437b6c) dropped the three manual stores: try_func SAME-SHAPE 927 B 100%; swap_preflight PASS (no pins needed);
      line `recon/program/code/flyer_rb5.cpp 437b6c` added to tools/swaps.txt; check_state passed.
- C2  simBase.h: SimManager::getEventQueue() { return &eventQueue; } (GUESS 0.2); row in tables/differences_1999.csv.
      fearPlugin_cc.cpp still uses its EQ() cast (another agent's file: they may switch to the accessor).
- C6  inline default ctors: HudTimerEvent (type 0x46a, slot 7, label[0]=0), FadeEvent (type 0x45a), RecordTimeEvent (type 0x459).
      The fearCC .inc drafts (053, 054) can drop their manual stores.
- R14 (RISKY group) hudBase_p.h: HudMapView::centerInParent() 0x50e35c and issueOrder(float,float) 0x512460 declared (GUESS 0.2).
      ri3 still includes its private code/hudMapOrd_p.h (unchanged).

Not applied
- R4  HudMapIcon pairs: 16 HUD files use the scalar members (x, y, screenX, labelX ... int4c); the request names no names for +0x4c/+0x50.
      A fan-out job for one agent, not a header edit.
- C1  esNavMarker_p.h stand-in: replacing it by playerPacketStream_p.h pulls console.h into 11 swapped includers (Vector<const char*>
      communals, the ri3 pin case) and the members differ (stand-in `vehicle` = real `SimObject *controlObject` at +0x68; users
      esNavMarker.cpp:256/528, esNavMarker_p2b.cpp:43, esNavMarker_p3.cpp:218). Needs pins and header_change, not tried.
- R27, R31: not started (budget); R31 waits on R32.
