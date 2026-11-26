// Reconstruction (retail 1.000), Starsiege-only guess names: private header of recon/program/code/fearGuiIRCConnect.cpp and its parts
// (the IRC "connect" dialog control SimGui::GuiIRCConnectControl). Nothing else includes it. Evidence: RTTI 428 B (0x1ac = Control's size,
// so no members), vtable 0x6cde4c (52 slots: slot 7 the destructor 0x4c1808, slot 44 onWake 0x4c183c), Responder vtable at +0x6c
// (0x6cdf24, whose slot 0 is the Responder::onMessage override 0x4c1ad4 through the thunk 0x4c1d34). Names are GUESSES (0.4): the
// 1999 Tribes tree has no connect control (its login dialog is FGIRCLoginDlg, dlgIRCLogin.cpp); the control tags 0x233d5.. and the
// console variables ($IRC::NickName ...) are from the retail strings.
// Control 0x233d5 is a drop-down (a TextEdit with an array list: ComboBox_g::getArrayCtrl 0x4dd3a8 as in optionsDelegate_t.h),
// 0x233d7 / 0x233d8 are TextEdits (nick / real name), 0x233d9 / 0x233db check boxes whose state byte is at +0x3d8.
#ifndef _IRCCONNECT_P_H_
#define _IRCCONNECT_P_H_

#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCtrl.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

// was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList (RTTI 0x4c56fc; simGuiTextEdit_p0a..p7 define these members)
namespace SimGui
{
class GuiTextList
{
public:
   int findEntry(const char *text);        // 0x4e3280 (swapped twin)
   void clear();                           // 0x4e3260
   int getNumEntries();                    // 0x4e3504
   void addEntry(const char *text);        // 0x4e36b0
   void setSelected(int index);            // 0x4e3838
   int getSelectedIndex();                 // 0x4e3884 (GUESS name 0.3: returns the selected row, -1 = none; was getSelected)
};
};
typedef SimGui::GuiTextList TextList_g;    // was the stand-in struct TextList_g

#define IC_V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();

namespace SimGui
{
// The drop-down / text edit controls reached by tag: only the calls used here. setText is virtual slot 65 (+0x104).
class TextEdit
{
public:
   IC_V10(a) IC_V10(b) IC_V10(c) IC_V10(d) IC_V10(e) IC_V10(f)
   virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4();
   virtual void setText(const char *text);      // slot 65 (GUESS name 0.5)
   void getText(char *buffer);                  // 0x5be88c
};
};

namespace SimGui
{
class GuiComboBox : public TextEdit
{
   // was ComboBox_g (stand-in, 2026-11-26): the real class is SimGui::GuiComboBox (RTTI; guiCombo_p.h)
public:
   TextList_g *getArrayCtrl();             // 0x4dd3a8
};
}

struct CheckBox_g { char pad[0x3d8]; bool set; };   // +0x3d8 the check state (read and written by retail 0x4c183c / 0x4c1ad4)

namespace SimGui
{

class GuiIRCConnectControl : public Control
{
private:
   typedef Control Parent;
public:
   GuiIRCConnectControl();                                       // 0x4c17ec
   virtual ~GuiIRCConnectControl();                              // 0x4c1808 (slot 7)
   virtual void onWake();                                        // 0x4c183c (slot 44)
   virtual DWORD onMessage(SimObject *sender, DWORD msg);        // 0x4c1ad4 (Responder::onMessage, thunk 0x4c1d34)
   DECLARE_PERSISTENT(GuiIRCConnectControl);
};

};

#endif
