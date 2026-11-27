// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCTextEdit, part p2 of FearGuiIRCTextEdit.cpp: retail 0x4c3d24-0x4c3e08 (inspectRead,
// inspectWrite, read). addHistory 0x4c3c2c is in FearGuiIRCTextEdit_p1a.cpp, write 0x4c3e08 is a swapped twin (BitmapBox_4c3e08). The first part (constructor, destructor, onKeyDown 0x4c3a18-0x4c3c2c) is not swapped: the constructor emits the vtable (C30) and
// onKeyDown differs (see FearGuiIRCTextEdit.cpp). The Vector<HistoryLine *> trio 0x4c3e40.. and the thunks follow in the first part's object.
#include "ircTextEdit_p.h"

namespace SimGui
{

// 0x4c3d24 (slot 11): field 0x62269 = the history size, 0..25 (GUESS name IDITG_IRC_HISTORY_SIZE)
void GuiIRCTextEdit::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);

   Int32 size;
   insp->read(0x62269, size);
   if (size >= 0 && size <= 25)
   {
      historyLimit = size;
      history.clear();
   }
}

// 0x4c3d70 (slot 12)
void GuiIRCTextEdit::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x62269, (Int32)historyLimit);
}

// 0x4c3db0 (slot 0)
Persistent::Base::Error GuiIRCTextEdit::read(StreamIO &sio, int version, int user)
{
   char size;
   sio.read(&size);
   history.clear();
   if (size >= 0 && size <= 25)
      historyLimit = size;
   return Parent::read(sio, version, user);
}

};
