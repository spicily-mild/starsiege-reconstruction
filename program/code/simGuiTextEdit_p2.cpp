// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList, part p2 of simGuiTextEdit.cpp: retail 0x4e2f90-0x4e3043 (onKeyRepeat, onKeyDown, updateSize;
// onRender 0x4e3044 is simGuiTextEdit_x2.cpp, not exact). Bounds and evidence: simGuiTextEdit.cpp / the report. Names are GUESSES (0.3) unless guiTextEdit_p.h says.
// onRender is the base of GuiIRCListBox::onRender (guiIRCListBox.cpp 0x4c4b74), which draws the same rows plus icon columns.
#include <string.h>
#include "guiTextEdit_p.h"

namespace SimGui
{

// 0x4e2f90 (slot 67; 169th, from the twin file TextList_g_4e2f90.cpp, which named it TextList_g::onKeyRepeat): a held key repeats
// onKeyDown only while the list is the canvas's first responder
void GuiTextList::onKeyRepeat(const Event &event)
{
   if (root->getFirstResponder() == this)
      onKeyDown(event);
}

// 0x4e2fb0 (slot 59): arrow keys move the selection (0xc8 and 0xd0 are the DirectInput up / down scan codes), no modifier (0x30 = shift bits?) set
void GuiTextList::onKeyDown(const Event &event)
{
   if (getNumEntries() != 0)
   {
      switch (event.diKeyCode)
      {
         case 0xd0:
            if ((event.modifier & 0x30) == 0)
            {
               moveSelection(1);
               return;
            }
         case 0xc8:
            if ((event.modifier & 0x30) == 0)
            {
               moveSelection(0);
               return;
            }
      }
   }
   Parent::onKeyDown(event);
}

// 0x4e3004
void GuiTextList::updateSize()
{
   Point2I newExtent = extent;
   newExtent.y = getNumEntries() * cellHeight;
   resize(position, newExtent);
}

};
