// Reconstruction (partial file of the Herc float file 1; retail 1.000 0x49e22c, 1,160 B). Names GUESSES (0.3).
// The ground test of a step (the Herc has no Tank twin: Tank's 0x432e54 does a different probe): the height above the terrain surface and above
// the first thing a vertical line of sight through the container hits (mask 0x2000), a correction of the position when below ground, the state
// change walk <-> fall (8 = falling: when the fall would last at least a second), and the footstep kind (+0xd18) of the material under the Herc.
// STATE: DIFF 72.0% (funcdiff.py; port_file UNPLACED, 1220 B vs 1156): the frame is 0x1bc vs 0x1a8 and retail keeps `this` in esi, the terrain in ebx (mine:
// this in ebx and esi, terrain in edi, an ebp); the query box is filled from separate Point2F-like temporaries (retail copies x,y of pos to 0x14/0x18 for fMax and
// 0x1c/0x20 for fMin, then stores the components one by one), mine copies the three dwords through a pointer. Tried: Point3F ctor temporaries, component stores.
// Pattern of Projectile::probeTerrain (projectile_rd1.cpp).
#include "hercf_w9_p.h"
#include <simContainer.h>
#include <simCollision.h>
#include <simTerrain.h>
#include <m_mul.h>
#include <m_point.h>
#include <m_base.h>

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (as flyer_vg1.cpp)
void sub_49f438(Herc *self, bool restart);   // 0x49f438 (hercf_w10_p1.cpp)

void HercF9::sub_49e22c()
{
   HercT *h = (HercT *)this;
   SimTerrain *terr = h->terrain;
   if (terr)
   {
      float groundZ = -1e30f;
      Point3F pos = getTransform().p;
      CollisionSurface surf;
      if (terr->getSurfaceInfo(Point2F(pos.x, pos.y), &surf))
         groundZ = surf.position.z;
      h->fallHeight = pos.z - groundZ;
      SimCollisionInfo info;
      SimContainerQuery query;
      query.id = -1;
      query.type = -1;
      query.mask = 0x2000;
      query.box.fMax = Point3F(pos.x, pos.y, -999.0f);
      Point3F top(pos.x, pos.y, pos.z + ((DefV *)def)->f198);
      query.box.fMin = top;
      float hit = -1e30f;
      bool ok = false;
      SimContainer *root = findObject(manager, 7, 0);
      if (root->findLOS(query, &info, 2))
      {
         Point3F w;
         m_mul(info.surfaces[0].position, info.surfaces.tWorld, &w);
         hit = w.z;
         if (hit > groundZ)
            h->fallHeight = pos.z - hit;
         ok = true;
      }
      if (pos.z < hit)
      {
         pos.z = hit + 0.001f;
         h->fallHeight = pos.z - hit;
         h->cE4 = 0;
      }
      else if (pos.z < groundZ && !ok)
      {
         pos.z = groundZ + 0.001f;
         h->fallHeight = 0.0f;
         h->cE4 = 0;
      }
      bool air = h->fallHeight > 0.5f && !contact && !h->c2c;
      if (air)
      {
         Point3F probe = pos;
         probe.z = pos.z - 1.0f;
         SimMovement::MovementInfo mi;
         flags.clear(2);
         getImageList(probe, &mi.imageList);
         SimCollisionImage *img = getSelfImage();
         ((TMat3F &)img->transform).p.z -= 1.0f;
         if (!testImage(img, &mi))
            air = false;
         flags.set(2);
      }
      if (unkC54 == 8)
      {
         if (!air)
         {
            unkC58 = 9;
            float z = pos.z;
            sub_49f438(this, true);
            pos.z = z;
         }
      }
      else if (air)
      {
         float t = (-2.0f * h->fallHeight) / terr->getContainerProperties().gravity.z;
         if (t > 0.0f)
         {
            if (m_sqrtf(t) >= 1.0f)
            {
               unkC58 = 8;
               sub_49f438(this, true);
            }
         }
      }
      h->surfKind = -1;
      MatTable *tab = 0;
      if (terr)
      {
         TerrLink **lk = ((TerrM *)terr)->link;
         tab = *lk ? (*lk)->tab14 : 0;
      }
      if (tab)
      {
         Point2F p2(pos.x, pos.y);
         GridBlock::Material *mat = terr->getMaterial(p2);
         if (mat)
            h->surfKind = tab->entries[((unsigned char *)mat)[1] + tab->base].kind;
      }
   }
}
