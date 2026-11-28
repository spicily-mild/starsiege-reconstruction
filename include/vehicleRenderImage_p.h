// Reconstruction (private header of vehicleRenderImage*.cpp = the VehicleRenderImage file, retail 1.000 0x481fc0-0x48398c; nothing else includes it). All names are GUESSES (0.2-0.4).
// Layout evidence: RTTI size 0x2e4 (740 B), base ShadowRenderImage 0x224 B (as SSRenderImage, staticShape_p.h); the members from the users of this range:
//   +0x21c root (BaseShadowRenderImage::root, the container the ground probes query)  +0x224 flag  +0x228 int  +0x230 float scale  +0x234 ESShapeInstance *esShape (0x4bc158 setSkin, 0x4bcae8 resetObjectAnim are its)
//   +0x238/+0x239 bytes  +0x23c Material skin (0x4c B to 0x288; setSkin 0x483148 copies into it, its map file name at +0x258)  +0x288 Point3F skinColor  +0x294 ResourceManager *rm
//   +0x298 Box3F box (24 B)  +0x2b0 Point3F boxCenter  +0x2bc float boxScale  +0x2c0 Vector<int> nodesA (array at +0x2cc)  +0x2d0 Vector<int> nodesB (array at +0x2dc)  +0x2e0 int animSeq.
// Vtable (retail 0x6c67c0): 0 destructor 0x48335c, 1 render 0x4820a8, 2 getItrPolys-side 0x4831d8, 3 inherited setShadowDetails 0x661460, 4 setShadowDetailsA 0x482078.
#ifndef _VEHICLERENDERIMAGE_P_H_
#define _VEHICLERENDERIMAGE_P_H_
#include "esShapeInstance.h"
#include "shadowRenderImage.h"
#include "ts_material.h"
#include "tVector.h"
#include <resManager.h>

class Random;   // was RandomGen (stand-in until 2026-11-28)
class VehicleRenderImage : public ShadowRenderImage
{
public:
   char            flag224;      // +0x224 (the state setNodeState switches: nodes at 1.0 when true)
   int             unk228;       // +0x228
   int             unk22c;       // +0x22c
   float           scale;        // +0x230
   ESShapeInstance *esShape;     // +0x234
   bool            flag238;      // +0x238
   bool            skinned;      // +0x239
   Material        skin;         // +0x23c
   Point3F         skinColor;    // +0x288
   int             unk294;       // +0x294 (the ResourceManager handed to ESShapeInstance::setSkin)
   Box3F           box;          // +0x298
   Point3F         boxCenter;    // +0x2b0
   float           boxScale;     // +0x2bc
   Vector<int>     nodesA;       // +0x2c0
   Vector<int>     nodesB;       // +0x2d0
   int             animSeq;      // +0x2e0
   VehicleRenderImage();                                                   // 0x481f34 (another agent of the run)
   ~VehicleRenderImage();                                                  // 0x48335c, vtable slot 0
   void render(TS::RenderContext &rc);                                     // 0x4820a8, slot 1
   void getUnknownPolys(SimContainer *c);                                  // 0x4831d8, slot 2
   void setShadowDetailsA(TSRenderContext &rc);                            // 0x482078, slot 4
   void setNodeState(char on, int idx);                                    // 0x481fc0 (GUESS 0.2)
   void clearSkinned();                                                    // 0x482b60 (GUESS 0.2)
   bool setSkin(const Material &m, bool onlyIfChanged);                    // 0x483148 (GUESS 0.3)
   void clearSkin();                                                       // 0x4831bc (GUESS 0.3)
};
void vriDrawBox(Box3F *b, TS::RenderContext *rc, int color);   // 0x4828c8 (GUESS 0.2; called with the box at +0x298)
#endif
