# Survey hudm_b, 2026-12-05: HUD meter group second half (0x51c474-0x526c9c)

Window holds 92 functions the status table calls unstarted, 25,696 B. Measured with try_func (strict, then -S on a DIFF), outputs in work/sv_hudm_b/measure.log.
By state: draft_diff 22,664 B (22 functions), draft_same_shape 2,148 B (9), compiler-output stubs without a body 512 B (53 thunks etc.), compiler end block 372 B (7).
Never written: nothing of real size. Every function with a body has a draft. Nothing here is in the relink for lack of a whole class: ctors and thunks emit the vtable (C30).
The 53 tiny rows (4-28 B) are Responder thunks, empty virtuals and static ctors/dtors: no body exists for them in any file, they come out of the class definition; not measurable alone.

| addr | size | name | state | strict | -S | file | note |
|---|---|---|---|---|---|---|---|
| 0x51c474 | 1500 | HudMtrAimReticle::drawMarkers | draft_diff | 43.1 | 81.4 | simGuiHudAimRet.cpp | first draft, never iterated (aimret run); identical copy in simGuiHudMtr_va1.draft.cpp; blockers: AimReticle whole file |
| 0x51ca50 | 2520 | HudMtrAimReticle::drawContacts | draft_diff | 33.1 | 63.5 | simGuiHudAimRet.cpp | records say NOT WORKED; draft exists, -S 63.5 equals the recorded figure |
| 0x51d428 | 5256 | HudMtrAimReticle::drawNavPoint | draft_diff | 21.6 | 41.0 | simGuiHudAimRet_drawNavPoint.draft.cpp | a quarter written (class_runs); needs ESNavMarker stand-in W-023 |
| 0x51e8b0 | 2096 | HudMtrAimReticle::targetBox | draft_diff | 23.7 | 78.2 | simGuiHudAimRet.cpp | retail spills corner chain through a Point3F temp, frame 0x120 vs 0x154 (blockers.csv, stop rule) |
| 0x51f69c | 388 | HudMtrAimReticle::loadMode | draft_diff | 63.3 | 98.9 | simGuiHudAimRet.cpp | strict low, -S 98.9; first draft; recorded 98.9 is the -S figure |
| 0x51f95c | 20 | element ctor of mode records | unwritten | - | - | - | compiler output, C30 |
| 0x51f970 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f978 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f980 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f988 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f990 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f998 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f9a0 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f9a8 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f9b0 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51f9b8 | 8 | AimReticle Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x51fab4 | 348 | HudMtrWeapDisplay::HudMtrWeapDisplay (ctor) | draft_same_shape | 100 | - | simGuiHudWeapDisp.cpp | ctor emits vtable/thunks: goes in only with the whole class (C30); whole file blocked by onPreRender and render |
| 0x51fd94 | 276 | HudMtrWeapDisplay::onPreRender | draft_diff | 69.9 | 80.8 | simGuiHudWeapDisp.cpp | retail keeps target->systems in ebx, x extent into stack temp before y; recorded 86.5/87.5 not reproduced |
| 0x51fea8 | 3676 | HudMtrWeapDisplay::onRender | draft_diff | 48.0 | 83.8 | simGuiHudWeapDisp_p1_vb1.cpp | 3676 B draft from bf_hudmtr_b run; not iterated |
| 0x520d04 | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d0c | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d14 | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d1c | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d24 | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d2c | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d34 | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d3c | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520d44 | 8 | WeapDisplay Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x520e40 | 444 | HudMtrDamage::HudMtrDamage (ctor) | draft_same_shape | 100 | - | simGuiHudDamage.cpp | exact, row in second_tier.csv; vtable/file-end block (C30), whole Damage file needs renderShape |
| 0x521794 | 5000 | HudMtrDamage::renderShape | draft_diff | 99.4 | - | simGuiHudDamage_p1_vb1.cpp | strict 99.4 vs -S REGISTERS-ONLY (draft in simGuiHudDamage.cpp is 52.9 strict, 99.0 -S); bf_hudmtr_b says functional but no row in functional.csv |
| 0x5232dc | 12 | Damage static ctor (hudPoints) | unwritten | - | - | - | compiler output, C30 |
| 0x5232e8 | 16 | Damage static dtor (hudPoints) | unwritten | - | - | - | compiler output, C30 |
| 0x5232f8 | 4 | HudDamageConsts empty element ctor | unwritten | - | - | - | compiler output, C30 |
| 0x5232fc | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x523304 | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52330c | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x523314 | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52331c | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x523324 | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52332c | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x523334 | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52333c | 8 | Damage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x523a30 | 244 | HudMtrIntDamage::HudMtrIntDamage (ctor) | draft_same_shape | 100 | - | simGuiHud.cpp | ctor C30 (class_runs hudMtrCtrl_p1 row); needs whole IntDamage class |
| 0x523b24 | 456 | HudMtrIntDamage::onAdd | draft_diff | 96.5 | 98.6 | hudMtrCtrl_p1.cpp | also in simGuiHud.cpp with same figures; b_hudmtrctrl run |
| 0x524008 | 416 | HudMtrIntDamage::onRender | draft_diff | 88.0 | 96.0 | hudMtrCtrl2_p1.cpp | permuter best -S 96.0 per mtrctrl2 report |
| 0x5244c4 | 4 | IntDamage empty virtual | unwritten | - | - | - | compiler output, C30 |
| 0x5244c8 | 4 | IntDamage empty slot 36 | unwritten | - | - | - | compiler output, C30 |
| 0x5244cc | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244d4 | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244dc | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244e4 | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244ec | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244f4 | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5244fc | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x524504 | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52450c | 8 | IntDamage Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x5246b8 | 380 | HudMtrChatRecieve::HudMtrChatRecieve (ctor) | draft_same_shape | 100 | - | simGuiHudChat.cpp | ctor emits vtable/thunks (C30); whole Chat+SelectPopUp file blocked by processEvent, SelectPopUp onAdd and hudSlot65 |
| 0x525230 | 216 | HudMtrChatRecieve::processEvent | draft_diff | 74.8 | 84.6 | simGuiHudChat_x1.cpp | intdmg2: message in edx/cl vs retail eax/dl; 4 spellings did not move it |
| 0x525308 | 4 | Chat compiler stub (end of processEvent block) | unwritten | - | - | - | compiler output, C30 |
| 0x52530c | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525314 | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52531c | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525324 | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52532c | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525334 | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52533c | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525344 | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x52534c | 8 | Chat Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525354 | 240 | HudMtrSelectPopUp::HudMtrSelectPopUp (ctor) | draft_same_shape | 100 | - | simGuiHudChat.cpp | ctor C30 vtable; part of the unswapped Chat+PopUp file |
| 0x525444 | 264 | HudMtrSelectPopUp::onAdd | draft_diff | 84.6 | - | simGuiHudChat.cpp | -S REGISTERS-ONLY; compiled 260 B vs retail 262 B (2 B size differs); b_hudchat says not worked, a draft exists |
| 0x525940 | 296 | HudMtrSelectPopUp::hudSlot65 | draft_diff | 95.3 | 97.6 | simGuiHudChat.cpp | retail loads objectList[i] once into edx; simGuiHud2.cpp variant is 82.5 strict |
| 0x525a70 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525a78 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525a80 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525a88 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525a90 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525a98 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525aa0 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525aa8 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525ab0 | 8 | PopUp Responder thunk | unwritten | - | - | - | compiler output, C30 |
| 0x525bac | 288 | HudMtrTimer::HudMtrTimer (ctor) | draft_same_shape | 100 | - | simGuiHudTimer.cpp | ctor C30; whole Timer file needs onAdd (class_runs) and the end block |
| 0x525ccc | 144 | HudMtrTimer::~HudMtrTimer (dtor) | draft_same_shape | 100 | - | simGuiHudTimer.cpp | exact; dtor emitted with the vtable (C30), file-only |
| 0x525d5c | 304 | HudMtrTimer::onAdd | draft_diff | 97.9 | 97.9 | simGuiHudTimer.cpp | strict 97.9 and -S REGISTERS-ONLY; y2 register order, 16 variants v1-v16 in tools_hudtimer; blockers.csv still lists showText too (stale) |
| 0x525e8c | 60 | HudMtrTimer::clearDisplay | draft_same_shape | 100 | - | simGuiHudTimer.cpp | exact; no partial file placed (neighbours onAdd/ctor not in); check literals before a part |
| 0x5269a8 | 8 | TaggedClass<HudTimerEvent> tag getter | unwritten | - | - | - | 8 B function loading the tag record address (0x6df10c); compiler output of simGuiHudTimer.cpp, no body in any file (named only in Timer_p3 comment) |
| 0x526b28 | 104 | HudTimerEvent end block: static init of timer slot array | not_code | - | - | simGuiHudTimer.cpp | communal end block (not_class_runs.csv); hudtimer report: comes only with the whole file |
| 0x526b90 | 24 | HudTimerSlot array dtor | not_code | - | - | simGuiHudTimer.cpp | part of the compiler end block |
| 0x526ba8 | 112 | TaggedClass<HudTimerEvent> ctor/dtor | not_code | - | - | simGuiHudTimerEvent.cpp | part of the compiler end block |
| 0x526c18 | 92 | HudTimerEvent::create | not_code | - | - | simGuiHudTimer.cpp | part of the compiler end block |
| 0x526c74 | 28 | TaggedClass<HudTimerEvent> vfunc 1 | not_code | - | - | - | part of the compiler end block |
| 0x526c90 | 8 | TaggedClass<HudTimerEvent> vfunc 2 | not_code | - | - | - | part of the compiler end block |
| 0x526c98 | 4 | HudMtrTimer/Command empty function (end block) | not_code | - | - | simGuiHudTimer.cpp | 4 B tail of the end block |
## Next units (largest first)
1. AimReticle drawNavPoint 0x51d428 (5256 B) + drawContacts 0x51ca50 (2520 B) + drawMarkers 0x51c474 (1500 B) + loadMode 0x51f69c (388 B) = 9,664 B, fresh_write: drafts at 21.6 / 33.1 / 43.1 / 63.3 strict are first drafts never iterated (drawNavPoint "a quarter written"); needs the W-023 ESNavMarker stand-in kept; rewrite against retail with sources.py and the fork names.
2. HudMtrDamage::renderShape 0x521794 (5000 B), spelling_round: strict 99.4%, -S REGISTERS-ONLY in simGuiHudDamage_p1_vb1.cpp (the bigger draft simGuiHudDamage.cpp is only 52.9% strict, so p1_vb1 is the one to use). Register choice only; a permuter run or variants. No row in functional.csv yet.
3. HudMtrWeapDisplay::onRender 0x51fea8 (3676 B) + onPreRender 0x51fd94 (276 B), fresh_write: 48.0 / 69.9 strict. onPreRender has a recorded cause (ebx for target->systems, x extent via a stack temp before y). Unblocks the WeapDisplay whole file together with its exact ctor 0x51fab4.
4. AimReticle targetBox 0x51e8b0 (2096 B), model_first: retail spills the corner chain through a Point3F temp, frame 0x120 vs 0x154; strict 23.7, -S 78.2; at stop rule, needs a model of that spill first.
5. Timer / Chat / PopUp / IntDamage register-only cluster, spelling_round: Timer onAdd 0x525d5c (304 B, 97.9, 16 variants already), Chat processEvent 0x525230 (216 B, 74.8), PopUp onAdd 0x525444 (262 B, 84.6, also 2 B size off), hudSlot65 0x525940 (296 B, 95.3), IntDamage onAdd 0x523b24 (456 B, 96.5), onRender 0x524008 (416 B, 88.0). About 1,950 B; they gate the Timer, Chat+PopUp and IntDamage whole files (ctors, dtors, thunks and end block ride with them: ~1,300 B more). Timer is closest (onAdd is the only DIFF). Also swap_ready candidate: clearDisplay 0x525e8c (60 B, exact, no part placed; check its literal first).

