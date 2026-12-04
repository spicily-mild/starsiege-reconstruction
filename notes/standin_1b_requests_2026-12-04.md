# 1b stand-in names: open requests and what is left (wf_8e76894d-0fa, 2026-12-04)

- NOT APPLIED (twin, swapped): rename recon/twins/int/code/J11A419a58_419a58.cpp's J11A419a58::setNotifyObject(SimObject*) to PlayerPSC::setControlObject. The Tribes name is FearPlayerPSC.cpp:937 with the same body. This resolves PlayerManager_p.h:123 and playerPacketStream_p.h:118.
- NOT APPLIED, bf_proj_a (a): projectile_p.h Projectile::addTime(float t) with no dummy arguments. This is a signature change that the swapped projectile_p3.cpp must stay exact with, so it needs a relink.
- NOT APPLIED, bf_proj_a (b): make SimMovement::transform protected. It is a Tribes header and an access change; it would remove a const_cast in a draft only.
- NOT APPLIED, bf_proj_a (c): name 0x6c785c projDetail as in projectile_ue2.cpp. It is a data name in drafts, not in projectile_p.h.
- NOT APPLIED, wg_proj_a: merge projectile_ud.h into projectile_p.h (ProjDef pad120 split into i120/f124, add Projectile::probeSphere(Point3F*) 0x44b750). This is a layout split and a merge across swapped includers, so it needs header_change.
- NOT APPLIED, wg_weapon_b (a): projectile_p.h `Projectile(int datId, TMat3F *tm, Point3F *vel, int owner); // 0x448810`. The class has no user constructor now, so adding this removes the implicit default ctor for every swapped includer; it needs header_change first.
- NOT APPLIED, wg_weapon_b (b): the p10/p11 externs that take `int target` for a pointer belong to drafts, not to a shared header.
- NOT APPLIED, bf_tank: tank_p.h floats netTarget18/netTarget20 at +0xc18/+0xc20 and netB68 at +0xb68. tank_p.h already has emptyB68 at +0xb68 and netC1c/netC24 at +0xc1c/+0xc24, so the request's offsets do not match the current layout; the requester has to re-check them.
- NOT APPLIED, wg_tank: tank_p.h WeaponArray `void updateAll(); // 0x496168` and the HercImageV members for HercImage. Not done for budget; it is a pure declaration for WeaponArray and can go in the next brief.
- NOT APPLIED, wg_weapon_a: Weapon.h inline ESPluginInstance(Resource<TS::Shape>&, ResourceManager*) ctor (vtable 0x6c79ac). This is an inline body with constants, not a pure declaration.
- NOT APPLIED, wg_flyer_a (1): vehicle_p.h `virtual float vfunc68();` (slot 68 returns float, 0x4391dc). A return-type change of a virtual changes the code of swapped callers and overriders.
- NOT APPLIED, wg_flyer_a (2): flyer_rb.h podZero typed as Thread*[12], spinC90 at +0xc90, vfunc63, sub_43b204/sub_43b24c. These are layout and vtable changes that need header_change.
- NOT APPLIED, wg_flyer_a (3)/(4): free functions flyerMirror / flyerMaxAbs __stdcall and FlyerViewRef. These are caller-side drafts, not shared header changes.
- wg_veh: no request (vehicle_p.h signature confirmed right). wg_51fab4: the simGuiHud.h hudSlot36 request from intdmg2 stands; that report was not read for budget.
- herc_p.h, tank_p.h: add `void sub_42a0f4(Vehicle *v, bool b, int x);` (0x42a0f4, mangle @Navigator@sub_42a0f4$qqrp7Vehicle4booli) to struct Navigator, then herc_p1(+.new,.new2) and tank_p1 call nav->sub_42a0f4(this, b, a) instead of navInit
- herc_p.h, tank_p.h (Vehicle class): add `void sub_46ff84();` (0x46ff84) as vehicle_p.h has it, then vehicleGhostInit(this) -> sub_46ff84()
- herc_p.h, tank_p.h WeaponArray: add `void updateAll();` (0x496168) for herc_sx1 and tank_ua1
- simCameraOrbit.h CamAxis (or tank_p.h): add sub_483fa4(float) and sub_4843e0(float,float) (taggedClassESDestroyEvent_p.h CamAxis has them) so tank_p1 can drop axisSetClamped/axisFade
- vehicle_p.h Damage: rename sub_462e44(int,float) to Damage::adjustAll(bool,float) (esDamage.h form) for vehicle_m4(+.new)
- vehicle_p.h: sub0a04/o04/o10 member stand-ins sub_466b74/sub_466c84/sub_466dc8 to ShieldState::initialise(int,ShieldPart*) / ShieldModulatorState / ShieldAmplifierState::initialise(int,ShieldComponentPart*); free stand-in sub_419558 to teamColor(int,TeamColor*); HercImage members sub_4831bc/sub_482b60 to VehicleRenderImage clearSkin/clearSkinned; PlayerMgrObj::sub_420a18, Sub518::sub_46d460, FxData *sub_4487dc declarations (also tank_p.h/herc_p.h Sub518) are stand-ins I bypass with casts in the .cpp files; vehicle_p.h RepairModState vs the swapped class name C0ae4Mem
- esDamage.h vs vehicle_p.h both define Damage/ESDamage: Weapon_p1.cpp cannot include both (pre-existing compile failure)

