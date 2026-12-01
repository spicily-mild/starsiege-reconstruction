// FILE BOUNDS (decided by the textedit agent, 2026-11-26; evidence): the 1999 file that holds SimGui::GuiTextEdit's overrides and SimGui::GuiTextList
// is retail 0x4e269c-0x4e3b9b (the brief's 0x4e270c-0x4e3b9c was only a lower bound).
//  START 0x4e269c = the GuiTextEdit constructor (calls TextEdit::TextEdit 0x5be7f0, stores vtable 0x6d797c, Responder vtable 0x6d7a98 at +0x6c,
//  hFontEmpty = frameBma = 0, lastKey = 0, loseFocusMessage = 0, +0x1b0 (onSelectedCursorTag) = 0x224d8, colour444/448/44c/450 = 0xf2/0xee/0xec/0xf4);
//  the 56-byte function before it (0x4e2664, copies a control rect into +0x1b4..+0x1c8) is the tail of the GuiSPHelpCtrl file (0x4e250c-0x4e2663).
//  END 0x4e3b9b: the last vtable thunk of GuiTextList (0x4e3b94, add eax,-0x6c; jmp onMouseDown) ends at 0x4e3b9b; 0x4e3b9c is an unrelated
//  36-byte function (two delete calls on [ebx+4] and [ebx+8], the start of the next file, ending in nop padding to 0x4e3bc0).
//  Inside: 0x4e269c-0x4e2c8f GuiTextEdit (ctor, overrides, 11 thunks 0x4e2c38-0x4e2c8f), 0x4e2c90-0x4e3b9b GuiTextList (ctor 0x4e349c, the Vector<Entry>
//  trio 0x4e3a64-0x4e3ab0+, 10 thunks 0x4e3b4c-0x4e3b94 at the end). The constructors GuiActiveTextEdit / GuiEnterTextEdit / GuiIRCTextEdit are in
//  other files (their type descriptors lie at 0x4bdc60, 0x4bf4e8, 0x4c3f24). Parts of this file: p0a, p0b, p1-p7 (simGuiTextEdit_*.cpp).
// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextEdit, part p0a of simGuiTextEdit.cpp: retail 0x4e270c-0x4e27ff (loseFirstResponder,
// setColours, onMouseEnter, onKeyUp, onKeyDown). The retail decompilation labels some of these "GuiActiveTextEdit slot N": the functions sit in the
// vtables of all four subclasses (GuiTextEdit slot 58..60, 68); they are GuiTextEdit's. Names GUESSES (0.3) unless guiTextEdit_p.h says.
// 0x4e2800 (onRender, 736 B) follows in simGuiTextEdit_x3.cpp if reached.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e270c (slot 60): the "lost focus" message goes down the responder chain (Responder slot 14 = onMessage), then ActiveCtrl's own
bool GuiTextEdit::loseFirstResponder()
{
   if (loseFocusMessage)
      ((Responder *)this)->onMessage(this, loseFocusMessage);
   return ActiveCtrl::loseFirstResponder();
}

// 0x4e2734
void GuiTextEdit::setColours(Int32 a, Int32 b, Int32 c, Int32 d)
{
   colour444 = a;
   colour448 = b;
   colour44c = c;
   colour450 = d;
}

// 0x4e275c (slot 68): a click sound (client object 0x15, sound 0x708c8), then the responder default
void GuiTextEdit::onMouseEnter(const Event &event)
{
   Sfx::Manager *sfx = (Sfx::Manager *)manager->findObject(0x15);
   if (sfx)
      sfx->play(0x708c8);
   Responder::onMouseEnter(event);
}

// 0x4e278c (slot 58; was vfunc_58 until 2026-12-01): on key up the text goes to the control's console variable
void GuiTextEdit::onKeyUp(const Event &)
{
   setVariable(text);
}

// 0x4e2798 (slot 59): remembers the key; '<' and '>' are ignored; cursor, escape, tab and up / down keys are not passed on
void GuiTextEdit::onKeyDown(const Event &event)
{
   lastKey = event.diKeyCode;
   setUpdate();
   if (event.ascii != '<' && event.ascii != '>')
   {
      Parent::onKeyDown(event);
      switch (event.diKeyCode)
      {
         case 0xcb:
         case 1:
         case 0xf:
         case 200:
         case 0xcd:
         case 0xd0:
            return;
      }
      Responder::onKeyDown(event);
   }
}

};
