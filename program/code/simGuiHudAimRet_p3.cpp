// Reconstruction (partial file of the HudMtrAimReticle file, retail 1.000 0x51f0e0-0x51f69c). Cut from recon/program/code/simGuiHudAimRet.cpp (the work draft with the evidence).
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrAimReticle file, 0x51aed8-0x51fab4; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudAimRet.h. Class run `aimret` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrAimReticle constructor 0x51aed8 (vtable 0x6de51c, RTTI 836 B; previous file HudMtrShields ends
//  0x51aed8) and ends with the element constructor of the mode records 0x51f95c (20 B, a NEW function start: the `__vector_new_` call of the
// constructor passes it), nine Responder thunks 0x51f970-0x51f9b8 and the 244-byte block of inline functions 0x51f9c0-0x51fab3 (the same bytes
// as the blocks 0x51925c / 0x51addc of the neighbouring files); HudMtrWeapDisplay (0x51fab4) is the next file.
// Data: no statics of its own (the BSS byte 0x72b404 `aimReset` is the only global), the literals "%.0fm" "$Gui::DebugAI" "nav point" "%s (%i m)",
// the RTTI/vtable. The reticle's constants are doubles/floats in the code segment after the function that uses them.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHudAimRet.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "simResource.h"
#include "console.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

namespace SimGui
{

extern bool aimReset;

// retail 0x51f0e0 compares through references (lea of two stack slots): a const T& minimum (GUESS 0.2: the 1999 headers' min template)
template <class T> inline const T &aimMin(const T &a, const T &b) { return b < a ? b : a; }

// STAND-INS (GUESS 0.2) for members of retail classes that the recon headers keep as padding or unnamed. Requests in the report.
struct AimC0af8 : public C0af8
{
   bool sub_40df28();                 // 0x40df28 (68 B: a flag of the object at Vehicle +0xaf8 and a compare with the vehicle's +0xbc)
   bool sub_40df6c();                 // 0x40df6c (68 B: the twin)
};
struct AimPing { char pad0[0x10]; int val10; };                   // the object +0x6c of the server manager (id 0x800), +0x10 a time in ms
struct AimServer { char pad0[0x6c]; AimPing *ping; char pad70[0x9bc - 0x70]; int base9bc; };   // id 0x800 object: +0x6c, +0x9bc
struct AimWeaponAim : public Weapon
{
   bool noProjectileFlag();                                                       // 0x497d80 (Weapon.h)
   bool aimPoint(Vehicle *v, Obj604 *t, int mode, float time, Point3F *out);   // 0x499204 (2312 B; vehicle_p.h has sub_499204 with another argument list: GUESS)
};
struct AimProjectile : public ProjectileData { float minRange; };   // +0x70 (ProjectileData of vehicle_p.h ends at +0x70)
struct AimVehicle : public Vehicle { char getFlag9b9(); };      // +0x9b9 of the vehicle (a byte after unk9b8)

// 0x51f0e0 (GUESS 0.2: draws the target box as four corner brackets in the colour of the target's team `side`; returns whether any was drawn)
bool HudMtrAimReticle::drawBox(GFXSurface *sfc, TS::Camera *cam, TS::TransformedVertex *vtx, float *box)
{
   int col;
   switch (side)
   {
      case 1: col = 0xf0; break;
      case 2: col = 0xf1; break;
      case 4: col = 0xf2; break;
      case 8: col = 0xf3; break;
      case 0: col = 0xf9; break;
   }
   bool drew = false;
   int thick = mode[hudMode].c2c;
   int minLen = mode[hudMode].boxMin;
   int hLen = aimMin((int)(box[3] + box[1]), minLen);
   int wLen = aimMin((int)(box[2] + box[0]), minLen);
   RectI r;
   vtx->fPoint.x -= box[0];
   vtx->fPoint.y = box[3] + vtx->fPoint.y;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y - hLen));
      r.lowerR.set((int)(thick + vtx->fPoint.x), (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y - thick));
      r.lowerR.set((int)(wLen + vtx->fPoint.x), (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.y = vtx->fPoint.y - (box[1] + box[3]);
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      r.lowerR.set((int)(thick + vtx->fPoint.x), (int)(vtx->fPoint.y + hLen));
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      r.lowerR.set((int)(wLen + vtx->fPoint.x), (int)(thick + vtx->fPoint.y));
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.x = box[0] + box[2] + vtx->fPoint.x;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)(vtx->fPoint.x - thick), (int)vtx->fPoint.y);
      r.lowerR.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y + hLen));
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)(vtx->fPoint.x - wLen), (int)vtx->fPoint.y);
      r.lowerR.set((int)vtx->fPoint.x, (int)(thick + vtx->fPoint.y));
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.y = box[1] + box[3] + vtx->fPoint.y;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)(vtx->fPoint.x - thick), (int)(vtx->fPoint.y - hLen));
      r.lowerR.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)(vtx->fPoint.x - wLen), (int)(vtx->fPoint.y - thick));
      r.lowerR.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   return drew;
}

}; // namespace SimGui
