// Reconstruction (draft of the Vehicle file A tail, Starsiege-only; retail 1.000 0x477cc0-0x47a3d8, then the end of file A: five Vector template groups
// 0x47a3d8-0x47a848, the type-descriptor/holder functions 0x47a850-0x47ad24, the static constructor/destructor pair and the four-byte inline virtuals
// 0x47ada0-0x47adb8; the template and descriptor part is not written (the delinker keeps it from retail, as in the Tank and Herc files).
// All names are GUESSES, see vehicle_p.h (veh4 added members there; the evidence of each is in its comment).
// File bounds: file A runs 0x4679ec-0x47ae00 (veh3: the type-descriptor blocks 0x47a3d8-0x47ad84 end it; 0x47ae00 starts the copy of the helper set of file B).
// NOT WRITTEN (what retail 1.000 does; names are GUESSES):
// - 0x478f90 (876 B, GUESS Vehicle::placeAtNavigatorClear): like placeAtNavigator (0x478eb0) but then loops up to 20 times: a container query (id 5, mask) for objects
//   at the new position through slot 52 (0xd0); each vehicle (type bit 0x200) closer than its own radius (+0xbc.. position, +0x50 radius sums) is dropped from the
//   result list (a Vector<SimContainerQuery entry> of 8-byte records at 0x47a408/0x47a3d8: the first template group of the tail); when objects remain the position is
//   moved by a step along the normalised ground-plane direction (x87, m_Point3F_normalizef) and tried again; ends by setting the transform and flag 750 bit 2.
// - 0x4799f8 (564 B, Vehicle::playOrderSound, declared in vehicle_p.h): plays a pilot voice line: conditions the global 0x74d85c, the float arg against 0, global
//   0x6c5b11, byte +0xb18, a pilot record (obj9c4) with an id 1..15; counts the active ones of three globals (0x74c2d0/d4/d8 +0x10) and divides the interval by it;
//   random roll against the interval; then object 0x273 of the manager, its id list (+0x474/+0x468), sub 0x467010 with the pilot's voice table
//   (+0x3c + (n + sound) * 4) and resets the timers at +0x994 and +0x94c. Reads the generator 0x71f464 twice (getInt 0x645938).
// - 0x479c2c (376 B, GUESS Vehicle::warnEmptySlots): counts the empty mount slots from the first and the first empty one (damage-system component test 0x419354);
//   when the count is above a float argument it picks the mounted component of the slot (ftol of the count) and, by its type (0x8000 -> tag 0x7a129, 0x40 ->
//   0x7a137, 0x80 -> 0x7a146, 0x100 -> 0x7a147, 0x800 -> 0x7a140 with 1.0, 0x10000/0x40000 -> 0x7a135, 0x100000 -> 0x7a14e), builds a SimMessageEvent-like
//   object (0x58a358, tag at +0x30, value +0x28) and sends it through baseActionEvent (0x46b6f8), then destroys it (0x58a44c).
// - 0x47a13c / 0x47a188 (76 B / 20 B): the static initialiser and destructor of this file's globals (0x71f464 RandomGen seeded 0x8377, a 5-element global Vector at
//   0x71f860, a second generator 0x71f870, and the int 0x6c5b18 = ftol of a value computed by 0x64adea): not written (the globals' definitions would be needed).
// - 0x47a19c-0x47ad24: type descriptors and five Vector template groups (0x47a3d8..0x47a848: Vector<T> constructor 48 B, destructor 28 B, resize 152 B for five element
//   types: the 8-byte PairA/PairB records at 0x47a5ec/0x47a7b0, ...), the holder/descriptor functions 0x47a850-0x47ad24 and the static pair 0x47ad24/0x47ad84; they stay
//   delinked from retail (as in the Tank and Herc files). The four-byte virtuals 0x47ada0-0x47adb8 too.

#include "vehicle_p.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simPreLoadManager.h"
#include "code/projectile_rd.h"   // Projectile::findDef 0x4487dc (was the stand-in sub_4487dc, 2026-12-04)

