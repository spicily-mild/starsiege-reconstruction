// Reconstruction (Starsiege-only, wa_droppod run 2026-12-03): retail 1.000 0x4ae1b4 (308 B). DropPod per-frame function
// (GUESS name tick 0.3; calls advance 0x4adfd4 with anim=false; when the pod has landed (flagA) and not yet triggered (flagB):
// on a client an explosion (tag 0x55c79) at startPos, then the polled object gets a SimObjectTransformEvent with its own transform
// moved to startPos, and its state bit 0x10 at +0x5d4 is cleared if its flag 0x8000 is set; flagB set; deleteObject when arrived).
// Layout re-declared locally as in wa_droppod_x2.cpp; the polled object's +0x94 transform and +0x5d4 state word are from retail.
#include "fearPlugin_p.h"
#include "simGame.h"
#include "simExplosion.h"
#include "simEv.h"

struct PolledObj : public SimObject
{
   char pad[0x94 - sizeof(SimObject)];
   TMat3F transform;                  // +0x94
   char pad2[0x5d4 - 0x94 - sizeof(TMat3F)];
   BitSet32 state;                    // +0x5d4
   BitSet32 &getState() { return state; }
   const TMat3F &getTransform() { return transform; }
};

struct DropPodStep : public SimNetObject
{
   char pad4c[0x68 - sizeof(SimNetObject)];
   Point3F startPos;          // +0x68
   char pad74[0x90 - 0x74];
   PolledObj *polled;         // +0x90
   char pad94[0x124 - 0x94];
   bool arrived;              // +0x124
   char pad125;
   bool flagA;                // +0x126
   bool flagB;                // +0x127
   void advance(bool anim);   // 0x4adfd4
   bool tick();
};

bool DropPodStep::tick()
{
   advance(false);
   if (flagA && !flagB)
   {
      if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      {
         SimExplosion *ex = new SimExplosion(0x55c79, -1);
         ex->setPosition(startPos);
         manager->addObject(ex);
      }
      if (polled)
      {
         SimObjectTransformEvent ev;
         ev.tmat = polled->getTransform();
         ev.tmat.p = startPos;
         polled->processEvent(&ev);
         BitSet32 t = polled->getType();
         if (t & 0x8000)
         {
            BitSet32 &st = polled->state;
            st &= ~0x10u;
         }
      }
      flagB = true;
   }
   if (arrived)
      deleteObject();
   return true;
}
