// Reconstruction (retail 1.000), Starsiege-only form of the Tribes header fearGuiIRCActiveTextEdit.h (FearGui::FGIRCActiveTextEdit; the fork copy
// data/tribes_forks/alexhuck_cf52c2e_bc5/program/inc/fearGuiIRCActiveTextEdit.h gives the names only). Retail RTTI SimGui::GuiActiveTextEdit
// (verified name), 1148 B = 0x47c, base SimGui::GuiTextEdit (0x45c, guiTextEdit_p.h; Tribes has TextEdit), vtable 0x6cccdc (69 slots), Responder
// vtable 0x6ccdf8 at +0x6c. Layout from the ctor 0x4bdadc / onPreRender 0x4bdbf0: +0x45c GuiIRCChannelFancyList *objList (associateList 0x4bdbe8),
// +0x460 Timer timer (0x18 B), +0x478 bool fListGenerated. Member names are the Tribes names (the fork header agrees).
#ifndef _FEARGUIIRCACTIVETEXTEDIT_H_
#define _FEARGUIIRCACTIVETEXTEDIT_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include "simBase.h"
#include "simResource.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "tVector.h"
#include <g_barray.h>
#include <timer.h>
#include "simGuiTextEdit.h"
#include "guiTextEdit_p.h"
#include "ircChannelList_p.h"

namespace SimGui
{

class GuiActiveTextEdit : public GuiTextEdit
{
private:
   typedef GuiTextEdit Parent;

public:
   GuiIRCChannelFancyList *objList;         // +0x45c
   Timer timer;                             // +0x460
   bool fListGenerated;                     // +0x478

   GuiActiveTextEdit();                                   // 0x4bdadc
   virtual ~GuiActiveTextEdit();                          // 0x4bdb14 (slot 7)
   virtual void onWake();                                 // 0x4bdbdc (slot 44)
   void associateList(GuiIRCChannelFancyList *list);      // 0x4bdbe8
   virtual void onPreRender();                            // 0x4bdbf0 (slot 43)
   virtual void onKeyDown(const Event &event);           // 0x4bdc3c (slot 59)
   DECLARE_PERSISTENT(GuiActiveTextEdit);
};

};
#endif