## Notes per agent

Stopped at the budget: 54 requests and about 119k of context. 38 of the 75 hits in my header files are fixed (probe: 294 hits before, 228 after across the whole repo). Nothing is committed, and tools/check_state and header_change were not run (only header_change --list).

The lead ran check_state at least three times while I was working. I made my edits only while holding work/.check_state.flock, but the recon/include working tree had uncommitted edits during the lead's runs.

**37 hits still open (not done for budget, not false positives):**
- **Need a header include or a cast through a real class; check them per caller:**
  - herc_p.h, tank_p.h and vehicle_p.h `Sub518::sub_46d460` → `VehicleCollisionImage::setup`.
  - herc_p.h `StopWatch`/`restart`/`elapsed` → `Timer` ctor/`reset`/`getElapsed`. The only user is herc_qh.h.
  - inputConfigDelegate_p.h `GuiButton::setLook` → `SimGui::GuiButton::setStyle(long)`.
  - recruitDelegate_p.h `GuiActiveArray_hd::setMode` → `SimGui::GuiActiveArray::setNumCols`.
  - simGuiHud.h `copyStatusIds` → `Damage::collectMainIds(Vector<int>*)`.
  - turret_p.h and wa_turret_p.h `ClientObject15::fn5af408` → `Sfx::Manager::play`. The turret_q/wb/wc.h copies and actionCoordinator.cpp call it.
  - vehicle_m.h `DebrisTracker` → `OneShotScoper(SimDebris*, const Point3F&)` (oneShotScoper_p.h).
- **waitRoomDelegate_p.h:** `VehicleLab_g` `checkValid`/`getVehicleData`/`setEnabled`/`isModified` → `SimGui::GuiVehCustController::limitMessage`/`saveVehicle(char**,int*)`/`refreshPanel`/`hasChildren`. This needs vehCustController_p.h, whose own `SaveGame` stand-in may clash. `releaseVehicleData` → `operator delete[]` (`@$bdla$qpv`), so the callers can use `delete [] data`.
- **vehicleOrders.h:** `ManeuverState::update` → `DeltaTimer::reset`, `setWaypoint` → `Vehicle::sub_4693b8`, `chooseManeuver` → `Vehicle::aiChooseManeuver`, `getSpeedFraction` → `Vehicle::getPrimaryRange`. vehicleOrders_b.h already holds the right names for the p17b copy.
- **vehicle_p.h (14):**
  - `PlayerMgrObj::sub_420a18` → `PlayerManager::onPlayerKilled`
  - `sub_4831bc`/`sub_482b60` → `VehicleRenderImage::clearSkin`/`clearSkinned`
  - `sub_462e44` → `Damage::adjustAll`
  - `sub_4487dc` → `Projectile::findDef`
  - the two `tick` members → the free functions `ecmTick`/`toggledTick` (self first)
  - `sub_419558` → `teamColor(int, TeamColor*)`
  - `RepairModState()` → `C0ae4Mem` ctor (itself a placeholder)
  - `sub_58b2f8` → `SimActionHandler::pop`
  - `sub_466c84`/`sub_466dc8`/`sub_466b74` → `ShieldModulatorState`/`ShieldAmplifierState`/`ShieldState::initialise`
  - `sub_466438` → `ShieldState::unpack`

**Lesson for the lead:** adding `#include "SaveGame.h"` to a shared header changed swapped objects (Vector<const char*> communals dropped). Header includes for these fixes belong in the unswapped callers, which is the pattern used here (PlayerManager.cpp, datRegistry.cpp, esDamage_p2.cpp, recPlayerDelegate.cpp).

Helper scripts are in work/hdr/: cc.py compiles a list of files and prints ok/FAIL and the object size; ed.py does exact-string replacement. Probe output is in work/standin_names_hdr.csv (before) and work/standin_names_hdr2.csv (after).

