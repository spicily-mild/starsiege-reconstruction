// Reconstruction (partial file x3 of projectile, Starsiege-only): retail 1.000 0x44a428. See projectile.cpp and projectile_p.h.
#include "projectile_p.h"
#include "smokePuff_p.h"

extern float smokeDetail;   // retail 0x6b9cc4 (1.0f; GUESS name 0.2, no declaration known)

// 0x44a428 (virtual slot 57, guess 0.2): leaves a smoke puff at the linear position while the global detail value is positive and
// the next puff time (timeStamp + step) is before the manager's current time. The byte at +0x482 (declared as pad481[1] until the
// header names it; HEADER REQUEST b482) picks the step 0.05 / 0.5 (a stand-in: the puff spacing).
void Projectile::vfunc57()
{
   float step = pad481[1] ? 0.05f : 0.5f;
   if (smokeDetail > 0.0f)
   {
      if (step + 1.0f - smokeDetail + timeStamp < manager->getCurrentTime())
      {
         SmokePuff *puff = new SmokePuff(getLinearPosition(), Point3F(0, 0, 0));
         manager->addObject(puff);
         timeStamp = manager->getCurrentTime();
      }
   }
}
