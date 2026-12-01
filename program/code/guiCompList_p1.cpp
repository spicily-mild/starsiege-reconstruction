// Reconstruction (retail 1.000), Starsiege-only: part p1 of guiCompList.cpp, retail 0x4e8140-0x4e81f3 (onAdd, setVehicle, onRemove, onDeleteNotify); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e8140 (slot 13)
bool GuiCompList::onAdd()
{
   fontNameTagDisabled = 0x24e04;
   if (!SimpleText::onAdd())
      return false;
   loadFrame(0x29827);
   return true;
}

// 0x4e816c (GUESS 0.2)
void GuiCompList::setVehicle(Vehicle *v)
{
   if (vehicle)
      clearNotify(vehicle);
   vehicle = v;
   if (vehicle)
      deleteNotify(vehicle);
}

// 0x4e81a0
void GuiCompList::onRemove()
{
   clearList();
   if (vehicle)
      clearNotify(vehicle);
   vehicle = 0;
   Control::onRemove();
}

// 0x4e81d0
void GuiCompList::onDeleteNotify(SimObject *obj)
{
   SimSet::onDeleteNotify(obj);
   if (obj == vehicle)
      vehicle = 0;
}

};
