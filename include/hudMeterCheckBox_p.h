//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of hudMeterCheckBox*.cpp and hudPalModCtrl.cpp (nothing else includes it).
// Two HUD widgets of the HUD meter selection pop-up (HudMtrSelectPopUp, 0x525354), both derived from HudSimpleText (RTTI 632 B = 0x278):
//   SimGui::HudMeterCheckBox: RTTI 644 B (0x284), vtable 0x6dd02c (67 slots), Responder vtable 0x6dd140 at +0x6c, ctor 0x50ba2c.
//     simGuiHud.h calls it HudPopItem (guess 0.2: size 0x284, ctor 0x50ba2c, setter 0x50ba94); the RTTI name is used here.
//   SimGui::HudPalModCtrl: RTTI 636 B (0x27c), vtable 0x6dd358 (67 slots), Responder vtable 0x6dd46c, ctor 0x50bdd0.
//     simGuiHud.h calls it HudPopList (guess 0.2, size 0x27c, ctor 0x50bdd0): that name is wrong, retail's RTTI says HudPalModCtrl, as
//     mapViewDelegate_p.h / playDelegate_p1.cpp (stand-ins with base SimObject and setPalMode 0x50be7c) have it.
// Members and function names are GUESSES (0.2-0.3); class names are RTTI.
// Layout evidence: HudMeterCheckBox ctor 0x50ba2c stores 0x278 = 0x28, 0x27c = 0x3c (two ints, 40 and 60, indexed by hudMode in onRender: the
//   x offset of the second text), 0x280 = 0 (the meter type; setter 0x50ba94 stores it and titleTag (0x220) = hudMeterTable[type].resTag);
//   HudPalModCtrl ctor 0x50bdd0 stores titleTag 0x220 = 0x1fc04 and 0x278 = 0 (palette mode 0..7, setPalMode 0x50be7c).
//   Both ctors set the HudSimpleText font/bitmap tags (sets[0] 0x24a48/0x24a46, sets[1] 0x24a49/0x24a47) and ActiveCtrl::active (0x1b4) = 1.
// Inline virtuals both classes override (retail 0x50bd74/0x50bd78 and 0x50c0bc/0x50c0c0): slot 61 = Responder/ActiveCtrl::becomeFirstResponder
//   (HudSimpleText's vtable 0x6dd61c holds 0x5bcf90 there; the override returns 0) and slot 63 = HudBaseCtrl::hudSlot63(Point2F) (empty).
//------------------------------------------------------------------------------
#ifndef _HUDMETERCHECKBOX_P_H_
#define _HUDMETERCHECKBOX_P_H_

#include "hudManager_p.h"

namespace SimGui
{
class HudMeterCheckBox : public HudSimpleText
{
private:
   typedef HudSimpleText Parent;
public:
   DECLARE_PERSISTENT(HudMeterCheckBox);   // getClass: a TaggedClass stub (retail slot 5 0x4c5c9c)
   Int32 boxW;                          // 0x278 (40)
   Int32 boxH;                          // 0x27c (60)
   Int32 meterType;                     // 0x280 (a row of hudMeterTable)
   HudMeterCheckBox();                  // 0x50ba2c
   void setMeterType(Int32 type);       // 0x50ba94 (GUESS 0.3)
   virtual void onAction();             // slot 52, 0x50bab4 (GUESS 0.4: steps the meter's set id to the next one of its list)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50bb84
   virtual bool becomeFirstResponder() { return false; }   // slot 61, 0x50bd74
   virtual void hudSlot63(Point2F) {}                       // slot 63, 0x50bd78
};

class HudPalModCtrl : public HudSimpleText
{
private:
   typedef HudSimpleText Parent;
public:
   DECLARE_PERSISTENT(HudPalModCtrl);   // getClass: a TaggedClass stub (retail slot 5 0x4c5ca4)
   Int32 palMode;                       // 0x278 (0..7)
   HudPalModCtrl();                     // 0x50bdd0
   virtual bool onAdd();                // slot 13, 0x50be2c
   void setPalMode(int mode);         // 0x50be7c (name as mapViewDelegate_p.h, GUESS 0.2)
   void sub_50bf9c();                   // 0x50bf9c (GUESS 0.2: a grey ramp into palette entries 0xec-0xfb; no caller found)
   virtual void onAction();             // slot 52, 0x50c040
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x50c050
   virtual bool becomeFirstResponder() { return false; }   // slot 61, 0x50c0bc
   virtual void hudSlot63(Point2F) {}                       // slot 63, 0x50c0c0
};
}

#endif
