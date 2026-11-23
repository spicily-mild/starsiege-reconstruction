// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActionList, part 2 of guiActionList.cpp: retail 0x505b08-0x505d30 (getSelected, getMapName, setBinding, isAxialEvent: 4 functions, no literals).
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "guiActionList.h"

namespace SimGui
{

// 0x505b08
SimActionMap::Node *GuiActionList::getSelected()
{
   if (selectedRow < 0 || numRows <= selectedRow)
      return 0;
   return &current->map->map[selectedRow];
}

// 0x505b40
const char *GuiActionList::getMapName()
{
   return current->name;
}

// 0x505b4c: bind an input event to a row's action: take the event away from every other action of the maps in use, map it,
// and for an axial value add the break event, then select the new row (GUESS 0.3)
void GuiActionList::setBinding(SimActionMap::Node *node, bool axial, float value)
{
   if (node->event.deviceType == SI_KEYBOARD)
   {
      if (node->event.modifier & SI_SHIFT)
         node->event.modifier |= SI_SHIFT;
      if (node->event.modifier & SI_CTRL)
         node->event.modifier |= SI_CTRL;
      if (node->event.modifier & SI_ALT)
         node->event.modifier |= SI_ALT;
   }
   Vector<ActionBinding> found(5);
   if (findBindings(&node->event, found))
   {
      for (int i = 0; i < found.size(); i++)
      {
         found[i].map->map->unmapEvent(&found[i].event);
         if (found[i].event.action == SI_MAKE)
         {
            found[i].event.action = SI_BREAK;
            found[i].map->map->unmapEvent(&found[i].event);
         }
      }
   }
   current->map->mapEvent(&node->event, &node->action, node->flags);
   if (axial)
   {
      node->event.action = SI_BREAK;
      node->action.fValue = value;
      current->map->mapEvent(&node->event, &node->action, node->flags);
      node->event.action = SI_MAKE;
   }
   pairNodes(current);
   numRows = current->unpaired;
   sort();
   SimActionMap::Node *match = current->map->findMatch(&node->event, false);
   setSelectedRow(0);
   for (int i = 0; i < current->map->map.size(); i++)
   {
      if (match == &current->map->map[i])
      {
         setSelectedRow(i);
         break;
      }
   }
   scrollSelectionVisible();
}

};
// 0x505d18: true for the events that report a range of values (axes, POV axes), false for buttons, POV directions and keys
bool isAxialEvent(const SimInputEvent *ev)
{
   switch (ev->objType)
   {
      case SI_BUTTON:
      case SI_UPOV:
      case SI_DPOV:
      case SI_LPOV:
      case SI_RPOV:
      case SI_KEY:
         return false;
   }
   return true;
}
