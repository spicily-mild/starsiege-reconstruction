// Reconstruction (partial file rd2 of projectile, Starsiege-only): retail 1.000 0x44998c (wf_proj_a, 153rd). Names are guesses (0.2).
#include "code/projectile_rd.h"
#include <m_mul.h>

// The reply of processQuery 0x495 (as vehicle_m4.h Query495 / AimQuery495): the transform at +4, three vectors; the code reads the one at +0x50
// (retail frame: 0x5c B per query, two of them in separate blocks).
struct ShooterQuery495 : public SimQuery
{
   TMat3F tm;                 // +4
   Point3F v38, v44, v50;     // +0x38, +0x44, +0x50
   ShooterQuery495() { type = 0x495; }
};

// The shooter's class has the mount-position virtual of slot 71 (flyer_p.h getMountPosition, 0x43afd0 in the Flyer); the slots 55-70 are
// placeholders so the call gets the right slot.
class ShooterObj : public SimMovement
{
public:
   virtual void s55(); virtual void s56(); virtual void s57(); virtual void s58(); virtual void s59(); virtual void s60();
   virtual void s61(); virtual void s62(); virtual void s63(); virtual void s64(); virtual void s65(); virtual void s66();
   virtual void s67(); virtual void s68(); virtual void s69(); virtual void s70();
   virtual void getMountPosition(int mount, Point3F *out);   // slot 71
};

// 0x44998c (header guess kill(int, int); really (SimObject *shooter, int mount): sets the shooter this projectile was fired from, watches it
// for deletion and caches its position / velocity (when it is a SimMovement, type bit 0x200) or the 0x495 query position)
// 2026-12-06 (190th, lead, three rounds): 83.8% -> 99.3% strict, same size (481 B). What moved it: `shooter = obj; if (manager) deleteNotify(shooter);`
// (the stored value is forwarded: retail's `mov eax,esi / mov [ebx+0x3f0],eax ... mov edx,eax`), `shooter->getType() & 0x200` on the member with no
// named BitSet32 (mov/add and test-before-store, as Herc 0x49c5b0), `ShooterObj *s` declared INSIDE the if, and the inline Point3F::set(0,0,0) for
// both zeroed points (lea of the member first, three stores through it). LEFT (stop rule): the second query block: retail takes `lea edx,[esp+0x60]`
// BEFORE the constructor's store of 0x495, ours after it (the first block has retail's order in both). Not moved by: a free inline that returns
// shooter, a named `SimQuery *pq = &q`, a cast of shooter (variants f, g, h in work/t190/lead/proj). Order inside a block: a `functional` row.
void Projectile::kill(int a, int b)
{
   SimObject *obj = (SimObject *)a;
   if (data->b108 || b428)
   {
      if (b428 && obj)
      {
         ShooterQuery495 q;
         if (obj->processQuery(&q))
            m_mul(q.v50, q.tm, &p434);
         else
         {
            p434 = ((SimMovement *)obj)->getTransform().p;
         }
      }
      if (manager)
         setMaskBits(2);
      if (b47d)
         clearNotify(shooter);
      if (!obj)
      {
         b47d = false;
         shooter = 0;
      }
      else
      {
         shooter = obj;
         if (manager)
            deleteNotify(shooter);
         f404 = b;
         b47d = true;
         if (shooter->getType() & 0x200)
         {
            ShooterObj *s = (ShooterObj *)shooter;
            b3f4 = true;
            p470 = s->getLinearVelocity();
            s->getMountPosition(f404, &p3f8);
            m_mul(p3f8, s->getTransform(), &p464);
         }
         else
         {
            b3f4 = false;
            p470.set(0.0f, 0.0f, 0.0f);
            ShooterQuery495 q;
            if (shooter->processQuery(&q))
               m_mul(q.v50, q.tm, &p464);
            else
            {
               p464.set(0.0f, 0.0f, 0.0f);
            }
         }
      }
   }
}
