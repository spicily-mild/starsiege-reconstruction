// Reconstruction (part m5c of the Vehicle file A head, Starsiege-only; retail 1.000 0x469530-0x469938; matcher veh10). A copy of the functions of vehicle_m5.cpp (draft, which holds the bounds and the evidence). All names are GUESSES, see vehicle_p.h and vehicle_m5.h.
// Bounds (veh10): file A starts at 0x466f1c, not at the constructor 0x4670f8 and not at 0x4679ec: 0x466ec8/0x466ef4 (44/40 B) are a static constructor/destructor pair of three global Vectors (0x71f434/444/454:
// `Vector(5)` and the dtor 0x402528 each) = the END of the previous file; the data between 0x6c5bd0 and 0x6c5c10 is that file's. 0x466f1c-0x4670f8 are small helper members of Vehicle's embedded classes
// (C44, ProbeA ... sub_466f1c/466f74 in vehicle_p.h) followed by the Vehicle constructor 0x4670f8 (calls the ESDamage ctor 0x462f60 for the embedded Obj234 at +0x234, so ESDamage's vtable user 0x4670f8 is the
// Vehicle constructor: no file boundary). The previous file is the ES plugin/shield file whose data ends before ".dtb" at 0x6c5c10; file A's _DATA begins there with the default-argument literals
// ".dtb .dtf .sae .bay" (headers grdBlock.h, grdFile.h, vehicle_p.h (simAction.h), BayesNet.h in that order, as vehicle_p2a.cpp), then the file's own literals in function order:
// 0x6c5c24 "vehicles\%s" and 0x6c5c30 "training\%s" (findFvhObject 0x467dc8), 0x6c5c3c "squad" (0x468078), 0x6c5c42 "Aux_**" (0x468950), 0x6c5c49 "%s " (0x4692dc), 0x6c5c4d "MissionCleanupGroup",
// 0x6c5c61 "PlayerPSC", 0x6c5c6b "orbitCamera" (0x469fa0), 0x6c5c77 "GhostGroup", 0x6c5c82/0x6c5c89/0x6c5c9a "player", 0x6c5c90 "oldPlayer", 0x6c5ca1 focusCamera("player"); (0x46a654), 0x6c5cb8 "Camera" (0x46a88c).
// A part may end its literals only on a dword: 0x6c5c3c (before "squad") is such a place; "squad" ends at 0x6c5c42, "Aux_**" at 0x6c5c49, "%s " at 0x6c5c4d: those functions (0x468078, 0x468950, 0x4692dc) are unswappable
// as single functions with their literals unless the next literal owner goes in with them (0x4692dc ends at 0x6c5c4d, mid-dword).
// Written (retail order): see the table in recon/notes/reports/veh10_2026-11-21.md. Swapped parts: vehicle_m5a (0x467d54-0x468078), vehicle_m5c (0x469530-0x469938), vehicle_m5d (0x4690b8-0x469174);
// vehicle_m5b (0x468e78, the eye shake) is exact but waits for herc_p1.cpp/herc_p1a.cpp to call it sub_468e78 (they call it vehicleGhostStep).
// Recurring difference (not reproduced): where retail reloads `this->manager` (+0x44) at every use and loads the receiver before the id constant of `manager->findObject(0x15)` (setPowered, sub_468690,
// sub_4693b8, onRemove, onGroupAdd), our bcc32 keeps the manager in a register (esi) across the uses and loads the constant first. getManager(), local copies, casts to SimGroup, 0x15u and the permuter did not move it.
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_m5.h"
#include "BayesNet.h"
#include "PlayerManager.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>
#include "persist.h"
#include "resManager.h"

void sub_489610(SimManager *m, NavMarker *n, PlayerManager::PlayerRep *client, int a);   // 0x489610 (veh10 GUESS 0.2: sends the marker to a client: an ESNavMarkerEvent)

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x469530 (retail name Vehicle::orderChanged, as vehicleOrders.h): drops the marker object at +0xb1c (the order marker)
void Vehicle::orderChanged()
{
   if (markerB1c)
   {
      clearNotify((SimObject *)markerB1c);
      manager->deleteObject((SimObject *)markerB1c);
      markerB1c = 0;
   }
}

// 0x469560 (GUESS 0.2): writes the flag "unk70c is set", its 10 bits (less 0x800) and the 2-bit unk708
void Vehicle::sub_469560(BitStream *stream)
{
   if (stream->writeFlag(unk70c != 0))
   {
      int w = unk70c;
      w -= 0x800;
      stream->writeInt(w, 10);
   }
   stream->writeInt(unk708, 2);
}

