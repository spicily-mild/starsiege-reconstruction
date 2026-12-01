//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only form of Tribes' FearGuiBitmapCtrl.cpp (FearGui::FGBitmapCtrl, an alpha-constant
// bitmap control). Private header of FearGuiBitmapCtrl*.cpp (nothing else includes it).
// Retail: SimGui::GuiBitmapCtrl, RTTI 0x4be44c, 468 B (0x1d4), base SimGui::BitmapCtrl (0x1cc B), vtable 0x6cce48 (62 slots), ctor 0x4be084.
// The retail class has NO alpha member and no onRender: it remaps the world palette to the bitmap's own palette for the colour range
// [palLo, palHi] (ctor sets 0 and 0x100; read/write/inspect id 0x62267/0x62268, retail 0x4be2c8-0x4be3f0).
// Names of the members and of the two own functions are GUESSES (0.3); the class name is RTTI.
// Layout evidence: ctor 0x4be084 stores +0x1cc = 0 and +0x1d0 = 0x100; 0x4be0e8 loops i = [+0x1cc .. +0x1d0] over the palette bytes.
//------------------------------------------------------------------------------
#ifndef _FEARGUIBITMAPCTRL_P_H_
#define _FEARGUIBITMAPCTRL_P_H_

#include "simBase.h"
#include "persist.h"
#include "inspect.h"
#include "simGuiBitmapCtrl.h"
#include "simResource.h"
#include <g_bitmap.h>
#include <g_pal.h>

namespace SimGui
{
class GuiBitmapCtrl : public BitmapCtrl
{
private:
   typedef BitmapCtrl Parent;
public:
   Int32 palLo;                         // +0x1cc (GUESS 0.3)
   Int32 palHi;                         // +0x1d0 (GUESS 0.3)
   GuiBitmapCtrl();                     // 0x4be084
   virtual ~GuiBitmapCtrl();            // slot 7, 0x4be0b4
   void remapPalette(Resource<GFXBitmap> bmp);   // 0x4be0e8 (GUESS 0.3)
   void setBitmap();                    // 0x4be1f0
   void setBitmap(const char *name);    // 0x4be240
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x4be2c8
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x4be338 (swapped twin)
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x4be3a0 (swapped twin)
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x4be3f0
   DECLARE_PERSISTENT(GuiBitmapCtrl);
};
}

#endif