// the vehicle lab compares limits rounded to a tenth (GUESS name; the constants 0.05, 10 and 0.1 are in retail's code segment after each function). Retail
// shows it as a macro: an inline function copies a float argument taken through a call result into a stack temporary, retail's code does not.
#define tenth(x) ((int)(((x) + 0.05f) * 10.0f) * 0.1L)
WeaponData *findWeaponData(int id);            // 0x49839c (was the stand-in sub_49839c, 2026-12-04; free function of weaponArray_p4.cpp)
CompRec *findComponent(int id);            // 0x4192a8 (GUESS name 0.3: the component record of an id, 0 when unknown)
const char *componentTypeLabel(unsigned mask);   // 0x419278 (compType_p1.cpp; was int sub_419278(int mask, float a, float b, float c): retail reads only eax, the three floats are the stack arguments of Damage::addPart; headers H-003 2026-11-30)

// 0x477cc0 (GUESS name Vehicle::sub_477cc0, from tank3): sizes the mount list to the definition's slot count, points each entry at its slot definition and mounts
// the components that the copy at +0x728 names
void Vehicle::sub_477cc0()
{
   int i;
   list718.setSize(def->slotList.getCount());
   for (i = 0; i < list718.size(); i++)
   {
      list718[i].slot = &def->slotDefs[i];
      list718[i].b = 0;
   }
   unsigned short *p;
   for (i = 0, p = (unsigned short *)slotCopy; i < list718.size(); i++, p++)
      mountComponent(i, *p);
}

// 0x477d44 (retail name Vehicle::initComponentState): hands a mounted (or, with comp 0, removed) component to the subsystem that handles its type; the types are the
// 95.4%: only cases 0x2000/0x80000 differ (retail evaluates comp, extra, then lea this and permutes with two xchg, 6 B more; the 0x8 case matches). Tried: named
// ShieldComponentPart* local (block or function), this->, (void*) cast, reference to o04: no change in the first difference.
// bits of the component's type mask (GUESS 0.4: the subsystem names are not known). The value `extra` is what mountComponent computed (the size-scaled strength).
void Vehicle::initComponentState(int type, int comp, int extra)
{
   switch (type)
   {
      case 0x10:     obj9c8.sub_54d06c(comp, extra); break;
      case 0x4000:   obj9c8.sub_54cb74(comp); break;
      case 0x200:    sensor.sub_54de0c(comp, extra); break;
      case 0x8:      sub0a04.initialise(comp, (ShieldPart *)extra); break;   // was sub_466b74(comp, extra) (stand-in), 2026-12-04
      case 0x4:      obj374.sub_40fc08(comp, extra); break;
      case 0x40:     obj3ac.sub_40f924(comp, extra); break;
      case 0x80:     probe3e4.sub_40e898(comp, extra); break;
      case 0x100:    probe3fc.sub_40eda8(comp, extra); break;
      case 0x1:      obj0aa8.sub_40d954(comp); break;
      case 0x10000:
      case 0x40000:  toggle0ad0.sub_40dba0(comp, extra, &obj9c8); break;
      case 0x1000:   obj0ae4.sub_40f000(comp, extra, &obj9c8); break;
      case 0x2000:   sub0a04.o04.initialise(comp, (ShieldComponentPart *)extra); break;   // was sub_466c84 (stand-in), 2026-12-04
      case 0x80000:  sub0a04.o10.initialise(comp, (ShieldComponentPart *)extra); break;   // was sub_466dc8 (stand-in), 2026-12-04
      case 0x100000: part0ac0.sub_40e37c(comp, extra, &obj9c8); break;
      case 0x8000:   part0ab0.sub_40e37c(comp, extra, &obj9c8); break;
      case 0x20:     obj0af8.sub_40e084(comp, extra); break;
      case 0x800000: unkB08 = extra; break;
      case 0x800:    unkB0c = extra; break;
      case 0x1000000: ammoPack = (Part3a4 *)extra; break;
      case 0x20000:  unkB10 = extra; break;
      case 0x200000: unkB14 = extra; break;
      case 0x400000: break;
   }
   recalcMass();
}

// 0x478028 (retail name Vehicle::getAmmoMultiplier): 2 with an intact ammo pack mounted (type mask bit 0x1000000), else 1
int Vehicle::getAmmoMultiplier()
{
   if ((flags714 & 0x1000000) && ammoPack && !ammoPack->flag20)
      return 2;
   return 1;
}

