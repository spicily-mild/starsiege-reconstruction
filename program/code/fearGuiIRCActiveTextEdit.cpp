// Reconstruction (retail 1.000): SimGui::GuiActiveTextEdit, back-port of Tribes FearGui::FGIRCActiveTextEdit
// (tribes/program/code/fearGuiIRCActiveTextEdit.cpp); the retail class derives from GuiTextEdit, not TextEdit. Retail 0x4bdadc-0x4be084.
// BOUNDS (evidence 2026-12-01): 0x4bdadc is the constructor (calls GuiTextEdit::GuiTextEdit 0x4e269c, stores vtables 0x6cccdc / 0x6ccdf8, Timer::Timer);
// the vtable 0x6cccdc is the only data user. 0x4bdb14 dtor, 0x4bdbdc onWake (timer.reset), 0x4bdbe8 associateList, 0x4bdbf0 onPreRender (0.5 s),
// 0x4bdc3c onKeyDown, 0x4bdc60 type descriptors, 0x4bdcc4-0x4bdce9 inline virtuals, 0x4bdcec-0x4bdd43 Responder thunks (add eax,-0x6c).
// After 0x4bdd44 come the type descriptors and out-of-line destructors of other classes (GuiTextEdit 0x4bddb0, 0x4bdf00 ...: the file's end block
// of emitted inline destructors); 0x4be084 is the constructor of the next file (GuiBitmapCtrl). getClass (slot 5, 0x4c5bec) is in another file's tail:
// no IMPLEMENT_PERSISTENT here (as FearGuiIRCTextEdit.cpp).
#include "fearGuiIRCActiveTextEdit.h"

namespace SimGui
{

// 0x4bdadc
GuiActiveTextEdit::GuiActiveTextEdit()
: objList(NULL), fListGenerated(false)
{
}

// 0x4bdb14 (slot 7)
GuiActiveTextEdit::~GuiActiveTextEdit()
{
}

// 0x4bdbdc (slot 44)
void GuiActiveTextEdit::onWake()
{
   timer.reset();
}

// 0x4bdbe8
void GuiActiveTextEdit::associateList(GuiIRCChannelFancyList *list)
{
   objList = list;
}

// 0x4bdbf0 (slot 43)
void GuiActiveTextEdit::onPreRender()
{
   if (timer.getElapsed() >= 0.5f && fListGenerated == false && objList)
   {
      fListGenerated = true;
      objList->showMatches(text);
   }
}

// 0x4bdc3c (slot 59)
void GuiActiveTextEdit::onKeyDown(const Event &event)
{
   timer.reset();
   fListGenerated = false;

   Parent::onKeyDown(event);
}

};
