// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCTextEdit, part p1a of FearGuiIRCTextEdit.cpp: retail 0x4c3c2c-0x4c3d24, addHistory alone (EXACT).
// NOT in the swaps list: dlgIRCChat_p3 calls it as IRCTextEdit_dc::addHistory (stand-in W-017), so the relink would not resolve until the lead lets
// dlgIRCChat_p.h use SimGui::GuiIRCTextEdit from ircTextEdit_p.h.
#include "ircTextEdit_p.h"

namespace SimGui
{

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

};
