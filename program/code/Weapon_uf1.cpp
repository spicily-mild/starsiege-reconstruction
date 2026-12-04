// DIFF 93.9% (try_func.py strict), not swappable. Left: retail keeps q in ebp and the render context in edi (one register each, 5-reg frame),
// this build spills/omits the context local (q in edi, context reloaded from q+0x40c three times). Tried: rc as pointer, as reference, srf
// inlined, declaration order of t/rc, count++ split, q cast placement; permuter could not run (the include code/Weapon_z.h is not found in work/perm).
// Reconstruction (160th wg_weapon_a). Retail 1.000 0x497b2c: Weapon::renderQuery (GUESS 0.3; header declares SimQuery*): the muzzle flash render query.
#include "code/Weapon_z.h"
#include "simGame.h"
#include <g_surfac.h>

extern bool softwareTranslucency;   // 0x715ea8

bool Weapon::renderQuery(SimQuery *qq)
{
   SimRenderQueryImage *q = (SimRenderQueryImage *)qq;
   if (!flashActive)
      return false;
   float t = manager->getCurrentTime();
   GFXSurface *srf = q->renderContext->getSurface();
   bool translucent = (srf->getCaps() & 1) || softwareTranslucency;
   if (translucent && data->transMuzzleShape[0] == 0)
      return false;
   if (!translucent && data->muzzleShape[0] == 0)
      return false;
   if (!flashFlag99 || translucent != image.drawTranslucent)
   {
      if (translucent && !image.translucentShape)
         loadFlashShape(data->transMuzzleShape, &image.translucentShape, &image.translucentThread);
      else if (!translucent && !image.nonTranslucentShape)
         loadFlashShape(data->muzzleShape, &image.nonTranslucentShape, &image.nonTranslucentThread);
      image.setTranslucent(translucent);
      flashDuration = image.thread->getSequence().fDuration;
      flashFlag99 = true;
   }
   if (!flashFlag98)
   {
      image.thread->SetPosition(0.0f);
      unk9c = *(int *)&t;
      flashEndTime = t + flashDuration;
      flashFlag98 = true;
   }
   image.transform = *mount->getTransform();
   TMat3F *tm = &image.transform;
   Point3F off;
   m_mul(data->shots[0].fireOffset, *tm, &off);
   tm->p += off;
   tm->flags |= TMat3F::Matrix_HasTranslation;
   if ((SimGame::isPlayback || flashFlag98) && data->faceCamera)
      image.faceCamera(*q->renderContext, true);
   float dt = t - *(float *)&unk9c;
   unk9c = *(int *)&t;
   image.thread->AdvanceTime(dt);
   image.setSortValue(q->renderContext->getCamera());
   q->image[q->count++] = &image;
   return true;
}