// 0x478054 (retail name Vehicle::updateComponentMask): the union of the type masks of the mounted components; a change of the ammunition capacity is sent
void Vehicle::updateComponentMask()
{
   flags714 = 0;
   for (int i = 0; i < list718.size(); i++)
   {
      if (list718[i].b)
         flags714 |= findComponent(list718[i].b)->type;
   }
   WeaponArray *w = weapons;
   if (w)
      if (w->setMultiplier(getAmmoMultiplier()))
         setMaskBits(0x100);
}

// 0x4780c4 (GUESS name Vehicle::unmountComponent): removes the component of a slot
void Vehicle::unmountComponent(int slot)
{
   if (list718[slot].b)
   {
      CompRec *c = findComponent(list718[slot].b);
      initComponentState(c->type, 0, 0);
      obj234.removePart(slot + 0x46);
      list718[slot].b = 0;
      slotCopy[slot] = 0;
      updateComponentMask();
      recalcMass();
   }
}

// 0x478128 (retail name Vehicle::mountComponent): mounts component `comp` in slot `slot` when its type fits the slot's mask and its size the slot's limit (comp 0
// unmounts); the mount is registered with the damage system on the server side (and on the local vehicle) and the subsystem of its type is initialised
bool Vehicle::mountComponent(int slot, int comp)
{
   if (slot >= list718.size())
      return false;
   if (comp == 0)
   {
      unmountComponent(slot);
      return true;
   }
   CompRec *c = findComponent(comp);
   if (!c)
      return false;
   if ((c->type & list718[slot].slot->mask) && c->mountSize <= list718[slot].slot->maxSize)
   {
      unmountComponent(slot);
      list718[slot].b = comp;
      slotCopy[slot] = comp;
      updateComponentMask();
      int extra = 0;
      if (isFlagged() || SimGame::get()->getManager(SimGame::SERVER) == manager)
         extra = obj234.sub_463538(slot + 0x46, 0x45, componentTypeLabel(c->type), list718[slot].slot->getF8(), c->damage, c->longNameTag);
      initComponentState(c->type, comp, extra);
      WeaponArray *w = weapons;
      if (w)
         if (w->setMultiplier(getAmmoMultiplier()))
            setMaskBits(0x100);
      return true;
   }
   return false;
}

// 0x47826c (GUESS 0.2): unmounts the mounted components whose damage-system record (twelve of them, from 0x46) is spent: not destroyed-bit flags 0x34, flag byte +0x20 set
void Vehicle::sub_47826c()
{
   for (int i = 0; i < 12; i++)
   {
      unsigned char *r = obj234.getPart(i + 0x46);
      if (r && r[0x20] && !(r[0] & 0x34))
         unmountComponent(i);
   }
}

// 0x4782a4 (GUESS name Vehicle::findScriptFn): looks for the script function "<prefix>::<fn>" (the object's own name), then "<name338>::<fn>", then <fn> itself, and
// stores a copy of the first name the console knows in *out (0 when none). (The two "::" literals sit twice in retail: the compiler does not merge them.)
void Vehicle::findScriptFn(const char *fn, const char *prefix, char **out)
{
   char buf[256];
   *out = 0;
   if (prefix)
   {
      strcpy(buf, prefix);
      strcat(buf, "::");
      strcat(buf, fn);
      if (Console->isFunction(buf))
         *out = strnew(buf);
   }
   if (*out == 0 && name338)
   {
      strcpy(buf, name338);
      strcat(buf, "::");
      strcat(buf, fn);
      if (Console->isFunction(buf))
         *out = strnew(buf);
   }
   if (*out == 0 && Console->isFunction(fn))
      *out = strnew(fn);
}

