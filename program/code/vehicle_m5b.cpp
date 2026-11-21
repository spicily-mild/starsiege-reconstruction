// Reconstruction (part m5b of the Vehicle file A head, Starsiege-only; retail 1.000 0x468e78-0x4690b8; matcher veh10). A copy of the functions of vehicle_m5.cpp (draft, which holds the bounds and the evidence). All names are GUESSES, see vehicle_p.h and vehicle_m5.h.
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
// vehicle_m5b (0x468e78, the eye shake): swapped 2026-11-21 once herc_p1.cpp/herc_p1a.cpp called it sub_468e78 (they called it vehicleGhostStep).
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

// 0x468e78 (GUESS 0.2): the eye shake after a hit: while the hit direction +0x648 is not zero a random kick is made from it and the direction is cleared; the offset +0x654 eases (0.7 old, 0.3 new) toward the kick and moves the eye position +0x4e0 by its change
void sub_468e78(Vehicle *v)
{
   Point3F kick(0, 0, 0);
   if (!vecZero(v->v648))
   {
      kick.x = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.y = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.z = shakeRandom.getFloat(-0.2f, 0.2f);
      kick.x = -v->v648.x * 0.6f + kick.x;
      kick.y = -v->v648.y * 0.6f + kick.y;
      kick.z = -v->v648.z * 0.6f + kick.z;
      v->v648.set(0, 0, 0);
   }
   v->eyePos -= v->v654;
   v->v654.x = 0.3f * kick.x + 0.7f * v->v654.x;
   v->v654.y = 0.3f * kick.y + 0.7f * v->v654.y;
   v->v654.z = 0.3f * kick.z + 0.7f * v->v654.z;
   v->eyePos += v->v654;
}
