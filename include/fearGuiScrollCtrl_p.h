// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiScrollCtrl, a ScrollCtrl with a hand cursor and a transparent resize-box
// bitmap. Private header of recon/program/code/FearGuiScrollCtrl*.cpp (nothing else includes it). The class name is from the retail RTTI
// (verified); the Tribes FearGui::FearGuiScrollCtrl (tribes/program/code/FearGuiScrollCtrl.cpp, borders, ghosting, eight POP_ bitmaps) is
// NOT this class: retail 1.000 sizeof is 612, the size of SimGui::ScrollCtrl, so no member is added (RTTI: bases SimGui::ScrollCtrl@0).
// Overrides found in the retail vtable 0x6d6f14 (differences from ScrollCtrl's): slot 30 onRender 0x4dec10, slot 40 getMouseCursorTag
// 0x4deb1c, slot 44 onWake 0x4decec. The Responder vtable (+0x6c, 0x6d7020) holds eight thunks 0x4ded54-0x4ded8c to ScrollCtrl's functions.
// All function names are GUESSES from the slots (0.5; the Tribes names).
#ifndef _FEARGUISCROLLCTRL_P_H_
#define _FEARGUISCROLLCTRL_P_H_

#include "simGuiScrollCtrl.h"

namespace SimGui
{

class GuiScrollCtrl : public ScrollCtrl
{
private:
   typedef ScrollCtrl Parent;

public:
   GuiScrollCtrl();
   Int32 getMouseCursorTag();
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);
   void onWake();
};

};

#endif
