// Reconstruction (draft, NOT swapped; retail 1.000 0x4400a0-0x4403b8: two Flyer members that feed the tracker object at Flyer +0xce4). Names are GUESSES (0.2),
// see flyer_q.h (a private copy of flyer_p.h with the members/fields these two functions need: the lead merges it into flyer_p.h).
// 0x4400a0 sub_4400a0: strict 76.1% (try_func), -S 98.2%: only the register choice differs (retail keeps `this` in ebx and the event in esi; ours the reverse).
// 0x440234 sub_440234: strict 88.0% (try_func), -S 98.3%: same register swap (retail `mov ebx,eax` first, the found object in esi). Both are `functional` candidates
//   (the -S compare is not "identical after normalisation": the prologue order differs). Tried: declaration order, a temp for the set member, cases with own breaks
//   (needed: retail does not merge cases 1/2), the temporary Point3F as call argument (needed), scalar math instead of operators (needed: no 0x2c copy).
// Call 0x4ad0c8 is Vehicle::nearestGroupMember (vehicleOrders.h's Vehicle): stand-in free function sub_4ad0c8(Vehicle*, SimSet*) here.
#include "flyer_p.h"   // was code/flyer_qg.h (merged into flyer_p.h, 154th R15)

// 0x440234 (GUESS 0.2: the vehicle picks a point to look at: a member of the group named by the order, else a random point 250 m away)
void Flyer::sub_440234(unsigned id)
{
   float x, y, z, len, inv;
   Point3F p, d;
   SimObject *obj = manager->findObject(id);
   if (obj)
   {
      SimSet *set = dynamic_cast<SimSet *>(obj);
      if (set)
      {
         int i = sub_4ad0c8(this, set);
         if (i == -1)
            obj = (*set)[i];
         else
            obj = 0;
      }
      p.set(0, 0, 0);
      notifyCE4.sub_43fc88(obj, &p);
   }
   else
   {
      x = globalRandom.getFloat();
      y = globalRandom.getFloat();
      z = globalRandom.getFloat();
      d.x = x;
      d.y = y;
      d.z = z;
      len = m_Point3F_len(&d);
      inv = 250.0f / len;
      const Point3F &q = getTransform().p;
      d.x = inv * d.x;
      d.y = inv * d.y;
      d.z = inv * d.z;
      d.x = q.x + d.x;
      d.y = q.y + d.y;
      d.z = q.z + d.z;
      notifyCE4.sub_43fc88(0, &d);
   }
}

// the event this handler reads (GUESS 0.2 layout from 0x4400a0: kind at +0x24, a value at +0x28, two more at +0x2c/+0x30)
struct FlyerCmdEvent { char pad00[0x24]; unsigned kind; unsigned a28; int a2c; int a30; };

// 0x4400a0 (processEvent's last case; GUESS 0.2: a command event for the vehicle's tracker)
bool Flyer::sub_4400a0(const SimEvent *ev)
{
   const FlyerCmdEvent *e = (const FlyerCmdEvent *)ev;
   switch (e->kind)
   {
   case 0x80000000:
      notifyCE4.sub_43ff4c();
      break;
   case 4:
      if (e->a2c == 0)
         notifyCE4.sub_43fc88(manager->findObject(e->a28), &Point3F(0, 0, 0));
      else
      {
         const Point3F *pp = (const Point3F *)e->a2c;
         notifyCE4.sub_43fc88(manager->findObject(e->a28), pp);
      }
      break;
   case 0x10:
      modeD1c = e->a30;
      if (modeD1c > 2)
         modeD1c = 2;
      else if (modeD1c < 0)
         modeD1c = 0;
      break;
   case 0x80:
      fD24 = (float)e->a2c;
      fD28 = (float)e->a30;
      break;
   case 0x100:
      flagD21 = e->a30 != 0;
      break;
   case 0x20:
      sub_440234(e->a28);
      break;
   case 0x10000000:
      notifyCE4.sub_43ff3c();
      break;
   case 1:
      break;
   case 2:
      break;
   case 8:
      break;
   case 0x4000000:
      break;
   case 0x8000000:
      break;
   case 0x20000000:
      break;
   case 0x40000000:
      break;
   }
   return false;
}
