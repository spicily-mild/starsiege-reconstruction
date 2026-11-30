// Reconstruction (private header of esNavMarker*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared ESNavMarker,
// ESNavMarkerEvent and Footprints is unknown. Every name is a GUESS (confidence 0.3-0.5) unless a retail string or the Tribes class gives it.
//
// ESNavMarker (retail RTTI 556 B = 0x22c, base SimMarker; Tribes SimMarker ends at 0x194, class_layout.py). Own members 0x194-0x22c, from the
// constructor 0x48840c, onAdd 0x4884c4, onSimRenderQueryImage 0x48868c, inspectRead/Write 0x488f2c/0x48904c, pack/unpackUpdate, read/write:
//   0x194 uchar navType     the kind of the marker, a side code 0xf0..0xf3 (ctor 0xf0; read 0x489250 converts an old value with 0x4194f0)
//   0x195 uchar teamMask    which teams see it, bits 1/2/4/8, 0xf = all (ctor 0xf; sent as a 4-bit int)
//   0x198 int   markerId    index in the object list: onAdd gives the last marker's id + 1 (0 for the first); -1 until then
//   0x19c char  label[81]   the label text (an Inspect IString: 0x488e58 copies at most 79 characters)
//   0x1f0 char *name        = label, or the string of the tag nameTag (read 0x489250, inspectRead)
//   0x1f4 int   nameTag     a SimTagDictionary id (written by write(), edited as "IDNAV_*" tag in the inspector)
//   0x1f8 bool  dirty       set by every change (event 0x405, unpackUpdate, read): the render query rebuilds the rotation
//   0x1fc RMat3F rot        (40 B, to 0x224) the marker's own spin: render query 0x48868c builds it from a heading and m_mul()s it into the transform
//   0x224 bool  enabled     (ctor 1; sent as a flag; the list functions skip a disabled marker)
//   0x228 float lastTime    the manager's time of the last thread update (0x4885a8)
// Evidence for the class name and its role: the 1999 script RegisterObjects.cs registers it in the mission editor as `MissionRegObject("Mission Logic",
// "Navigation Point", MissionCreateObject, navigationMarker, ESNavMarker)`; getDefaultShape returns 351510 = IDDTS_NAVMARKER = "xNavPoint.dts" (Sim.Strings.cs);
// the persistence tag is 'ESNM' (tables/mission_classes.csv). The inspector filter "IDNAV_*" (retail string) names the label tags.
// The marker list is the SimSet of the manager with id 0x277 (made by the first marker's onAdd); markers are ordered by markerId.
// Statics (retail data 0x6c6b74-0x6c6b7c, then the two TaggedClass objects): version 4, editing 0, lastNavId -1.
#ifndef _ESNAVMARKER_P_H_
#define _ESNAVMARKER_P_H_
#include <simBase.h>
#include <simMarker.h>
#include <simEvDcl.h>
#include <netPacketStream.h>
#include <netGhostManager.h>
#include <simTagDictionary.h>
#include <m_mat3.h>
#include <simRenderGrp.h>
#include <simContainer.h>
#include <resManager.h>
#include <simResource.h>
#include <g_bitmap.h>
#include <g_surfac.h>
#include <simEv.h>
#include "bitstream.h"
#include "streamio.h"
#include "persist.h"
#include "inspect.h"

// inspector descriptors (GUESS names; ids from the code: 0x61ab0, 0x61aa3, 0x61aa4, 0x61ad5)
enum NavInspectIds { IDNAV_TAG = 400048, IDNAV_KIND = 400035, IDNAV_TEAM = 400036, IDNAV_ENABLED = 400085 };
enum NavSimIds { ESNavMarkerSetId = 0x277, PlayerPacketStreamClientId = 0x27c, HudManagerId = 0x28b };
#define ESNavMarkerEventType 0x46b

extern SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *);   // 0x407854 (as herc_p2.cpp: a container of the manager, by id; GUESS 0.2)

// other files (retail 0x419xxx, delinked; names as in staticShape_p.h / vehicle_m5.h, GUESS)
// STAND-IN, kept for unswapped drafts only: the object is gSaveGame.flag16f0 (0x74c16c+0x16f0), SaveGame.h; swapped files use that (2026-11-27, job B).
extern bool hudExtra;                                   // 0x74d85c
extern char hostileMask[];                              // 0x71e074 (named as vehicle_p.h does)
int  sub_4194c4(char team);                             // 0x4194c4 (named as vehicle_p.h does: 1, 2, 4, 8 -> 0..3, else -1)
extern unsigned char sub_419514(int index);             // 0x419514 (GUESS 0.3: inspector choice -> side code)
extern char sub_419534(char kind);                      // 0x419534 (side code -> side bit)
extern unsigned char sub_4194f0(unsigned char team);    // 0x4194f0 (old marker kind -> side code)

