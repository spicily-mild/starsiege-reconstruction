// Reconstruction (wb_droppod 2026-12-03): retail 1.000 0x4adfd4 DropPod::advance, from draft wa_droppod_x2.cpp.
#include "code/dropPod_p.h"
#include "simGame.h"

extern float dropPodSpeed;   // 0x6c9410 (GUESS name 0.2)

void DropPod::advance(bool anim)
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   lastTime = now;
   endPos.x += dropPodSpeed * dir.x * dt;
   endPos.y += dropPodSpeed * dir.y * dt;
   endPos.z += dropPodSpeed * dir.z * dt;
   float dist = m_dot(dir, endPos - startPos);
   if (!flagA && dist >= 0.0f)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager || !(dist <= dropPodSpeed * 0.1f))
         flagA = true;
   }
   if (SimGame::get()->getManager(SimGame::SERVER) == manager && flagB && dist > 50.0f && dropPodSpeed * 1.0f < dist)
      arrived = true;
   if (anim)
   {
      float adt = now - lastAnimTime;
      lastAnimTime = now;
      if (image.thread)
         image.thread->AdvanceTime(adt);
   }
}
