// Reconstruction (draft, not swappable yet: DIFF at the stop rule; the second part of the hole 0x482b68-0x483148 of the VehicleRenderImage file: vriGroundProbe 0x482e10-0x483148, 824 B). All names are GUESSES.
// State: 71.8% similar (funcdiff.py) after two rounds. First difference: retail's frame is 4 B larger below the SimCollisionInfo (add esp,-0xec): the lighting UInt16 and the float light share [esp+0]
// (disjoint branches), a type copy sits at [esp+4], the material list pointer [esp+8] and the index [esp+0xc] are spilled and reloaded twice (an inline getMaterial with spilled this/index), the interior's
// material number [esp+0x14] is a spilled local too. Tried: named locals (unsigned idx, TSMaterialList *ml, int mi), a const reference, one expression chain, light at function scope.
// The query is the same as in sub_482b68; retail reads the light scale as 0.8f*scale + 0.2 (a double literal at 0x48313c) * light.
#include "vehicleRenderImage_w15_p.h"
#include <grdFile.h>
#include <simTerrain.h>
#include <simContainer.h>
#include <simInteriorShape.h>
#include <itrinstance.h>
#include <m_collision.h>
#include <simCollision.h>

// 0x482e10 (GUESS 0.2): the ground probe of the render image: smooths the image's scale (+0x230) toward the lighting under the shape; with the flag at +0x238 it also takes the surface
// material of the ground (terrain or interior) as the vehicle's skin (setSkin) and its colour from the 4-4-4 lighting; drops the skin again when the probe finds none
void vriGroundProbe(VehicleRenderImage *img)
{
   bool wasSkinned = img->skinned;
   img->skinned = false;
   if (img->flag238)
   {
      UInt16 lighting;
      SimCollisionInfo info;
      SimContainerQuery query;
      query.id = -1;
      query.type = -1;
      query.mask = 0x2002;
      Point3F p;
      m_mul(img->esShape->getShape().fCenter, *(TMat3F *)((char *)img + 0x58), &p);
      query.box.fMin = p;
      query.box.fMax = p;
      query.box.fMax.z -= 100.0f;
      if (((SimContainer *)img->root)->findLOS(query, &info, 2))
      {
         TS::Material *mat = 0;
         UInt16 lighting;
         if (info.object->getType() & 2)
         {
            SimTerrain *ted = (SimTerrain *)info.object;
            GridBlock::Material *gm = ted->getGridFile()->getMaterial((const Point2F &)info.surfaces[0].position);
            if (gm)
            {
               unsigned idx = gm->index;
               const TSMaterialList &ml = *ted->getGridFile()->getMaterialList();
               mat = (TS::Material *)&ml.getMaterial(idx);
               ted->getGridFile()->getLighting((const Point2F &)info.surfaces[0].position, lighting);
            }
         }
         else if ((info.object->getType() & 0x2000) && info.object)
         {
            SimInteriorShape *itr = (SimInteriorShape *)info.object;
            if (itr->getInstance()->getSurfaceInfo(info.surfaces[0], &lighting))
            {
               int mi = info.surfaces[0].material;
               mat = (TS::Material *)&itr->getInstance()->getMaterialList()->getMaterial(mi);
            }
         }
         if (mat)
            img->skinned = img->setSkin(*mat, wasSkinned);
         if (img->skinned)
         {
            img->skinColor.x = float(lighting & 0xf00) / 3840.0f;
            img->skinColor.y = float(lighting & 0xf0) / 240.0f;
            img->skinColor.z = float(lighting & 0xf) / 15.0f;
         }
      }
   }
   else
   {
      float light;
      if (sub_482b68(&light, (TMat3F *)((char *)img + 0x58), img->esShape, (SimObject *)img->root))
         img->scale = 0.8f * img->scale + 0.2 * light;
   }
   if (!img->skinned && wasSkinned)
      img->clearSkin();
}
