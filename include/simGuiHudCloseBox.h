//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudCloseBox*.cpp (nothing else includes it).
// SimGui::HudCloseBox: RTTI 636 B (0x27c), base SimGui::HudSimpleText (632 B), vtable 0x6dcec8 (67 slots), Responder vtable 0x6dcfdc at +0x6c,
// constructor 0x50b8a0. simGuiHud.h calls the same object HudPopTitle (guess 0.2, ctor 0x50b8a0, setter 0x50b8d4); the RTTI name is used here.
// Layout evidence: ctor stores 0x1b0 = 0x224d6 (cursor tag, read by getMouseCursorTag 0x50b9c8),
//   active 0x1b4 = 1, 0x278 = 0 (the tag of the control to act on; setter 0x50b8d4 stores it; onAction 0x50b8dc looks it up with
//   findControlWithTag in the canvas content control). Member and function names are GUESSES (0.2-0.3); sources.py HudCloseBox: no
//   Tribes, fork or June 1999 debug build name.
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDCLOSEBOX_H_
#define _SIMGUIHUDCLOSEBOX_H_

#include "simGuiHud.h"

namespace SimGui
{

class HudCloseBox : public HudSimpleText
{
private:
   typedef HudSimpleText Parent;
public:
   DECLARE_PERSISTENT(HudCloseBox);   // getClass: a TaggedClass stub
   Int32 targetTag;                   // 0x278 (GUESS 0.3)
   HudCloseBox();                     // 0x50b8a0
   void setTargetTag(Int32 tag);      // 0x50b8d4 (GUESS 0.3)
   virtual void onAction();           // slot 52, 0x50b8dc (GUESS 0.3: asks the control with targetTag to close/hide)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50b92c (GUESS 0.3: a box with a cross)
   virtual bool becomeFirstResponder() { return false; }   // slot 61, 0x50b9d0
   virtual void hudSlot63(Point2F) {}                       // slot 63, 0x50b9d4
};

}

#endif
