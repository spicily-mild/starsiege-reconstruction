// Reconstruction (Starsiege-only; partial file vl2 of the SimCameraOrbit source, retail 1.000 0x40565c-0x4060f4: update, 2712 B). DRAFT, names are GUESSES (0.3); see the report.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>
#include <simContainer.h>
#include <m_mul.h>
#include <math.h>
#include "vehicle_p.h"
#include "playerPacketStream_p.h"
struct OrbitCam : SimCameraOrbit { void orbitMatrix(TMat3F *outp, float dt, SimObjectTransformQuery q); };
SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);

static inline bool tooSmall(float dt) { return dt * dt < 1e-12f; }   // GUESS: an inline of the 1999 source

// 0x40565c
void SimCameraOrbit::update()
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   lastTime = now;
   bool rec = pm && ((PlayerPacketStreamClient *)pm)->isRecording();
   if (!rec || recordOnly)
      updateAxes();
   if (!tooSmall(dt))
   {
      SimObjectTransformQuery q;
      if (!target)
         nextTarget(1);
      if (target)
      {
         target->processQuery(&q);
         focus = q.tmat.p;
         lastMat = q.tmat;
      }
      else
         q.tmat = lastMat;
      accel.x = speed.x * 75.0f;
      accel.y = 1.5f * speed.y * 1.5707963267948966;
      accel.z = speed.z * 1.5707963267948966;
      OrbitCam *oc = (OrbitCam *)this;
      TMat3F mat;
      oc->orbitMatrix(&mat, dt, q);
      float z;
      if (groundHeight(&mat.p, &z))
      {
         z += 1.0f;
         if (!(mat.p.z - 1.75f > z))
         {
            mat.p.z = z + 1.75f;
            mat.flags |= 2;
            Point3F d = mat.p;
            d -= focus;
            float len = d.len();
            if (len > 0.0f)
            {
               float s = (mat.p.z - (focus.z + eyeOffset.z)) / len;
               if (s < -1.0f)
                  s = -1.0f;
               if (s > 1.0f)
                  s = 1.0f;
               elevation = asin(s);
            }
            if (accel.z < 0.0f)
            {
               accel.z = 0;
               accel.y = 0;
            }
            if (speed.z < 0.0f)
               axisC.sub_4843b0(0, 0.25f);
         }
      }
      SimCollisionInfoList list;
      if (!setPosition(mat, &list, false))
      {
         SimCollisionInfo info;
         SimContainerQuery cq;
         cq.id = target ? target->getId() : -1;
         cq.type = -1;
         cq.mask = 0x3200;
         Point3F start = q.tmat.p + eyeOffset;
         Point3F end = mat.p;
         Point3F dir = end - start;
         float l = dir.len();
         float inv = 1.0f / l;
         dir *= inv;
         dir *= 1.75f;
         end += dir;
         cq.box.fMin = start;
         cq.box.fMax = end;
         SimContainer *cont = findObject(manager, 7, (SimContainer *)0);
         if (cont->findLOS(cq, &info, SimCollisionImageQuery::Normal))
         {
            Point3F hit;
            m_mul(info.surfaces[0].position, mat, &hit);
            mat.p = hit - dir;
            Point3F back = start - mat.p;
            dist = back.len();
         }
         setPosition(mat, 0, true);
      }
   }
}