// 0x4695b0 (GUESS 0.2): the reader twin of 0x469560; ends with sub_46963c
void Vehicle::sub_4695b0(BitStream *stream)
{
   if (stream->readFlag())
      unk70c = stream->readInt(10) + 0x800;
   else
      unk70c = 0;
   unk708 = stream->readInt(2);
   ((Obj604 *)this)->sub_46963c(unk70c, unk708);
}

// 0x46963c (GUESS 0.2; declared as Obj604::sub_46963c, which vehicle_m3.cpp calls on a vehicle: `this` is a Vehicle): the pilot message of a kind (0 own order, 1 cancel, 2 hold, 3 attack) for a controlling object
// `id`. The server stores the kind and id, flags the update and sets the systems active or not; a client announces the message (with the player's name when id is a player)
void Obj604::sub_46963c(int id, int mode)
{
   char buf[256];
   if (SimGame::get()->getManager(SimGame::SERVER) == asVehicle(this)->getManager())
   {
      asVehicle(this)->unk708 = mode;
      asVehicle(this)->unk70c = id;
      asVehicle(this)->setMaskBits(0x40000);
      if (asVehicle(this)->isFlagged())
      {
         if (mode == 3)
            asVehicle(this)->nav->sub_42d834(true);
         if (asVehicle(this)->flags714 & 0x180)
         {
            switch (mode)
            {
            case 3:
               if (asVehicle(this)->flags714 & 0x80)
                  asVehicle(this)->probe3e4.sub_40e5d0(true, &asVehicle(this)->obj9c8);
               if (asVehicle(this)->flags714 & 0x100)
                  asVehicle(this)->probe3fc.setActive(true, &asVehicle(this)->obj9c8);
               break;
            case 1:
               if (asVehicle(this)->flags714 & 0x80)
                  asVehicle(this)->probe3e4.sub_40e5d0(false, &asVehicle(this)->obj9c8);
               if (asVehicle(this)->flags714 & 0x100)
                  asVehicle(this)->probe3fc.setActive(false, &asVehicle(this)->obj9c8);
               break;
            }
         }
      }
   }
   else if (id != 0 && id != 0x800)
   {
      SimManager *m = asVehicle(this)->getManager();
      dynamic_cast<PlayerManager *>(m->findObject(0x273))->findClient(id);
      int msg = 0;
      switch (mode)
      {
      case 0:
         SimTagDictionary::getString(0x20026);
         if (asVehicle(this)->list31c.size() < 1)
         {
            msg = 0x72c1d;
            asVehicle(this)->unk968 = id;
         }
         break;
      case 1:
         SimTagDictionary::getString(0x20027);
         if (id == asVehicle(this)->unk968)
         {
            asVehicle(this)->unk968 = 0;
            asVehicle(this)->flag964 = 0;
         }
         break;
      case 2:
         SimTagDictionary::getString(0x20028);
         if (!asVehicle(this)->flag964)
         {
            asVehicle(this)->unk968 = id;
            msg = 0x72c1a;
            asVehicle(this)->flag964 = 1;
         }
         break;
      case 3:
         if (asVehicle(this)->timer91c.getElapsed() < 3.0f)
            return;
         asVehicle(this)->timer91c.reset();
         SimTagDictionary::getString(0x20029);
         msg = 0x72c19;
         break;
      }
      asVehicle(this)->announce(msg, 0);
   }
   else
   {
      int msg = 0;
      switch (mode)
      {
      case 0:
         SimTagDictionary::getString(0x2002a);
         if (asVehicle(this)->list31c.size() < 1)
         {
            asVehicle(this)->unk968 = -1;
            msg = 0x72c1d;
         }
         break;
      case 1:
         SimTagDictionary::getString(0x2002b);
         if (id == asVehicle(this)->unk968)
         {
            asVehicle(this)->unk968 = 0;
            asVehicle(this)->flag964 = 0;
         }
         break;
      case 2:
         SimTagDictionary::getString(0x2002c);
         if (!asVehicle(this)->flag964)
         {
            asVehicle(this)->unk968 = -1;
            asVehicle(this)->flag964 = 1;
            msg = 0x72c1a;
         }
         break;
      case 3:
         if (asVehicle(this)->timer91c.getElapsed() < 3.0f)
            return;
         asVehicle(this)->timer91c.reset();
         SimTagDictionary::getString(0x2002d);
         msg = 0x72c19;
         break;
      }
      asVehicle(this)->announce(msg, 0);
   }
}
