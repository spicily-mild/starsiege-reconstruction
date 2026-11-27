// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCTextEdit (class name RTTI, verified), retail 0x4c3a18-0x4c4034; back-port of Tribes
// FearGui::FGIRCTextEdit (tribes/program/code/FearGuiIRCTextEdit.cpp), but retail 1.000 is a different design: a per-control history Vector
// (limit 0..25 lines, saved by read/write and the inspector) instead of Tribes' 20-line global ring, Up/Down/Escape/Return handled in onKeyDown,
// no onAdd / onWake / getIRCText / becomeFirstResponder overrides (the thunks at the end forward to TextEdit's). Bounds (evidence): 0x4c3a18 is the
// constructor (calls GuiTextEdit::GuiTextEdit 0x4e269c; stores vtables 0x6ce704 / Responder 0x6ce820); 0x4c37e4-0x4c3a18 is the previous file
// (fearGuiIRCServerList). The file ends with the type-descriptor block 0x4c3fe4-0x4c4034 right before the constructor of GuiIRCView 0x4c4034.
// getClass (slot 5, 0x4c5b94) and the TaggedClass static are in another file's tail: no IMPLEMENT_PERSISTENT here.
#include "ircTextEdit_p.h"

namespace SimGui
{

// 0x4c3a18
GuiIRCTextEdit::GuiIRCTextEdit()
: historyLimit(0), historyPos(-1), history(5)
{
}

// 0x4c3a50 (slot 7)
GuiIRCTextEdit::~GuiIRCTextEdit()
{
}

// 0x4c3b28 (slot 59). Key codes are DirectInput: 1 Escape, 0x1c Return, 0xc8 Up, 0xd0 Down. Return sends the control's own tag down the responder
// chain (when the history is switched on); every other key goes to TextEdit::onKeyDown without GuiTextEdit's responder pass-through.
void GuiIRCTextEdit::onKeyDown(const Event &event)
{
   switch (event.diKeyCode)
   {
   case 0xc8:
      if (historyPos > 0)
      {
         historyPos--;
         setText(history[historyPos]->text);
      }
      break;

   case 0xd0:
      if (historyPos < history.size())
      {
         historyPos++;
         setText(historyPos < history.size() ? history[historyPos]->text : "");
      }
      break;

   case 1:
      setText("");
      break;

   case 0x1c:
      if (historyLimit)
         onMessage(this, getTag());
      break;

   default:
      lastKey = event.diKeyCode;
      setUpdate();
      TextEdit::onKeyDown(event);
      break;
   }
}

// 0x4c3c2c (GUESS name): remember a line; when more than historyLimit lines are held the oldest is dropped
void GuiIRCTextEdit::addHistory(const char *line)
{
   if (line)
   {
      Vector<HistoryLine *> &lines = history;
      HistoryLine *entry = new HistoryLine(line);
      lines.push_back(entry);
      historyPos = history.size();

      if (historyPos > historyLimit)
      {
         delete history[0];
         history.erase(0);
         historyPos--;
      }
   }
}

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

// 0x4c3e08 (slot 1)
Persistent::Base::Error GuiIRCTextEdit::write(StreamIO &sio, int version, int user)
{
   sio.write(1, &historyLimit);
   return Parent::write(sio, version, user);
}

};
