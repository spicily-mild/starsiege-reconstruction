// Reconstruction (Starsiege-only, wa_droppod run 2026-12-03): retail 1.000 0x4adfd4 (414 B + 16 B of float literals in the code
// segment, 0x4ae174-0x4ae183: 0.0, 0.1, 50.0, 1.0). A DropPod step function (GUESS name advance 0.3): moves pos along dir by the
// manager time delta times a global (0x6c9410, 400.0f, GUESS speed), tests the distance, and advances the shape thread.
// Layout evidence (retail): +0x44 manager (SimObject), +0x68 startPos, +0x74 dir, +0x80 pos, +0x10c thread, +0x124 arrived flag,
// +0x126 flagA, +0x127 flagB, +0x12c lastTime, +0x130 lastAnimTime. The class is re-declared locally (the shared header
// fearPlugin_p.h keeps those bytes as padding; a header request lists the names).
#include "fearPlugin_p.h"
#include "simGame.h"
#include "ts_shapeInst.h"
#include "m_point.h"

extern float dropPodSpeed;   // 0x6c9410 (GUESS name 0.2)

struct DropPodStep : public SimNetObject
{
   char pad4c[0x68 - sizeof(SimNetObject)];
   Point3F startPos;          // +0x68
   Point3F dir;               // +0x74
   Point3F pos;               // +0x80
   char pad8c[0x10c - 0x8c];
   TS::ShapeInstance::Thread *thread;   // +0x10c
   char pad110[0x124 - 0x110];
   bool arrived;              // +0x124
   char pad125;
   bool flagA;                // +0x126
   bool flagB;                // +0x127
   char pad128[0x12c - 0x128];
   float lastTime;            // +0x12c
   float lastAnimTime;        // +0x130
   void advance(bool anim);
};

void DropPodStep::advance(bool anim)
{
   float now = manager->getCurrentTime();
   float dt = now - lastTime;
   lastTime = now;
   pos.x += dropPodSpeed * dir.x * dt;
   pos.y += dropPodSpeed * dir.y * dt;
   pos.z += dropPodSpeed * dir.z * dt;
   float dist = m_dot(dir, pos - startPos);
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
      if (thread)
         thread->AdvanceTime(adt);
   }
}