// 0x4784a8 (GUESS name Vehicle::resolveScripts; the retail tables call it fire_vehicleScriptCallback): looks up the script functions of the vehicle events
// (vehicle::onAdd ... vehicle::onAction; each is searched under the object's name first, see findScriptFn) the first time it is needed, or always in a mission
// that has started; the names found before are freed first
void Vehicle::resolveScripts()
{
   if (unk6c5b04 || scriptsPending)
   {
      delete [] scr33c;
      delete [] scr340;
      delete [] scr344;
      delete [] scr348;
      delete [] scr34c;
      delete [] scr350;
      delete [] scr35c;
      delete [] scr360;
      delete [] scr354;
      delete [] scr358;
      delete [] scr368;
      delete [] scr36c;
      delete [] scr370;
      const char *n = getName();
      findScriptFn("vehicle::onAdd", n, &scr33c);
      findScriptFn("vehicle::onAttacked", n, &scr340);
      findScriptFn("vehicle::onEnabled", n, &scr344);
      findScriptFn("vehicle::onDisabled", n, &scr348);
      findScriptFn("vehicle::onDestroyed", n, &scr34c);
      findScriptFn("vehicle::onArrived", n, &scr350);
      findScriptFn("vehicle::onScan", n, &scr35c);
      findScriptFn("vehicle::onSpot", n, &scr360);
      findScriptFn("vehicle::onNewLeader", n, &scr354);
      findScriptFn("vehicle::onNewTarget", n, &scr358);
      findScriptFn("vehicle::onTargeted", n, &scr368);
      findScriptFn("vehicle::onMessage", n, &scr36c);
      findScriptFn("vehicle::onAction", n, &scr370);
      scriptsPending = 0;
   }
}

// 0x47868c (retail name vehicleEvent__executeScript; callers pass an address of a script-name slot, see Vehicle::scr33c..): runs a vehicle event script on the server
// with the arguments that follow the name (argc counts the function name); 0 when the vehicle is not on the server or has no script of that name. (cdecl, variadic)
const char *__cdecl executeVehicleScript(Vehicle *v, int argc, char **name, ...)
{
   if (!v->getManager()->isServer())
      return 0;
   va_list ap;
   va_start(ap, name);
   v->resolveScripts();
   const char *argv[16];
   const char *fn = *name;
   if (!fn)
      return 0;
   argv[0] = fn;
   for (int i = 1; i < argc; i++)
      argv[i] = va_arg(ap, const char *);
   return Console->execute(argc, argv, 0);
}

// 0x4786fc (GUESS name Vehicle::withinLimits): the lab's limit check: tech, the definition's mass limit, the mass and the combat value of the vehicle against the limits
// given (a limit of 0 means none), all rounded to a tenth (the FPU control word is set to 0xf7f first)
bool Vehicle::withinLimits(float techLimit, float massLimit, float combatLimit)
{
   m_fpuSetControlState(0xf7f);
   if (techLimit != 0)
   {
      float v = tenth(tech41c);
      if (tenth(techLimit) < v)
         return false;
   }
   {
      float v = tenth(findVehicleDefinition(vehicleId)->massLimit5c);
      if (tenth(mass414) > v)
         return false;
   }
   if (massLimit != 0)
   {
      float v = tenth(mass414);
      if (tenth(massLimit) < v)
         return false;
   }
   if (combatLimit != 0)
   {
      float v = tenth(combat418);
      if (tenth(combatLimit) < v)
         return false;
   }
   return true;
}

// 0x4788c4 (GUESS name Vehicle::withinTeamLimits): the team version of the lab's check: the totals of the team (without this vehicle) plus its combat value and mass
// against the team limits (a limit of 0 means none)
bool Vehicle::withinTeamLimits(float massLimit, float teamMass, float combatLimit, float teamCombat)
{
   m_fpuSetControlState(0xf7f);
   if (combatLimit != 0)
   {
      float v = tenth(teamCombat + combat418);
      if (tenth(combatLimit) < v)
         return false;
   }
   if (massLimit != 0)
   {
      float v = tenth(teamMass + mass414);
      if (tenth(massLimit) < v)
         return false;
   }
   return true;
}

