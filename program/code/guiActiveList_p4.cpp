// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveArray / SimGui::GuiActiveList, part p4 of guiActiveList.cpp (the draft with the
// bounds, evidence and notes on the functions that differ): GuiActiveList addObject, appendControl, relayout: retail 0x4f6f6c-0x4f7098. Layout and names (all GUESSES): guiActiveList.h.
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

#define IDITG_ENUMERATE_LIST    1100029     // the tag of every inspector row here (0x10c8fd)

namespace SimGui
{

// 0x4f6f6c (slot 23)
SimObject *GuiActiveList::addObject(SimObject *obj)
{
   SimObject *result = Parent::addObject(obj);
   appendControl(static_cast<Control *>(obj));
   return result;
}

// 0x4f6f90
void GuiActiveList::appendControl(Control *ctrl)
{
   Int32 pos = ends.size() != 0 ? ends.last() + 1 : 0;
   Int32 end;
   if (orientation == 1)
   {
      ctrl->position.y = pos;
      end = ctrl->extent.y + pos;
   }
   else
   {
      ctrl->position.x = pos;
      end = ctrl->extent.x + pos;
   }
   starts.push_back(pos);
   ends.push_back(end);
   if (orientation == 1)
      extent.y = end;
   else
      extent.x = end;
   resize(position, extent);
}

// 0x4f705c
void GuiActiveList::relayout()
{
   starts.clear();
   ends.clear();
   for (iterator i = begin(); i < end(); i++)
      appendControl(static_cast<Control *>(*i));
}

};
