//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudShields*.cpp (nothing else includes it): SimGui::HudMtrShields,
// the HUD meter for the vehicle's shield (the ShieldState object at Vehicle +0xa04), and the constants of its two HUD size modes. Names are
// GUESSES (confidence 0.2-0.3); class names are retail RTTI (verified).
//
// Layout evidence (retail 1.000, RTTI SimGui::HudMtrShields 1032 B = 0x408, base HudMtrCtrl 664 B = 0x298; ctor 0x519350, vtable 0x6de344,
// 82 slots; own members 0x298-0x408 = 368 B):
//   0x298 const char *label   (SimTagDictionary::getString(manager, 0x1fbf8) stored by onAdd 0x51acb0; the gauge title drawn by 0x519cf0)
//   0x29c unsigned char shade[256]  (a palette-index map: 0x51a258 fills its first 0x31 entries with the colours 0xf4-0xf7, the bitmap pixel
//                                    value is the index; 256 B because the pixel byte is the index)
//   0x39c bool dirty          (the constructor sets 1, slots 11/65/71 set it, 0x51a258 clears it; onRender re-makes the map when set)
//   0x3a0 Point2I lineA, lineB (0x51a4e8: the two ends of the pointer line)
//   0x3b0 Point2I labelA, labelB (0x51a4e8: where the two text labels go)
//   0x3c0 char text[2][30]    (0x51a4e8 sprintf's the label strings; 0x3c0 and 0x3de, sizes from the 0x1e gap)
//   0x3fc float last[3]       (the focus, rotation and level fraction the map was last made for; the constructor stores 10.0 in all three)
// The constants of the two size modes are one global array of two ShieldConsts (0x5e4 B each) at retail 0x72a83c: the static constructor
// 0x51ad48 runs the element constructor 0x51ad68 (its inner array of 0x3c triangles, empty element constructor 0x51ad98), the HudMtrShields
// constructor fills the defaults while the byte 0x6de304 is 0 (slot 11 clears it, makeTables sets it; the same device as the radar's).
// Retail data: 0x6de304 bool (tables made), 0x6de308 int (the position of the highlight 0x519fc0 advances), 0x6de30c float (drawNeedle's angle).
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDSHIELDS_H_
#define _SIMGUIHUDSHIELDS_H_

#include "simGuiHud.h"
#include "shieldState.h"
#include <m_point.h>
#include <string.h>

namespace SimGui
{

// One triangle of the gauge table: three screen points as floats (0x18 B; the element constructor is empty: retail 0x51ad98).
struct ShieldTri
{
   Point2F p[3];
};

// The constants of one HUD size mode (0x5e4 B). Names GUESSES 0.2. The values are those the constructor stores for mode 0 / mode 1.
struct ShieldConsts
{
   Int32  radius;            // +0x00 0x1b / 0x37 (radius of the pointer circle)
   Int32  width;             // +0x04 0x4a / 0x94 (half of it is the centre offset of toScreen)
   Int32  yAdjust;           // +0x08 -7 / -14
   float  v0c;               // +0x0c 150.0 / 300.0
   Int32  f10;               // +0x10 0x20 / 0x3d
   Int32  f14;               // +0x14 0xc / 0x19
   Int32  f18;               // +0x18 4 / 8
   Point2I titlePos;         // +0x1c (0x18, 0x26) / (0x30, 0x4c): where the gauge title goes
   Point2I valuePos;         // +0x24 (0x2e, 0x2d) / (0x4e, 0x57): the right end of the percentage text
   float  angA;              // +0x2c 3.6 / 3.6 (angle range of the gauge table)
   float  angB;              // +0x30 6.15 / 6.15
   ShieldTri tri[60];        // +0x34 (made by makeTables)
   Int32  tail[4];           // +0x5d4 (0x10, 6, 7, 2) / (0x20, 0xc, 0xe, 4)
};

// inline in retail (0x51a99c shows the two floats and the difference in stack temporaries; the same shape as coordNear of vehicle_m3.h, which names
// it for the vehicle's position test; GUESS 0.2): the two floats are nearer than 1e-6
inline bool shieldNear(float a, float b)
{
   float d = a - b;
   return d * d < 1e-12f;
}

// retail 0x51a99c: a member function of the modulator state is inlined there (this = &mod): the part is missing or not disabled's opposite. The
// member lives in shieldState.h's ShieldModulatorState in retail's source; shieldState.h has it as a plain struct, so the HUD reads it through this view
// (request to `headers`: add `char disabled()` to ShieldModulatorState). GUESS 0.2.
struct ShieldModulatorView : public ShieldModulatorState
{
   char disabled() { return part ? reinterpret_cast<ShieldPart *>(part)->disabled : 0; }
};

class HudMtrShields : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrShields);   // getClass 0x4c5cdc (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   const char *label;                   // 0x298
   unsigned char shade[256];            // 0x29c
   bool dirty;                          // 0x39c
   Point2I lineA;                       // 0x3a0 (separate members: retail's constructor has no vector_new for them)
   Point2I lineB;                       // 0x3a8
   Point2I labelA;                      // 0x3b0
   Point2I labelB;                      // 0x3b8
   char text[2][30];                    // 0x3c0
   float last[3];                       // 0x3fc

   // the vehicle's shield object (Vehicle +0xa04; shieldState.h, run shield 2026-11-23): the HUD reads it through the target pointer
   ShieldState *shield() { return reinterpret_cast<ShieldState *>(reinterpret_cast<char *>(target) + 0xa04); }
   HudMtrShields();
   virtual void inspectRead(Inspect *insp);       // slot 11, 0x51ac84
   virtual void inspectWrite(Inspect *insp);      // slot 12, 0x51aca8
   virtual bool onAdd();                          // slot 13, 0x51acb0
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x51a99c
   virtual void hudSlot65(int);                   // 0x51a98c
   virtual void hudSlot71(int);                   // 0x5196b8
   virtual int hudSlot73();                       // 0x5196e8

   Point2I toScreen(int mode, Point2F pt);                                  // 0x5195d8 (GUESS 0.2)
   void makeTri(ShieldTri *out, const Point2F *p1, const Point2F *pb, const Point2F *pc, float ang, int mode);   // 0x519704 (GUESS 0.2)
   void makeTables();                                                       // 0x519900 (GUESS 0.2)
   void drawCentre(GFXSurface *sfc, Point2I at);                            // 0x519a24 (GUESS 0.2)
   void drawEdge(GFXSurface *sfc, Point2I at);                              // 0x519b88 (GUESS 0.2)
   void drawGauge(GFXSurface *sfc, Point2I off, float v);                   // 0x519cf0 (GUESS 0.2)
   void tickHighlight(GFXSurface *sfc);                                     // 0x519fc0 (NEW function start, GUESS 0.2)
   void drawNeedle(GFXSurface *sfc, Point2I off);                           // 0x51a0d0 (GUESS 0.2)
   void makeShade(float focus, float rotation);                             // 0x51a258 (GUESS 0.2)
   void makeLabels(float focus, float rotation);                            // 0x51a4e8 (GUESS 0.2)
   void drawLabels(GFXSurface *sfc, Point2I off);                           // 0x51a884 (GUESS 0.2)
};

extern ShieldConsts shieldConsts[2];     // retail 0x72a83c (the static constructor 0x51ad48)

}; // namespace SimGui

#endif
