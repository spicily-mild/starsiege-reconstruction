// Reconstruction (partial file of the Herc float file 2, animation; retail 1.000 0x4a06f4, 916 B). Names GUESSES (0.3).
// The effect of the animation's trigger frames (events 1 and 2 = left/right foot down): a footprint decal in the DustManager's kind pool, a
// dust puff / footprint quad on the terrain (Footprints, made on first use and kept at +0xb34) and the footstep sound (ids 0x70abc, 0x70abd).
// sources.py (2026-12-05): DustManager::get/emit (dustManager.h), Footprints::addQuad (esNavMarker_p.h, its 3rd argument there is `int unused`:
// retail passes the address of the vehicle's transform at +0x94), Sfx::Manager::PlayAt (soundFX.h), Herc::isPlayable (herc_p.h).
// 182nd: exact. What decided it (retail 0x4a06f4): two switches (the event: case 1, 2 = `dec / sub 2 / jb`; the foot state, case 1 written
// before case 0), no dynamic_cast for the terrain (a plain findObject(8)), getSurfaceInfo takes pos itself, the footprint position is
// `surf.position + origin` (Point3F::operator+, a temporary then the named copy), no local for `this` as HercFp, and emit's 4th argument
// is a float (pushed from memory; dustManager.h changed to float, emit's only caller). The loop is the plain `i < count`.
#include "hercf_w10_p.h"
#include "dustManager.h"
#include "soundFX.h"
#include "simTerrain.h"
#include <math.h>

// esNavMarker_p.h (the full Footprints, 0x104 B) clashes with herc_p.h (as herc_qa.cpp notes): only what this function uses, at the real size.
class Footprints : public SimContainer
{
public:
   char body[0x104 - 0x94];
   Footprints(int tag, float a, float b);                                          // 0x489a10
   void addQuad(Point3F *pos, Point3F *dir, CollisionSurface *surf);               // 0x489c84 (signature as esNavMarker_p.h since the 188th)
   static float fade;                                                              // 0x6c6e34
};

extern float smokeDetail;   // retail 0x6b9cc4 (1.0f; GUESS name 0.2, as projectile_x3.cpp)

void HercF10::sub_4a06f4()
{
   int frames[10];
   int count = obj594->findTriggerFrames(frames, 10, false);
   for (int i = 0; i < count; i++)
   {
      switch (frames[i])
      {
         case 1:
         case 2:
         {
            if (((HercFp *)this)->tCe8 >= 3.0f)
               break;
            switch (((HercFp *)this)->state)
            {
               case 1:
                  Sfx::Manager::PlayAt(manager, 0x70abd, xform, Point3F(0, 0, 0));
                  break;
               case 0:
               {
                  if (isPlayable() && !flags5d4.test(0x20) && smokeDetail > 0.3f && ((HercFp *)this)->dustKind >= 0)
                  {
                     DustManager *dust = DustManager::get(manager);
                     if (dust)
                     {
                        Point3F pos;
                        sub_471f70(frames[i] == 1 ? 10 : 11, &pos, 0);
                        pos.z -= 0.5f;
                        dust->emit(pos, ((HercFp *)this)->dustKind, ((ImgFp *)image)->f230);
                     }
                  }
                  if (isPlayable() && Footprints::fade > 0.0001f)
                  {
                     int part = frames[i] == 1 ? 10 : 11;
                     if (!unkB34)
                     {
                        Box3F box;
                        sub_4721e4(part, &box);
                        float dx = box.fMax.x - box.fMin.x;
                        float dy = box.fMax.y - box.fMin.y;
                        unkB34 = new Footprints(((DefFp *)def)->footprintTag, dx, dy);
                        manager->addObject(unkB34);
                        deleteNotify(unkB34);
                     }
                     Point3F pos;
                     sub_471f70(part, &pos, 0);
                     if (!((HercFp *)this)->terrain)
                        ((HercFp *)this)->terrain = (SimTerrain *)manager->findObject(8);
                     if (((HercFp *)this)->terrain)
                     {
                        CollisionSurface surf;
                        if (((HercFp *)this)->terrain->getSurfaceInfo(pos, &surf))
                        {
                           Point3F q2 = surf.position + ((TerrV *)((HercFp *)this)->terrain)->origin;
                           if (fabs(q2.z - getTransform().p.z) < 5.0f)
                              ((Footprints *)unkB34)->addQuad(&q2, &surf.normal, (CollisionSurface *)&getTransform());
                        }
                     }
                  }
                  Sfx::Manager::PlayAt(manager, 0x70abc, xform, Point3F(0, 0, 0));
                  break;
               }
            }
            break;
         }
      }
   }
}
