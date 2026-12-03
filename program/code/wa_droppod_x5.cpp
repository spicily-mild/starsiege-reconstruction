// Reconstruction (Starsiege-only, wa_droppod run 2026-12-03): retail 1.000 0x4add4c (520 B + 4 B literal 1.0f at 0x4adf50), DropPod::onAdd
// (slot 13). Sets the type bits, clears the four state flags, computes the direction (default vector at 0x6c9400, or the normalised
// start-end difference when +0x128 is set), joins sets 0xc (and 0xd on a client), registers with the ForceScopeHandler (object 0x289,
// range 600.0) on the server and looks up the polled object by name (+0x8c, a SimMovement by retail descriptor 0x4075e8), delete-notifies
// it and sets bit 0x10 of its state word. Layout re-declared locally (wa_droppod_x2.cpp).
#include "fearPlugin_p.h"
#include "simGame.h"
#include "forceScopeHandler_p.h"
#include <simMovement.h>
#include "m_point.h"

extern Point3F dropPodDefaultDir;   // 0x6c9400 (GUESS name 0.2)

struct PolledMove : public SimObject
{
   char pad[0x94 - sizeof(SimObject)];
   char pad2[0x5d4 - 0x94];
   BitSet32 state;                    // +0x5d4
};

struct DropPodAdd : public SimNetObject
{
   char pad4c[0x68 - sizeof(SimNetObject)];
   Point3F startPos;          // +0x68
   Point3F dir;               // +0x74
   Point3F pos;               // +0x80
   const char *carriedName;   // +0x8c
   PolledMove *polled;        // +0x90
   char pad94[0x124 - 0x94];
   bool arrived;              // +0x124
   bool flag125;              // +0x125
   bool flagA;                // +0x126
   bool flagB;                // +0x127
   bool hasEndPos;            // +0x128
   char pad129[0x12c - 0x129];
   float lastTime;            // +0x12c
   float lastAnimTime;        // +0x130
   bool onAdd();
};

bool DropPodAdd::onAdd()
{
   if (!SimNetObject::onAdd())
      return false;
   netFlags.clear(ScopeAlways);
   netFlags.set(Ghostable);
   flag125 = arrived = flagA = flagB = false;
   if (hasEndPos)
   {
      dir = startPos - pos;
      float len = dir.len();
      float inv = 1.0f / len;
      dir *= inv;
   }
   else
      dir = dropPodDefaultDir;
   if (id == 0)
      manager->assignId(this, 0);
   addToSet(0xc);
   if (SimGame::get()->getManager(SimGame::SERVER) != manager)
      addToSet(0xd);
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      ForceScopeHandler::find(manager)->addSquadMember((Vehicle *) this, 600.0f);
      if (carriedName)
      {
         polled = (PolledMove *) dynamic_cast<SimMovement *>(manager->findObject(carriedName));
         if (polled)
         {
            deleteNotify(polled);
            BitSet32 t = polled->getType();
            if (t & 0x8000)
            {
               BitSet32 &st = polled->state;
               st &= ~0x10u;
               st |= 0x10;
            }
         }
      }
      else
         polled = 0;
   }
   lastAnimTime = lastTime = manager->getCurrentTime();
   return true;
}
