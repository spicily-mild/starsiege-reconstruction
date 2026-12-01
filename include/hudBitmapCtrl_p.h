//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of hudBitmapCtrl*.cpp (and hudManager_p.h).
// SimGui::HudBitmapCtrl: RTTI 508 B (0x1fc), base SimGui::HudBaseCtrl, vtable 0x6dcd68 (66 slots), Responder vtable 0x6dce78 at +0x6c.
// hudManager_p.h's stand-in HudHintWin (0x1fc B, ctor 0x50b31c, addEntry 0x50b38c) was this class under a guessed name; hudManager_p.h now
// includes this header (140th). Names of members and functions are GUESSES (0.3), the class name is RTTI.
// Layout evidence (retail 0x50b39c, 0x50b4c4, 0x50b524): 0x1e8/0x1ec two bitmap tags (inspector ids 400032/400033, "IDBMP_*"), 0x1f0/0x1f4 two
// Resource<GFXBitmap> loaded from them, 0x1f8 bool (ctor sets 1; render needs it), 0x1c0/0x1c4 = HudBaseCtrl::hudScale, written again by this
// class (read/write/inspect id 400034).
//------------------------------------------------------------------------------
#ifndef _HUDBITMAPCTRL_P_H_
#define _HUDBITMAPCTRL_P_H_

#include "simBase.h"
#include "persist.h"
#include "inspect.h"
#include "simGuiActiveCtrl.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include <g_bitmap.h>
#include <g_surfac.h>
#include "simGuiHud.h"

namespace SimGui
{
class HudBitmapCtrl : public HudBaseCtrl
{
private:
   typedef HudBaseCtrl Parent;
public:
   DECLARE_PERSISTENT(HudBitmapCtrl);   // getClass: a TaggedClass stub (retail slot 5 0x4c5c84)
   Int32 bmpTag[2];                     // 0x1e8
   Resource<GFXBitmap> bmp[2];          // 0x1f0
   bool shown;                          // 0x1f8 (GUESS 0.2; was HudHintWin::flag1f8 in hudManager_p.h)
   void setLagging(bool on) { shown = on; }   // GUESS 0.3 (lead, 2026-11-23, as HudHintWin::setLagging): an inline setter; ActionCoordinator::processEvent 0x459a5c computes the bool in al (a direct member store gives cl)
   HudBitmapCtrl();                     // 0x50b31c
   virtual Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50b7e0
   virtual Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x50b754
   virtual void inspectRead(Inspect *insp);      // slot 11, 0x50b6b8
   virtual void inspectWrite(Inspect *insp);     // slot 12, 0x50b5d8
   virtual bool onAdd();                         // slot 13, 0x50b36c
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50b524
   virtual void hudSlot65(int);                  // slot 65, 0x50b4c4
   void setBitmapTag(Int32 tag, Int32 i);        // 0x50b38c (GUESS 0.3)
   void loadBitmaps();                           // 0x50b39c (GUESS 0.3)
};
}

#endif