## Stale records
- tables/blockers.csv simGuiHudTimer.cpp row lists onAdd AND showText 0x526310: showText is exact and swapped as simGuiHudTimer_p4 (hudtimer report); only onAdd is left. class_runs row says 19 exact.
- tables/blockers.csv WeapDisplay row: onPreRender -S 87.5% (class_runs 86.5%); measured now strict 69.9, -S 80.8 with simGuiHudWeapDisp.cpp.
- tables/blockers.csv simGuiHudChat row names addLine as a blocker; it is functional (strict 94.8, REGISTERS-ONLY, measured), row in functional.csv. It also lists SelectPopUp onAdd as a blocker with b_hudchat saying not worked: a draft exists, strict 84.6, REGISTERS-ONLY.
- class_runs hudtimer row "onAdd 97.9% y2 register order": confirmed (strict 97.9, REGISTERS-ONLY).
- bf_hudmtr_b report calls renderShape functional; it is not in tables/functional.csv.
- intdmg2 report says processEvent body is 100% -S and 74.8 strict because of a static-init function counted; measured -S is 84.6, strict 74.8, symbol size 216 B incl. no static init in this part file.
- class_runs rows say "drawContacts not worked"; a first draft exists in simGuiHudAimRet.cpp (33.1 strict, 63.5 -S).
- open_functions.py text scan: state/files column marks thunk rows "draft" because the draft files mention the addresses in comments; those rows have no body.

## Not covered
- Thunks and stubs (53 rows) were not compiled: they have no body. Exactness of a swap with them is only visible in a whole-class relink.
- The exact-but-swapped neighbours (matching, 148 functions) and addLine's relink status were out of scope; addLine only re-measured.
- No variant rounds, no retail disassembly was read for the stubs beyond 0x5269a8 (a tag-record getter).