// 0x4789c8 (GUESS name Vehicle::limitError): the same limit check, returning the message that tells which limit is exceeded (a limit counts when it is above 0.1)
const char *Vehicle::limitError(float techLimit, float massLimit, float combatLimit)
{
   m_fpuSetControlState(0xf7f);
   if (techLimit > 0.1f)
   {
      float v = tenth(tech41c);
      if (tenth(techLimit) < v)
         return SimTagDictionary::getString(0x1fcc5);          // IDSTR_ERR_EXCEED_TECH
   }
   {
      float v = tenth(findVehicleDefinition(vehicleId)->massLimit5c);
      if (tenth(mass414) > v)
         return SimTagDictionary::getString(0x1fcc4);          // IDSTR_ERR_EXCEED_MASS
   }
   if (massLimit > 0.1f)
   {
      float v = tenth(mass414);
      if (tenth(massLimit) < v)
         return SimTagDictionary::getString(0x1fcc4);
   }
   if (combatLimit > 0.1f)
   {
      float v = tenth(combat418);
      if (tenth(combatLimit) < v)
         return SimTagDictionary::getString(0x1fcc6);          // IDSTR_ERR_EXCEED_COMBAT
   }
   return 0;
}

// 0x478bb0 (GUESS name Vehicle::teamLimitError): withinTeamLimits returning the message (IDSTR_ERR_EXCEED_TEAM_COMBAT, then IDSTR_ERR_EXCEED_TEAM_MASS) instead of false, 0 when fine
const char *Vehicle::teamLimitError(float massLimit, float teamMass, float combatLimit, float teamCombat)
{
   m_fpuSetControlState(0xf7f);
   if (combatLimit != 0)
   {
      float v = tenth(teamCombat + combat418);
      if (tenth(combatLimit) < v)
         return SimTagDictionary::getString(0x1fd45);
   }
   if (massLimit != 0)
   {
      float v = tenth(teamMass + mass414);
      if (tenth(massLimit) < v)
         return SimTagDictionary::getString(0x1fd46);
   }
   return 0;
}

// 0x478eb0 (GUESS name Vehicle::placeAtNavigator): puts the vehicle at the pose the navigator gives (heading only; the height is the ground height plus 0.1, or the
// navigator's own when there is no ground below), and sets the transform
void Vehicle::placeAtNavigator()
{
   float h;
   float z;
   TMat3F m;
   Point3F pos;
   EulerF e;
   nav->sub_42d800(&m, &pos);
   h = tmatHeading(&m);
   e.set(0, 0, h);
   xform.p = pos;
   e.makeMatrix(&xform);
   xform.flags |= 2;
   if (sub_4760ac(&xform.p, &z))
      xform.p.z = z + 0.1f;
   else
      xform.p.z = m.p.z;
   setPosition(xform, true);
}

// 0x478cc4 (GUESS name findGhostPlayer): the object named "player" in the group "GhostGroup" of a group, when it is a vehicle
Vehicle *findGhostPlayer(SimGroup *root)
{
   SimGroup *g = (SimGroup *)root->findObject("GhostGroup");
   if (g)
      return dynamic_cast<Vehicle *>(g->findObject("player"));
   return 0;
}

// 0x478d0c (GUESS name Vehicle::sub_478d0c): sets (a != 0) or clears the team flag 0x4000000 and the two team-index bits 0x18000000 of the type bits; on a machine
// that does not own the vehicle the team marker is taken out of the set 0xe and, for a set team, coloured and put back
void Vehicle::sub_478d0c(char a, int b)
{
   if (a)
   {
      type.set(0x4000000);
      type.clear(0x18000000);
      type.set(b << 27);
   }
   else
      type.clear(0x4000000);
   if (manager && manager != SimGame::get()->getManager(SimGame::SERVER))
   {
      if (flag20b)
      {
         removeFromSet(0xe);
         flag20b = 0;
      }
      if (a)
      {
         Point3F t, c;
         teamColor(b, (TeamColor *)&c);   // was sub_419558(b, &c) (stand-in), 2026-12-04
         TeamMarker *m = marker218;
         t = c;
         m->color48 = t;
         m->hidden = 0;
         addToSet(0xe);
         flag20b = 1;
      }
   }
}

