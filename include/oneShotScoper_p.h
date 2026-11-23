// Reconstruction (private header of oneShotScoper*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared OneShotScoper
// is unknown. Every name is a GUESS (confidence 0.3-0.5: nothing in the retail strings or the 1999 scripts names the class; the RTTI name
// "OneShotScoper" is verified, its members are not).
//
// Layout evidence: retail RTTI OneShotScoper 124 B (0x7c), base SimNetObject (104 B = 0x68). Own members 0x68-0x7c, from the constructor 0x458824,
// the destructor 0x4588a4, packUpdate 0x458a48 and unpackUpdate 0x458a80:
//   0x68 SimNetObject *object   the effect object this holder ghosts (the destructor deletes it through its virtual destructor; packUpdate calls
//                               its packUpdate with the holder's arguments; the default constructor 0x458e00 (inline in the class: the create
//                               function of the registration object) stores 0)
//   0x6c Point3F pos            copied from the constructor's second argument (three ints/floats; not read in this file)
//   0x78 int kind               2-bit tag written/read by pack/unpackUpdate (0 SimExplosion, 1 SimExplosionCloud, 2 SimDebris, 3 SimDebrisCloud); the
//                               constructor stores 2 (GUESS: its callers (Turret 0x445c9c, Vehicle 0x474ec0) hand it a SimDebris)
// The class registers itself in a global list while it is in a manager (0x71ee3c, a Vector with the default block size): onAdd appends, onRemove
// removes (swap with the last element); two other files walk the list to put its members in scope of every client (0x41ab38, 0x46e174).
// The holder schedules its own deletion: onAdd posts a message event (type 0x401, message -1) 1/6 s ahead; processEvent answers it with deleteObject.
#ifndef _ONESHOTSCOPER_P_H_
#define _ONESHOTSCOPER_P_H_
#include "simBase.h"
#include "simNetObject.h"
#include "simEv.h"
#include "tVector.h"
#include "bitstream.h"
#include "netGhostManager.h"
#include "simExplosion.h"
#include "simDebris.h"

extern Vector<SimNetObject*> oneShotList;   // 0x71ee3c (GUESS name and element type 0.3; defined in oneShotScoper.cpp)

class OneShotScoper : public SimNetObject
{
public:
   typedef SimNetObject Parent;
   SimNetObject *object;                   // +0x68
   Point3F       pos;                      // +0x6c
   int           kind;                     // +0x78

   static Persistent::TaggedClass<OneShotScoper> t;       // 0x6ba870 (tag 0x111)
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x458a40

   OneShotScoper() { object = 0; }                         // inline in retail (the create function 0x458e00)
   OneShotScoper(SimDebris *obj, const Point3F &p);        // 0x458824 (kind 2; callers: Turret 0x445c9c hands it a SimDebris)
   OneShotScoper(SimDebrisCloud *obj, const Point3F &p);   // 0x458864 (kind 3)
   ~OneShotScoper();                                       // slot 7, 0x4588a4
   bool processEvent(const SimEvent *event);               // slot 8, 0x4588f0
   bool processQuery(SimQuery *query);                     // slot 9, 0x458908
   bool onAdd();                                           // slot 13, 0x458910
   void onRemove();                                        // slot 14, 0x4589ec
   bool onMessageEvent(const SimMessageEvent *ev);         // 0x458a30 (GUESS name 0.3)
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x458a48
   void  unpackUpdate(Net::GhostManager *gm, BitStream *stream);             // slot 26, 0x458a80
};
#endif
