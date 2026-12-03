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
         ShooterObj *s = (ShooterObj *)obj;
         shooter = s;
         if (manager)
            deleteNotify(s);
         f404 = b;
         b47d = true;
         s = (ShooterObj *)shooter;
         BitSet32 ty = s->getType();
         if (ty.test(0x200))
         {
            b3f4 = true;
            p470 = s->getLinearVelocity();
            s->getMountPosition(f404, &p3f8);
            m_mul(p3f8, s->getTransform(), &p464);
         }
         else
         {
            b3f4 = false;
            p470.x = 0.0f; p470.y = 0.0f; p470.z = 0.0f;
            ShooterQuery495 q;
            if (shooter->processQuery(&q))
               m_mul(q.v50, q.tm, &p464);
            else
            {
               p464.x = 0.0f; p464.y = 0.0f; p464.z = 0.0f;
            }
         }
      }
   }
}
