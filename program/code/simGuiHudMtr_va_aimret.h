// work header (bf_hudmtr_a, 161st run): copy of include/simGuiHudAimRet.h with drawLead in the retail argument order (sfc, cam, out, pos, world, pa): retail pushes pa last ([ebp+0x14]) and out first ([ebp+8]); the callers in onRender must change with it (header request).
//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudAimRet*.cpp (nothing else includes it): SimGui::HudMtrAimReticle,
// the HUD meter that draws the aim reticle (the lead marker, the target box and the navigation point arrows) over the 3D view. Names are
// GUESSES (confidence 0.2-0.3); class names are retail RTTI (verified).
//
// Layout evidence (retail 1.000, RTTI SimGui::HudMtrAimReticle 836 B = 0x344, base HudMtrCtrl 664 B = 0x298; ctor 0x51aed8, vtable 0x6de51c,
// 82 slots; own members 0x298-0x344 = 172 B):
//   0x298 AimMode mode[2]   (0x48 B each, made by __vector_new_ with the element constructor 0x51f95c, which zeroes the two Resource members
//                            +8 and +0xc; the constructor fills tags and constants of both HUD size modes; hudMode (0x1cc) picks the record)
//   0x328 Point3F lead      (0x51b85c: the smoothed lead vector of the target; written as a whole when the global 0x72b404 is set)
//   0x334, 0x338            (not written anywhere in the file)
//   0x33c Obj604 *lastTarget (slot 30: the target of the last frame; a change sets the global 0x72b404)
//   0x340 int side          (0x51e8b0 stores the team mask of the target from the 0x494 query; 0x51f0e0 picks the colour 0xf9/0xf0-0xf3 by it)
// Per-mode record AimMode: +0 tag of the bitmap array A (2 bitmaps; the box: plain, locked), +4 tag of array B (3 bitmaps: the target
// arrow / the lock states), +8 Resource A, +0xc Resource B (0x51f69c loads them with SimTagDictionary::getString + load), +0x10.. the sizes.
// The two records are the only data of the class besides 0x33c/0x340 (the constructor zeroes 0x33c only).
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDAIMRET_H_
#define _SIMGUIHUDAIMRET_H_

#include "simGuiHud.h"
#include "vehicle_p.h"
#include "ts_camera.h"
#include "ts_pointArray.h"
#include <m_point.h>
#include <m_mat3.h>
#include <g_barray.h>
#include <string.h>