#ifndef _VEHICLE_P_H_   // stand-in skipped where the real Vehicle (vehicle_p.h) is in scope (vehicle_m5f.cpp, 2026-11-30; W-058)
class Vehicle : public SimNetObject                    // only the call 0x46fca4 (PlayerManager.cpp: GUESS 0.2); retail Vehicle is a SimNetObject (0x68 B base)
{
public:
   int  sub_46fca4(int viewerTeam);                     // 0x46fca4 (named as vehicle_p.h does; returns a name string, GUESS 0.2)
};
#endif
class PlayerPacketStreamClient : public SimObject      // retail RTTI name (class of the object with id 0x27c); only the pointer at +0x68 is used (GUESS 0.3: the vehicle it controls)
{
public:
   char pad[0x68 - sizeof(SimObject)];
   Vehicle *vehicle;
};
#ifndef _HUDMANAGER_P_H_   // as above: the real one is hudManager_p.h (W-058)
namespace SimGui
{
class HudManager : public SimObject                    // retail RTTI name (object id 0x28b, 648 B); only the pointer at +0x270 is tested
{
public:
   char pad[0x270 - sizeof(SimObject)];
   void *f270;
};
}
#endif

class ESNavMarker : public SimMarker
{
public:
   typedef SimMarker Parent;
   unsigned char navType;     // +0x194
   unsigned char teamMask;    // +0x195
   char pad196[2];
   int  markerId;             // +0x198
   char label[81];            // +0x19c
   char pad1ed[3];
   const char *name;          // +0x1f0
   Int32 nameTag;             // +0x1f4
   bool dirty;                // +0x1f8
   char pad1f9[3];
   RMat3F rot;                // +0x1fc
   bool enabled;              // +0x224
   char pad225[3];
   float lastTime;            // +0x228

   static Int32 version;      // 0x6c6b74
   static bool editing;       // 0x6c6b78
   DECLARE_PERSISTENT(ESNavMarker);   // t 0x6c6b80, getClass slot 5 0x489138

   ESNavMarker();                                       // 0x48840c
   ~ESNavMarker();                                      // slot 7, 0x48846c
   bool onAdd();                                        // slot 13, 0x4884c4
   void onRemove();                                     // slot 14, 0x4885a0
   void sub_4885a8(bool on);                            // 0x4885a8
   virtual void shapeOn();                              // slot 52, 0x48861c
   virtual Int32 getDefaultShape() { return 0x55d16; /* 351510 = IDDTS_NAVMARKER, "xNavPoint.dts" */ }  // slot 45, 0x4899b8 (inline in the 1999 header: emitted at the end of the file, like the Tank file A's inline virtuals)
   bool onSimRenderQueryImage(SimRenderQueryImage *q);  // slot 48, 0x48868c
   bool processEvent(const SimEvent *event);            // slot 8, 0x488a80
   static int indexOfId(int id, SimSet *set);           // 0x488a98
   static ESNavMarker *findEnabled(int id, SimManager *m);                // 0x488b1c
   static SimObject *findByName(const char *objName, SimManager *m);     // 0x488b60
   bool sub_488bd0(unsigned char team, SimManager *m);                    // 0x488bd0
   static int nextId(int id, unsigned char team, SimManager *m);          // 0x488cb0
   static int prevId(int id, unsigned char team, SimManager *m);          // 0x488d7c
   void setEnabled(bool on);                            // 0x488e48 (retail table name Vehicle::onESNavMarkerEvent)
   void setLabel(const char *text);                     // 0x488e58
   void setNavType(unsigned char v);                    // 0x488ed0
   void setTeamMask(unsigned char v);                   // 0x488ee0
   bool onSimEditEvent(const SimEditEvent *event);      // slot 50, 0x488ef0
   void inspectRead(Inspect *insp);                     // slot 11, 0x488f2c
   void inspectWrite(Inspect *insp);                    // slot 12, 0x48904c
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x489140
   void unpackUpdate(Net::GhostManager *gm, BitStream *stream);              // slot 26, 0x4891b4
   Persistent::Base::Error read(StreamIO &sio, int a, int b);                // slot 0, 0x489250
   Persistent::Base::Error write(StreamIO &sio, int a, int b);               // slot 1, 0x489388
};