// 0x478de0 (GUESS name Vehicle::weaponMass): the summed mass of the weapons (the mounted ones; of the id list when the vehicle has no definition) plus the
// +0xb8 value of the object at +0xa04 plus 0.005
float Vehicle::weaponMass()
{
   float total = 0;
   int i;
   if (def)
   {
      for (i = 0; i < weapons->mounts.size(); i++)
      {
         Weapon *w = weapons->getWeapon(i);
         if (w)
            total += w->data->chargeRate;
      }
   }
   else if (weapons->hasSel)
   {
      WeaponList *l = &weapons->sel;
      unsigned char *p;
      p = l->ids;
      for (i = 0; i < l->count; i++)
      {
         total += findWeaponData(*p)->chargeRate;
         p++;
      }
   }
   if (sub0a04.ref.p)
      total += ((FloatTarget *)sub0a04.ref.p)->f0b8;
   total += 0.005f;
   return total;
}

// 0x4792fc (GUESS name Vehicle::sub_4792fc): tells the object at +0x604 that it is targeted by this vehicle's team and keeps its answer (a vehicle when it has type bit
// 0x200, a static shape for bit 0x20)
void Vehicle::sub_4792fc()
{
   BitSet32 a = unk604->getType();
   if (a & 0x200)
   {
      Vehicle *o = (Vehicle *)unk604;   // type bit 0x200: a Vehicle (as vehicle_p1e.cpp, the swapped copy: retail calls Vehicle::sub_46fca4)
      o->flag20c = 1;
      unk610 = o->sub_46fca4(unk428);
   }
   BitSet32 b = unk604->getType();
   if (b & 0x20)
   {
      Obj604 *o = unk604;
      o->flag363 = 1;
      unk610 = o->sub_454a78(unk428);
   }
}

// 0x47936c, 0x479370 (retail names Vehicle::writeRecordedControls / readRecordedControls; empty in the Vehicle base: the Tank and Herc classes override them)
void Vehicle::writeRecordedControls()
{
}

void Vehicle::readRecordedControls(StreamIO *stream)
{
}

// 0x479374 (GUESS name Vehicle::getPrimaryRange): the range of the first weapon's projectile of a vehicle with a smoothing definition, else 0
float Vehicle::getPrimaryRange()
{
   if (def->smooth && weapons)
   {
      Weapon *w = weapons->getWeapon(0);
      if (w)
         return w->projData->range;
   }
   return 0.0f;
}

// 0x4793c4 (GUESS name Vehicle::sub_4793c4): a vehicle whose navigator is in maneuver 7 is put at the navigator's pose
void Vehicle::sub_4793c4()
{
   if (nav && nav->getManeuver() == 7)
      placeAtNavigator();
}

// 0x4793e0 (GUESS name tmatHeading): the heading angle of the first matrix row (0 when it points straight up)
float tmatHeading(TMat3F *tm)
{
   Point3F v;
   tm->getRow(0, &v);
   if (v.x != 0 || v.y != 0)
      return m_atan(v.x, v.y);
   return 0.0f;
}

// 0x479450 (GUESS name quatHeading): the heading of a quaternion
float quatHeading(QuatF *q)
{
   RMat3F m;
   q->makeMatrix(&m);
   return tmatHeading((TMat3F *)&m);
}

// 0x479468 (retail name Vehicle::saveToMemory): stores the vehicle into a 0x200-byte memory stream and returns a heap copy (*mem) and its length (*len)
void Vehicle::saveToMemory(char **mem, int *len)
{
   char buf[512];
   *mem = 0;
   *len = 0;
   MemRWStream ms;
   ms.open(512, buf);
   store(ms, 0);
   *len = ms.getPosition();
   if (*len)
   {
      ms.setPosition(0);
      *mem = new char[*len];
      ms.read(*len, *mem);
   }
   ms.close();
}

// 0x47951c (GUESS name Vehicle::getDisplayName): the display name, made up when there is none
const char *Vehicle::getDisplayName()
{
   if (!strB2c)
      setDisplayName(0);
   return strB2c;
}

