// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiListLabel, a non-focusable text label of a list (button-like click sound on enter, a
// framed text row). Private header of recon/program/code/simGuiListLabel*.cpp. Class name from the retail RTTI (verified); everything else is a
// GUESS (0.2-0.4). Sources (scripts/sources.py GuiListLabel, SimpleText, 2026-12-03): no Tribes relative; sibling shapes recon/include/guiButton_p.h
// (onMouseEnter sound, 0x4d75b0) and guiYNButton_p.h (fontNameTag set before Parent::onAdd, 0x4dbdf0).
// RTTI (verified): 736 B = 0x2e0 = SimpleText's size, so the class adds no fields; vtable 0x6d7450 (67 slots), base SimpleText@0.
// Overrides: slot 13 onAdd 0x4e14b8, slot 30 onRender 0x4e14ec, slot 46 wantsTabListMembership 0x4e15cc (returns 0), slot 61
// becomeFirstResponder 0x4e15d0 (returns 0, ActiveCtrl order), slot 66 onMouseEnter 0x4e1480 (the Responder-side override, as in GuiButton).
#ifndef _SIMGUILISTLABEL_H_
#define _SIMGUILISTLABEL_H_

#include <g_surfac.h>
#include <g_font.h>
#include "simBase.h"
#include "simResource.h"
#include "resManager.h"
#include "simGuiCtrl.h"
#include "simGuiCanvas.h"
#include "simGuiSimpleText.h"
#include "soundFX.h"

namespace SimGui
{

class GuiListLabel : public SimpleText
{
private:
   typedef SimpleText Parent;

public:
   virtual void onMouseEnter(const Event &event);        // slot 66, 0x4e1480
   bool onAdd();                                         // slot 13, 0x4e14b8
   void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e14ec
   bool wantsTabListMembership();                        // slot 46, 0x4e15cc (GUESS 0.4)
   bool becomeFirstResponder();                          // slot 61, 0x4e15d0 (GUESS 0.4)
};

};

#endif