class ESNavMarkerEvent : public SimEvent
{
public:
   bool enabled;              // +0x20
   char pad21[3];
   ESNavMarker *marker;       // +0x24 (sent as a ghost index)
   static int lastMarkerId;   // 0x6c6b7c
   DECLARE_PERSISTENT(ESNavMarkerEvent);   // t 0x6c6c18, getClass 0x48946c
   ESNavMarkerEvent() { type = ESNavMarkerEventType; enabled = true; }
   static void post(SimObject *to, ESNavMarker *marker, int *managerId, bool enabled);   // 0x489610
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);     // 0x489474
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);   // 0x4894c4
};

// ---- Footprints (the second 1999 file, retail 0x489a10-0x48b5a8) ---------------------------------------------------------------------
// Footprints: retail RTTI name, base SimContainer (Tribes layout: 0x94 B, class_layout.py), size 0x104 (the caller 0x4a08c5 allocates 0x104).
// A trail of ground-hugging textured quads (footprints / tracks laid by a vehicle's ESPluginInstance, constructor caller 0x4a08f0): a ring buffer
// of quads (four corner Vectors of Point3F, one index per quad) with one bounding Box3F per eight quads; the whole trail is one container object
// whose bounding box is the union of the live quads. All names are GUESSES (0.3-0.4) read off the code.
//   0x94  Image *image         the render image (made in onAdd, deleted in the destructor)
//   0x98  int tag              the SimTagDictionary resource tag of the footprint bitmap (constructor argument)
//   0x9c  Resource<GFXBitmap> hTexture     loaded in onAdd by SimResource::loadByTag(manager, tag, true)
//   0xa0  float radius         sqrt(a*a + b*b) of the two constructor floats: the distance beyond which a quad is not drawn (render 0x48add8)
//   0xa4  float halfB          0.5 * b (the half width written by addPoint)
//   0xa8  float scaleA         0.4 * a
//   0xac, 0xbc, 0xcc, 0xdc     Vector<Point3F> corner0..corner3 (block size 5): the quad corners (four separate constructor calls in retail, so four members, not an array)
//   0xec  Vector<Box3F> boxes  (block size 5) the box of each group of eight quads
//   0xfc  int first, 0x100 int last   the ring buffer's first and last quad (both -1 when empty)
// Statics (retail data): 0x6c6e34 float (0), 0x6c6e38 int quad[8] = {0,0,1,1,2,2,3,3} (vertex, texture-coordinate index pairs), 0x6c6e58
// Point2F texCoords[4] filled by the static constructor 0x48b23c with (0,0), (1,0), (1,1), (0,1).
class Footprints : public SimContainer
{
public:
   typedef SimContainer Parent;
   class Image : public SimRenderImage                    // 0x18 B: SimRenderImage + the owner at +0x14; vtable 0x6c6e84
   {
   public:
      Footprints *owner;
      Image(Footprints *o) { owner = o; }                 // inline (in onAdd)
      void render(TSRenderContext &rc);                   // 0x48b230
   };
   Image *image;                                          // +0x94
   int tag;                                               // +0x98
   Resource<GFXBitmap> hTexture;                          // +0x9c
   float radius;                                          // +0xa0
   float halfB;                                           // +0xa4
   float scaleA;                                          // +0xa8
   Vector<Point3F> corner0;                               // +0xac
   Vector<Point3F> corner1;                               // +0xbc
   Vector<Point3F> corner2;                               // +0xcc
   Vector<Point3F> corner3;                               // +0xdc
   Vector<Box3F> boxes;                                   // +0xec
   int first;                                             // +0xfc
   int last;                                              // +0x100

   static float fade;                                     // 0x6c6e34
   static int quad[8];                                    // 0x6c6e38
   static Point2F texCoords[4];                           // 0x6c6e58

   Footprints(int tag, float a, float b);                 // 0x489a10 (the callers 0x4a08f0: Borland pushes the floats left to right, so a is [ebp+0xc])
   ~Footprints();                                         // slot 7, 0x489b08
   bool onAdd();                                          // slot 13, 0x489bc0
   int count() { if (first <= last) return last - first + 1; return last - first + corner0.size() + 1; }   // GUESS name (inline: the number of quads in the ring)
   bool isEmpty() { return first == -1; }                 // GUESS name (inline)
   void updateContainer();                                // 0x489c3c (GUESS 0.3: joins/leaves the root container as the trail fills/empties)
   void addQuad(const Point3F &pos, const Point3F &dir, int unused);   // 0x489c84 (GUESS 0.3)
   bool processQuery(SimQuery *query);                    // slot 9, 0x48aae8
   void dropFirst(int n);                                 // 0x48abc0 (GUESS 0.3: forget the n oldest quads)
   void rebuildBounds();                                  // 0x48ac3c (GUESS 0.3: the container's box = the union of the live groups' boxes)
   void render(TSRenderContext &rc);                      // 0x48add8
};
#endif
