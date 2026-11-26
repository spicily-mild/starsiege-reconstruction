# TWO-NAMES: the fixes prepared while the escs run held the headers (2026-11-22; apply after it, then check_state --full)

Read only; nothing applied. One name per address; every name here stays a guess unless marked.

Ready (apply as written):
1. 0x46fca4 / 0x454a78, `vehicle_p1e.cpp` Vehicle::sub_4792fc: cast `unk604` to `Vehicle *` (type bit 0x200; Vehicle declares flag20c and
   sub_46fca4) and to `StaticShape *` (bit 0x20); add to vehicle_p.h before Obj604:
   `struct StaticShape { char pad000[0x363]; char flag363; const char *sub_454a78(int a); };` (no TU includes staticShape_p.h with
   vehicle_p.h, checked); `unk610 = (int)o->sub_454a78(unk428);`.
2. 0x40e204: `C4c` and `PartBC` are the same class (veh9 note in vehicle_p.h:479): drop struct C4c, `typedef PartBC C4c;` after PartBC
   (both are pad[0x10] with the same two members).
3. 0x471854: tank_p.h:529 declares `sub_471854` again inside `class Tank : public Vehicle`, so tank_p1g reaches `Tank::sub_471854`; retail
   has it as a Vehicle member (both comments say so): delete the Tank declaration if tank_p.h's Vehicle view declares it, else move it there.

Need a look first (not cheap):
4. 0x4bbf94 AimObj constructor: three parameter spellings (Resource<Shape>, Resource<ShapeHdr>, Resource<TS::Shape>) in herc_p2g,
   tank_p3d, staticShape: pick the one the class's own file will use (TS::Shape is the Tribes type) and change the two headers.
5. 0x4bc124: AimObj::sub_4bc124 (vehicle/tank views) vs updateEsPlugin(ESPluginInstance *) (Weapon_p22): suggests AimObj is an
   ESPluginInstance; wait for the ESPluginInstance class run (first in the queue).
6. 0x462f20 / 0x463164: Damage members (esDamage) vs free functions hudSetShape / hudRemove in Weapon_p5 / Weapon_p7: the Weapon files
   should call Damage::addProfile / removePart on the object they hold; needs the Weapon header's view of it.
7. 0x645938: Random::getInt (Tribes files) vs RandomGen::getInt (esDamage.h, vehicle_m5.h): the class is Tribes `Random`; renaming the
   view collides if a TU also includes the Tribes header: check includes first.
8. 0x46a71c: Vehicle::onDeleteNotify (retail name) vs VehicleBase::onDeleteNotify in the twin recon/twins/int/code/SelectionSet_43760c.cpp -- RESOLVED 2026-11-26 (69th): twin rewritten as Flyer::onDeleteNotify on flyer_p.h, calls Vehicle::onDeleteNotify.
   (SelectionSet : VehicleBase calls it): the twin's base view is a placeholder; check what SelectionSet's base really is.
Not ours to fix in recon: names made by the delinker or by data (0x4e3504, 0x4e7718, 0x4e775c, 0x514290 `_g` names; 0x671af8
stricmp/J11Trace; 0x7024d8 data), 0x46fca4-like Obj604 views in other files when they come up.