// 0x47953c (GUESS name Vehicle::setDisplayName): the name given (with ".veh" appended), else the vehicle type's tag text (or "Vehicle <id>") with ".fvh" appended
void Vehicle::setDisplayName(const char *name)
{
   delete [] strB2c;
   if (name && *name)
   {
      int n = strlen(name) + 5;
      char *p = new char[n];
      strB2c = p;
      strcpy(p, name);
      strcat(strB2c, ".veh");
   }
   else
   {
      char buf[64];
      const char *s = SimTagDictionary::getString(def->nameTag);
      if (!s)
      {
         sprintf(buf, "Vehicle %d", vehicleId);
         s = buf;
      }
      int n = strlen(s) + 5;
      char *p = new char[n];
      strB2c = p;
      strcpy(p, s);
      strcat(strB2c, ".fvh");
   }
}

// 0x479640 (GUESS name Vehicle::sub_479640): starts an animation thread of the shape instance for `id` (played forward or backward) unless one runs for it; the
// server marks the vehicle for a net update
void Vehicle::sub_479640(int id, char forward)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      setMaskBits(0x10000000);
   int i;
   PairA *p;
   for (i = 0, p = list5a0.address(); i < list5a0.size(); i++, p++)
      if (id == p->id)
         return;
   PairA e;
   e.id = id;
   e.p = obj594->CreateThread();
   e.p->SetSequence(id, 0.0f, true);
   e.p->setTimeScale(forward ? 1.0f : -1.0f);   // the Tribes inline; was float dir = ...; e.p->f18 = dir (W-014; a local adds a stack copy)
   list5a0.push_back(e);
}

// 0x479718 (GUESS name Vehicle::sub_479718): ends the thread of `id`
void Vehicle::sub_479718(int id)
{
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      setMaskBits(0x10000000);
   for (int i = 0; i < list5a0.size(); i++)
      if (id == list5a0[i].id)
      {
         obj594->DestroyThread((TS::ShapeInstance::Thread *)list5a0[i].p);
         list5a0.erase(&list5a0[i]);
         return;
      }
}

// 0x4797c4 (GUESS name Vehicle::getWeaponCount)
int Vehicle::getWeaponCount()
{
   return weapons ? weapons->getCount() : 0;
}

// 0x4797e4 (GUESS name Vehicle::sub_4797e4): the type id of the n-th mounted weapon (the mounts without one are skipped), -1 when there is none
int Vehicle::sub_4797e4(int n)
{
   int count = weapons->mounts.size();
   int k = 0;
   for (int i = 0; i < count; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w)
      {
         if (k == n)
            return w->typeId;
         k++;
      }
   }
   return -1;
}

// 0x479850 (GUESS name Vehicle::countLiveComponents): the mounted components whose damage-system record (slot + 0x46) is above 0
int Vehicle::countLiveComponents()
{
   int n = 0;
   for (int i = 0; i < list718.size(); i++)
      if (list718[i].b)
         if (obj234.getHealthFraction(i + 0x46) > 0)
            n++;
   return n;
}

// 0x479898 (GUESS name Vehicle::liveComponent): the id of the n-th of those components, -1 when there is none
int Vehicle::liveComponent(int n)
{
   int k = 0;
   for (int i = 0; i < list718.size(); i++)
   {
      int comp = list718[i].b;
      if (comp)
         if (obj234.getHealthFraction(i + 0x46) > 0)
         {
            if (k == n)
               return comp;
            k++;
         }
   }
   return -1;
}

// 0x4798f4 (GUESS name Vehicle::aiArtilleryFired): tells the scripts that the vehicle's target (as object id) fired artillery: "ArtilleryFired" with the target and the shell
void Vehicle::aiArtilleryFired(int shell)
{
   char a[32];
   char b[32];
   itoa(unk604->getId(), a, 10);
   itoa(shell, b, 10);
   executeVehicleScript(this, 5, &scr36c, idString, "ArtilleryFired", a, b);
}

// 0x479954 (retail name Vehicle::aiArtilleryFire in the header, send_ArtilleryOutOfAmmo in the tables): true when the "ArtilleryOutOfAmmo" event was or is now sent: sent
// once, when no weapon that uses ammunition has any left
bool Vehicle::aiArtilleryFire()
{
   if (outOfAmmoSent)
      return true;
   bool empty = true;
   for (int i = 0; i < weapons->mounts.size(); i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w && w->data->useAmmo && w->ammo > 0)
      {
         empty = false;
         break;
      }
   }
   if (empty)
   {
      outOfAmmoSent = 1;
      executeVehicleScript(this, 3, &scr36c, idString, "ArtilleryOutOfAmmo");
      return true;
   }
   return false;
}