namespace SimGui
{

// One HUD size mode (0x48 B). Names GUESSES 0.2. The values are those the constructor stores for mode 0 / mode 1.
struct AimMode
{
   Int32 tagA;                        // +0x00 0x29815 / 0x29813 (bitmap array A: 2 bitmaps)
   Int32 tagB;                        // +0x04 0x29816 / 0x29814 (bitmap array B: 3 bitmaps)
   Resource<GFXBitmapArray> arrA;     // +0x08
   Resource<GFXBitmapArray> arrB;     // +0x0c
   Point2I lead;                      // +0x10 (-11,-13) / (-23,-26): where the lead marker bitmap goes relative to the point
   Int32 c18;                         // +0x18 7 / 15
   Int32 c1c;                         // +0x1c 11 / 24
   Int32 c20;                         // +0x20 2 / 3
   Point2I c24;                       // +0x24 (15,-19) / (18,-32)
   Int32 c2c;                         // +0x2c 1 / 2
   Int32 boxMin;                      // +0x30 5 / 10   (0x51d428: local_10)
   Int32 c34;                         // +0x34 4 / 8
   Int32 c38;                         // +0x38 10 / 20  (0x51d428: local_14)
   Int32 c3c;                         // +0x3c 2 / 2    (0x51d428: local_18)
   float c40;                         // +0x40 0.0 / 0.0 (0x51d428: local_1c, added to the z of the marker)
   Int32 c44;                         // +0x44 15 / 30  (0x51d428: local_20)
   AimMode() {}                       // retail 0x51f95c: the element constructor of the vector_new: two Resource constructors inline
};

// A stand-in (GUESS 0.2) for what retail's TSControl keeps at +0x1e0 and +0x238 (the camera and the point array of the render context): the
// tribes TSControl has other members there (HudManager is the retail object with id 0x28b, a TSControl; hudManager_p.h).
struct AimTSView
{
   char pad0[0x1e0];
   TS::Camera *camera;                // +0x1e0
   char pad1e4[0x238 - 0x1e4];
   TS::PointArray *pointArray;        // +0x238
};

// The query of type 0x495 (processQuery of a non-vehicle target): the object answers with its transform at +4 (0x34 B); 0x51b0e0 reads the
// matrix' translation and a point at +0x50 (GUESS 0.2, size unknown beyond).
struct AimQuery495 : public SimQuery
{
   TMat3F tmat;                       // +4
   Point3F point;                     // +0x38 (not used)
   char pad44[0x50 - 0x44];
   Point3F pointAt50;                 // +0x50 (transformed through tmat)
   AimQuery495() { type = 0x495; }
};
// The query of type 0x494 (0x51e8b0): the target answers with the team bits and the shape's corner box.
struct AimBox { char pad0[0x14]; float min[6]; };      // the shape's box as the query returns it (the object +0x70: six floats at +0x14)
struct AimQuery494 : public SimQuery
{
   // 154th (R2, retail 0x51e8d1..0x51e8e3: `mov [ebp-0x4c],0x494; mov byte [ebp-0x44],0; mov [ebp-0x3c],0; mov [ebp-0x38],0`): the
   // constructor sets only the type, the BYTE at +8 and the dwords +0x10/+0x14. The answer's transform is not in the query: retail reads
   // the target's +0x94 (getTransform) at 0x51e912, so the former `TMat3F tmat` (+0x1c) is dropped; the query is 0x1c bytes (frame
   // ebp-0x4c..ebp-0x30). sources.py AimQuery494: only this header and simGuiHudAimRet.cpp (no Tribes/fork/debug-build name).
   int d04;                           // +4 (not set by the constructor)
   unsigned char d08;                 // +8 the team mask of the answer (read as a byte at 0x51e8fb)
   char pad09[7];
   int d10;                           // +0x10
   int d14;                           // +0x14
   AimBox *box;                       // +0x18 (the answer's box record; not set by the constructor)
   AimQuery494() { type = 0x494; d08 = 0; d10 = 0; d14 = 0; }
};
typedef char AimQuery494_size_check[sizeof(AimQuery494) == 0x1c ? 1 : -1];

class HudMtrAimReticle : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrAimReticle);   // getClass 0x4c5ce4 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   AimMode mode[2];                     // 0x298
   Point3F lead;                        // 0x328
   char pad334[0x33c - 0x334];          // 0x334
   Obj604 *lastTarget;                  // 0x33c
   Int32 side;                          // 0x340

   Vehicle *vehicle() { return reinterpret_cast<Vehicle *>(target); }
   HudMtrAimReticle();
   virtual bool onAdd();                          // slot 13, 0x51f820
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x51b0e0
   virtual void hudSlot65(int);                   // 0x51b068

   void centre(Point2I *out);                                               // 0x51b644 (GUESS 0.2)
   bool onScreen(const Point2F *p);                                         // 0x51b818 (GUESS 0.2)
   bool drawLead(GFXSurface *sfc, TS::Camera *cam, Point2I *out, Point3F *pos, Point3F *world, TS::PointArray *pa);   // 0x51b85c (GUESS 0.2)
   void drawMarkers(GFXSurface *sfc, TS::Camera *cam, Point3F *world, Point2I *at);   // 0x51c474 (GUESS 0.2)
   void drawContacts(GFXSurface *sfc, TS::Camera *cam);                      // 0x51ca50 (GUESS 0.2)
   void drawNavPoint(GFXSurface *sfc, TS::Camera *cam, Point2I *offset);     // 0x51d428 (GUESS 0.2)
   bool targetBox(TS::Camera *cam, TS::TransformedVertex *vtx, float *box);   // 0x51e8b0 (GUESS 0.2)
   bool drawBox(GFXSurface *sfc, TS::Camera *cam, TS::TransformedVertex *vtx, float *box);   // 0x51f0e0 (GUESS 0.2)
   void loadMode(int m);                                                    // 0x51f69c (GUESS 0.2)
};

// retail 0x51f84c (GUESS 0.2): a free function with the surface in eax; draws a pulsing triangle (a lock-on marker)
void drawPulse(GFXSurface *sfc, Sensor::Blip *b, int unused, int y, int x, float size, float time);

extern bool aimReset;              // retail 0x72b404 (BSS; set by slot 30 when the target changes, cleared by 0x51b85c)

}; // namespace SimGui

#endif
