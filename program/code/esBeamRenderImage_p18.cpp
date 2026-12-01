// Reconstruction (partial file p18 of esBeamRenderImage.cpp, retail 1.000 0x492364-0x4929b8: ESBeam::step, 1632 B). Pass 7 (beam7, 2026-11-28).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES (0.2). What the code shows: step(dt) advances the beam clock fec by dt * data->f60, drops
// nodes whose time ran out (advanceNode), updates the ends (stepB), then on the first call after a hit-free step casts the line from the current node's
// start to its end (SimContainer::findLOS, mode 3) in the container 7; every duration the node is passed on (sub_491d64 starts the next node);
// a hit stops the beam (f508), shortens fe8 to the hit distance and calls the hit handler sub_492cf8; at the end a SimMessageEvent 0x401 (time =
// now + (fe4+fe8)/f60 + 0.167) is posted to itself and the server removes it from set 0xc; last the container's bounding box is the box of the two end points.
// sources.py (2026-11-28): SimContainerQuery/SimCollisionInfo/CollisionSurfaceList (Tribes simContainer.h, simCollision.h, m_collision.h: tWorld after the
// 16-byte RVector); same findLOS pattern in vehicle_m2d.cpp / staticShape_p3.cpp; 0x6b9cb0 is Projectile's data (xref 0x44aff0, 0x44b62e): two masks
// 0x01003202 / 0x00003202 (an int[2], GUESS 0.3 for the name), the query's `type` and `detail` are not set by retail.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"
#include <m_box.h>
#include <m_dist.h>

extern int projectileMasks[2];                                  // 0x6b9cb0 (Projectile's data; GUESS 0.3)
extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (as staticShape_p.h)

inline const float &bmMin(const float &a, const float &b) { return a < b ? a : b; }

static inline void postBeamTimer(ESBeam *b, float when)
{
   SimMessageEvent *ev = new SimMessageEvent;
   ev->time = when;
   ev->message = 0;
   b->postEvent(ev, false);
}

// Tribes m_distf (Ml/Inc/m_dist.h) inlined here: same statements as the stand-in helper beamDist(const Point3F *, const Point3F *)
// that stood here until 137th (scripts/inline_helpers.py, score 1.00; placeholder_names.csv)

void ESBeam::step(float dt)
{
   float adv = dt * data->f60;
   fec = adv + fec;
   if (nextNode == curNode && fec > fe8)
      fec = fe8;
   while (fec > data->duration)
   {
      fec -= data->duration;
      advanceNode();
      if (nextNode == curNode && fec > fe8)
      {
         fec = fe8;
         break;
      }
   }
   stepB();
   if (!f508)
   {
      SimContainerQuery query;
      SimCollisionInfo info;
      SimContainer *root = 0;
      root = findObject(manager, 7, root);
      query.id = f9c;
      if (data->b128)
         query.mask = projectileMasks[1];
      else
         query.mask = projectileMasks[0];
      query.box.fMin = nodes[curNode].next;
      fe8 = adv + fe8;
      if (data->f6c <= fe4 + fe8)
         fe8 = data->f6c - fe4;
      while (true)
      {
         stepA();
         query.box.fMax = nodes[curNode].next;
         if (root->findLOS(query, &info, 3))
         {
            f508 = true;
            info.surfaces[0].transform(info.surfaces.tWorld);
            info.surfaces.tWorld.identity();
            fe8 = m_distf(info.surfaces[0].position, nodes[curNode].pos);
            fe8 = bmMin(fe8, data->duration);
            ff0 = fe8 + fe4;
            stepA();
            break;
         }
         if (fe8 < data->duration)
            break;
         query.box.fMin = nodes[curNode].next;
         fe8 -= data->duration;
         fe4 = data->duration + fe4;
         if (SimGame::get()->getManager(SimGame::SERVER) == manager || fe4 != data->duration)
            sub_491d64(&nodes[curNode].next, &nodes[curNode].vel, fe4);
         else
            sub_491d64(&nodes[curNode].next, &pb8, fe4);
      }
      if (data->f6c <= fe4 + fe8)
      {
         f508 = true;
         ff0 = data->f6c;
      }
      if (f508)
      {
         if (info.object)
            sub_492cf8((BeamCollision *)&info);
         float t = (fe4 + fe8) / data->f60 + (manager->getCurrentTime() + 0.167f);
         postBeamTimer(this, t);
         if (SimGame::get()->getManager(SimGame::SERVER) == manager)
            removeFromSet(0xc);
      }
   }
   Box3F box;
   box.fMin = nodes[nextNode].prev;
   Point3F *cn = &nodes[curNode].next;
   if (box.fMin.x > cn->x)
      box.fMin.x = cn->x;
   if (box.fMin.y > cn->y)
      box.fMin.y = cn->y;
   if (box.fMin.z > cn->z)
      box.fMin.z = cn->z;
   box.fMax = nodes[curNode].next;
   Point3F *pn = &nodes[nextNode].prev;
   if (box.fMax.x < pn->x)
      box.fMax.x = pn->x;
   if (box.fMax.y < pn->y)
      box.fMax.y = pn->y;
   if (box.fMax.z < pn->z)
      box.fMax.z = pn->z;
   setBoundingBox(box);
}
