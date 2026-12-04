// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActionList, part 3 of guiActionList.cpp: retail 0x505f30-0x506094 (collect, 1 function, no literals).
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiActionList.h"

namespace SimGui
{

// 0x505f30: add the binding of the event in one map, if it has one, to the list (GUESS 0.3)
void GuiActionList::collect(GuiActionList::Category *m, Vector<ActionBinding> &out, const SimInputEvent *ev)
{
   ActionBinding b;
   SimActionMap::Node *node = m->map->findMatch(ev, false);
   if (node)
   {
      b.name = m->name;
      b.tag = node->action.action;
      b.map = m;
      b.event = node->event;
      out.push_back(b);
   }
}
};