// 0x479da4 (retail name Vehicle::onPreLoad): preloads the vehicle's shapes (a fixed one, the definition's) and, for each weapon of the id list, its shapes, its
// effect's shapes and its sounds
void Vehicle::onPreLoad(SimPreLoadManager *plm)
{
   plm->preLoadTSShape(SimTagDictionary::getString(0x55d16), 0);
   if (def && def->shapeName[0])
      plm->preLoadTSShape(def->shapeName, 0);
   if (weapons)
   {
      WeaponList wl = weapons->sel;
      unsigned char *p = wl.ids;
      for (int i = 0; i < wl.count; i++, p++)
         if (*p)
         {
            WeaponData *wd = findWeaponData(*p);
            if (wd->muzzleShape)
               plm->preLoadTSShape(wd->muzzleShape, 0);
            if (wd->transMuzzleShape)
               plm->preLoadTSShape(wd->transMuzzleShape, 0);
            FxData *fx = (FxData *)Projectile::findDef(wd->projectileId)   /* was sub_4487dc (stand-in), 2026-12-04 */;
            if (fx->shape1)
               plm->preLoadTSShape(fx->shape1, 0);
            if (fx->shape2)
               plm->preLoadTSShape(fx->shape2, 0);
            if (fx->hasSounds)
            {
               if (fx->sound1[0])
                  plm->preLoad(fx->sound1, 0);
               if (fx->sound2[0])
                  plm->preLoad(fx->sound2, 0);
            }
         }
   }
}

// 0x479ed4 (GUESS)
int Vehicle::getUnk1fc()
{
   return unk1fc;
}

// 0x479edc (GUESS name Vehicle::addIgnoredId): adds an object id to the ids the pilot ignores (a known id is left alone; id 0 clears the list); when the id is the
// current target's, an attack order without target is issued to drop it
void Vehicle::addIgnoredId(int id)
{
   for (int *i = ignoreIds.begin(); i != ignoreIds.end(); i++)
      if (id == *i)
         return;
   if (id == 0)
      ignoreIds.clear();
   else
   {
      ignoreIds.push_back(id);
      if (unk604 && id == unk604->getId())
      {
         IssueOrderEvent ev;
         ev.playSound = true;
         ev.order = ORD_Attack;
         ev.targetId = 0;
         ev.param = 0;
         ev.speed = 0;
         processEvent(&ev);
      }
   }
}

// (0x479fbc: Vehicle::sub_479fbc(id), is the swapped twin recon/twins/int/code/EditControl_479fbc.cpp: not written here)

// 0x479ff0 (GUESS name Vehicle::removeIgnoredId)
void Vehicle::removeIgnoredId(int id)
{
   for (int *i = ignoreIds.begin(); i != ignoreIds.end(); i++)
      if (*i == id)
         ignoreIds.erase(i);
}

// 0x47a068 (GUESS name Vehicle::getNetFlags): the net flags: 3 when the global flag is set, else 2 or 1 by bit 2 of the definition's flags, plus 4
int Vehicle::getNetFlags()
{
   int r;
   if (unk6b76ba == 0)
   {
      r = 2;
      if (!(def->flags08 & 2))
         r--;
   }
   else
      r = 3;
   return r | 4;
}

// 0x47a090 (GUESS name Vehicle::clearAmmo): sets the ammunition of every weapon (+0x1a0, +0x1a8) to 0, resets the +0xa04 object and the +0x9c8 object, and on the
// server queues an update
void Vehicle::clearAmmo()
{
   if (weapons)
   {
      for (int i = 0; i < weapons->mounts.size(); i++)
      {
         Weapon *w = weapons->getWeapon(i);
         if (w)
         {
            w->ammo = 0;
            w->charge = 0;   // (was ammo1a8, W-060)
         }
      }
   }
   if (sub0a04.ref.p)
      sub0a04.setLevel(0.0f);
   if (obj9c8.ref)
      obj9c8.sub_54cabc(0.0f);
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      sub_46d208(0x18);
}
