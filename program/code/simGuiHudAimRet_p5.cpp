// Reconstruction (partial file of the HudMtrAimReticle file, retail 1.000 0x51f84c-0x51f95d). Cut from recon/program/code/simGuiHudAimRet.cpp (the work draft with the evidence).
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
#include "m_trig.h"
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

// 0x51f84c (GUESS 0.2: a pulsing triangle around a contact)
void drawPulse(GFXSurface *sfc, Sensor::Blip *b, int unused, int y, int x, float size, float time)
{
   int col = ((unsigned)b->type >> 0x1b & 3) + 0xf0;
   int k = (int)(time * 10.0f) % 6;
   if (k > 3)
      k = 6 - k;
   size = (float)k + size;
   Point3F p0, p1, p2;
   int *pu = &unused, *px = &x, *py = &y;
   p0.set((float)x - size, (float)y - size, 1.0f);
   p1.set((float)x + size, (float)y - size, 1.0f);
   p2.set((float)x, (float)y + size, 1.0f);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   sfc->setFillColor(col);
   sfc->addVertex(&p0);
   sfc->addVertex(&p1);
   sfc->addVertex(&p2);
   sfc->emitPoly();
}

}; // namespace SimGui
