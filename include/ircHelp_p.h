// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/fearGuiIRCHelp.cpp (SimGui::GuiIRCHelpCtrl, the
// IRC window's tooltip control; Tribes FearGui::FGIRCHelpControl, tribes/program/code/fearGuiIRCHelpControl.cpp, is its later form).
// RTTI 1208 B (0x4b8), base SimGui::HelpCtrl (436 B = 0x1b4), vtable 0x6cdf74 (54 slots: 51 setHelpText 0x4c1dec, 53 render 0x4c2054).
// Layout from the constructor 0x4c1d3c / destructor 0x4c1d88: +0x1b4 Resource<GFXFont> rsFont (0), +0x1b8 TextFormat format (0x2fc B),
// +0x4b4 const char *lpszIRCHelpText (0; retail's own member, not HelpCtrl's +0x1b0). Names: Tribes FGIRCHelpControl (members rsFont, format,
// lpszHelpText); the member is called lpszIRCHelpText here only to avoid hiding HelpCtrl's.
#ifndef _IRCHELP_P_H_
#define _IRCHELP_P_H_

#include "simBase.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "simGuiHelpCtrl.h"
#include "simGuiTextFormat.h"
#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <string.h>

namespace SimGui
{
class GuiIRCHelpCtrl : public HelpCtrl
{
private:
   typedef HelpCtrl Parent;
public:
   Resource<GFXFont> rsFont;          // +0x1b4
   TextFormat format;                 // +0x1b8
   const char *lpszIRCHelpText;       // +0x4b4

   DECLARE_PERSISTENT(GuiIRCHelpCtrl);     // getClass 0x4c5bfc (own slot; without it the vtable took HelpCtrl::getClass 0x5c27e8), defined in another file's tail
   GuiIRCHelpCtrl();                                                       // 0x4c1d3c
   ~GuiIRCHelpCtrl();                                                      // 0x4c1d88 (slot 7)
   virtual void setHelpText(const char *text, float timeElapsed, bool mouseClicked = FALSE);   // 0x4c1dec (slot 51)
   virtual void render(GFXSurface *sfc);                                   // 0x4c2054 (slot 53)
};
};
#endif