PlayerManager.cpp and PlayerManager_wpma/wpmh had no hits. The probe went from 228 to 154 hits overall; none are left in my files. The compile check compared the last 40 lines of port_file output before and after, per file (saved in work/sn_pm/before_*.txt). That shows the same function verdicts but not every line. No fix is needed for the hits in recon/include/PlayerManager_p.h:123 (setControlObject, 0x419a58) and vehicle_p.h/vehicle_m1.cpp/vehicle_p0.cpp/vehicle_vm_p.h (sub_420a18, 0x420a18). Those files are not mine; the headers agent or the Vehicle owner should rename them. The wpm stubs in my files stay local classes with renamed members: Vehicle, WaitRoomDelegate, CDAudio, J11A419a58, DustManager and a first-8-bytes ScoreRep. They keep the retail mangled names but do not include the real headers. sub_477ac8, sub_4793c4 and sub_47826c are themselves guessed names in the swapped Vehicle files, so Vehicle's real names would later need renaming in step with those. Rows for the 'lead writes placeholder_names.csv' step are in 'renames'.

Hits 228 -> 123 overall; in my files 38 -> 11.

Left, with reason:
- Needs an edit in a file that is not mine (renaming the header declaration would break an unswapped caller):
  - hudHover_p.h, hudMapOrd_p.h, hudMapZoom_p.h and simGuiHudBase_vd_p.h (line 80) declare mapKindIndex; the real name is sub_4194c4. The caller is simGuiHudBase_vc2.cpp:30, which includes hudHover_p.h. Request: rename all four declarations and that call together.
  - hudmtr_vb.h:8 declares findComponentDefinition; the real name is findComponent (return type is not mangled). The caller is simGuiHudWeapDisp_p1_vb1.cpp:144. Request: rename both together.
  - simGuiHudWd_vb.h:60 declares copyStatusIds; the real function is the member Damage::collectMainIds(Vector<int>*). Callers are hudMtrCtrl_p1.cpp:31 and simGuiHud.cpp:546, with an opaque HudStatusList argument. Request: change them to a Damage member call with a cast.
- fearPlugin_cc.cpp:77 shieldGetFocus is still a stand-in. The ShieldState in vehicle_p.h (line 471) has no getFocus, and it conflicts with the shieldState.h class. Header request: add `float getFocus(); // 0x465840` to vehicle_p.h's ShieldState. Then 142_getShieldDirStr.inc can call veh->sub0a04.getFocus() (this failed to compile today, so I reverted it).
- Four false positives, listed above (J11Dbg twin, job03, left1_j03, iconKnown/SimExplosionTable_g twin).
- hostDelegate.cpp and vehCustController.cpp had no hits.

Other notes:
- I edited the four .inc files under fearCC/ and fearPlugin_cc.cpp's includes (dustManager.h). The call sites live in the .inc files, which are part of fearPlugin_cc.
- spMainDelegate_p2.cpp and spMainDelegate_p3.cpp still declare isDemoPlaying/stopDemo. They are not in my list (probe hits in other agents' files).
- setHostilityMode was named at 0x4195d4 by the probe, but the swapped esCSDelegate_q* parts show teamPlay true -> setHostilityTeamPlay (0x4195d4) and false -> setHostilityAll (0x4195f4). I followed them.
- Placeholder rows to write: every entry in renames. The old names are kept as was-comments at the declarations.
- No stray files; a scratch helper was removed. The folder recon/program/tools_sn_misc/ was created empty and can be deleted.

From 100+ hits in my files (probe: 228 total) 20 remain, all in .cpp files whose fix needs a shared-header change (see requests). Each remaining one is a real stand-in, no false positives left. Remaining: herc_p1(+.new,.new2) navInit (Navigator::sub_42a0f4) and vehicleGhostInit (Vehicle::sub_46ff84), tank_p1 navInit/vehicleGhostInit/axisSetClamped/axisFade, herc_sx1+tank_ua1 sub_496168 (WeaponArray::updateAll), vehicle_m4(+.new) obj234.sub_462e44 (Damage::adjustAll), vehicle_p1 sub_466b74/sub_466c84/sub_466dc8 (Shield*State::initialise) and sub_419558 (teamColor). The probe's remaining count includes hits in other agents' files; Weapon_p1.cpp does not compile at baseline (header clash), its edits are unverified. Unused vehicle_vm_p.h/herc_qh.h declarations were commented out (originals in recon/program/tools_veh/*.orig). Not touched: Weapon_p1a.cpp (swapped, not in my list; still has the same detachMountedShape/attachMountedShape/notifyVehicle externs). Helper scripts: recon/program/tools_veh/ (chk.sh, c1.sh, ax.py). Placeholder rows to write: every old_name listed in renames. Note: files in the shared tree were also touched by the headers agent (e.g. tank_p1 setTransform), so a git diff of my files shows more than my edits.
