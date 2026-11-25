// Reconstruction (private header of vehicle_m1*.cpp = the part of the Vehicle file A between 0x4728fc and 0x475220; nothing else includes it). Everything here is a
// GUESS (0.2-0.3) read off the retail 1.000 code at the offsets named; real names only where retail RTTI gives them (ChatEvent, ESDestroyEvent, ESRegenEvent).
#ifndef _VEHICLE_M_H_
#define _VEHICLE_M_H_
#include "vehicle_p.h"
#include <simdebris.h>
#include "simDamageEv.h"
// retail RTTI ChatEvent (648 B, base SimEvent, vtable 0x6e8e60; the constructor 0x557654 is a real function): the fields are read off it and off 0x474d98 (veh6 GUESS 0.2)
struct ChatEvent : public SimEvent
{
   int  senderId;            // +0x20
   int  senderId2;           // +0x24
   char team;                // +0x28
   char pad29[3];
   int  tag;                 // +0x2c (0x6f158 for the vehicle announcements)
   int  msg;                 // +0x30
   char name[0x41];          // +0x34
   char text[0x201];         // +0x75
   char pad276[6];           // +0x276
   int  extra[3];            // +0x27c
   ChatEvent();              // 0x557654
};
// the object with id 0x287 that queues chat events (retail RTTI ChatScheduler; 0x558f2c; GUESS 0.2)
struct ChatScheduler : public SimObject { void sub_558f2c(ChatEvent *ev); };
void sub_46704c(SimManager *m, int client, int tag, const char *text, int msg);   // 0x46704c (veh6 GUESS 0.2: sends a message id with a text to a client)
// retail RTTI ESRegenEvent (36 B, base SimEvent, vtable 0x6c623c; pack/unpack 0x4836f0/0x4836c0 are in file C): tells a client that a part of the vehicle was regenerated (veh6 GUESS 0.3)
class ESRegenEvent : public SimEvent
{
public:
   unsigned char part;       // +0x20
   ESRegenEvent() { type = 0x466; }
   DECLARE_PERSISTENT(ESRegenEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};
// retail RTTI ESDestroyEvent (60 B, vtable 0x6c6270; pack/unpack 0x4834ec/0x483410 are in file C): a part was destroyed; carries two vectors (veh6 GUESS 0.3)
class ESDestroyEvent : public SimEvent
{
public:
   unsigned char part;       // +0x20
   Point3F       v24;        // +0x24
   Point3F       v30;        // +0x30
   ESDestroyEvent() { type = 0x453; }
   DECLARE_PERSISTENT(ESDestroyEvent);
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bstream);
};
struct Obj9c8Target { char pad[0xc0]; float f0c0; };   // what Obj9c8::ref points to (veh6 GUESS 0.2: a float at +0xc0, the damage of the destruction blast)
extern int ssDamageTable;                                                              // 0x6b9cc0 (as staticShape_p.h)
void ssRadiusDamage(const Point3F *pos, const Point3F &dir, int table, float r2, float r1, SimDamageEvent *ev, int src, SimManager *m);   // 0x44bec8 (as staticShape_p.h)
// retail RTTI ChannelEvent (44 B, base SimEvent, vtable 0x6e8e2c, type 0x46c; the constructor 0x557c34 is a real function; GUESS 0.2)
struct ChannelEvent : public SimEvent
{
   int  senderId;            // +0x20
   int  kind;                // +0x24
   char flag28;              // +0x28 (set to 1 by the constructor)
   char flag29;              // +0x29 (3)
   char pad2a[2];
   ChannelEvent();           // 0x557c34
};
struct ShakeObj { char pad00[0x50]; int mode50; Point3F v54; float f60; float f64; };   // what 0x45920c returns (veh6 GUESS 0.1: a camera/effect state object: +0x50 mode, +0x54 a vector, +0x60/+0x64 floats)
ShakeObj *sub_45920c(SimManager *m);              // 0x45920c (veh6 GUESS 0.1)
void sub_40741c(SimManager *m, int controlType, int tgt);   // 0x40741c (veh6 GUESS 0.1)
// typed views of the status references inside the embedded objects at Vehicle +0x9c8 (+0x20) and +0x374 (+0x24): retail calls an inline member on the sub-object (veh6 GUESS 0.2)
struct SysStatus20 { char pad00[0x20]; Sub04 *rec; bool ok() { bool r; if (rec != 0 && rec->f20 == 0) r = false; else r = true; return r; } };
struct SysStatus24 { char pad00[0x24]; Sub04 *rec; bool ok() { bool r; if (rec != 0 && rec->f20 == 0) r = false; else r = true; return r; } };
#include <SimPartDebris.h>
struct Obj275 : public SimObject { void sub_45990c(Vehicle *v); void sub_459560(); /* 0x459560 (veh10 GUESS 0.1) */ };   // 0x45990c (veh6 GUESS 0.1: the object with id 0x275)
extern SimDebrisPartInfo vehPartInfoA[];   // 0x6c5b20 (veh6: a table of 0x18-byte SimDebrisPartInfo entries in the data of the Vehicle file A; entry 0: id 0x5dfec, mass 150, radius 5, p 0.1)
extern float debrisDetail;                 // 0x716464 (veh6 GUESS 0.2: a global float 1.0 that scales the probabilities)
// the 0x7c-byte SimNetObject at 0x458824 (retail vtable 0x6baa60) that follows a piece of debris: +0x68 the debris, +0x6c a position, +0x78 a mode (2); GUESS 0.2
class DebrisTracker : public SimNetObject
{
public:
   char data[0x7c - 0x68];
   DebrisTracker(SimObject *debris, const Point3F *pos);   // 0x458824
};
char sub_482b68(float *out, TMat3F *xf, ESShapeInstance *shape, SimObject *root);   // 0x482b68 (veh6 GUESS 0.2: the lighting coefficient of a piece of debris from the vehicle's shape)
#endif
