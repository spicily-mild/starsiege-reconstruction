// Reconstruction (retail 1.000), Starsiege-only: SimGui::InputConfigDelegate, part x2: one function at 0x549480 (286 B), split from the
// inputConfigDelegate.cpp draft. Layout and names: inputConfigDelegate.cpp, inputConfigDelegate_p.h.
#include "simAction.h"          // for their literals only: retail _DATA has ".sae", ".dtb", ".dtf" before the first literal (C38)
#include "grdBlock.h"
#include "grdFile.h"
#include "inputConfigDelegate_p.h"

namespace SimGui
{

// 0x549480: take the default flags and values of option number `index` of the action's defaults (axial or button list) into the binding
void InputConfigDelegate::loadDefaults(int index)
{
   Control *dlg = canvas->getTopDialog();
   if (!dlg || dlg->getTag() != 0x1adc4)
      return;
   {
      if (isAxialEvent(&node.event))
      {
         InputConfig::AxialDefault *a = &def->axials[index];
         node.flags = 0;
         if (a->axisFlipped)
            node.flags |= 4;
         if (a->centered)
            node.flags |= 8;
         node.action.deadZone = 0;
         if (a->deadzone != 0.0f)
         {
            node.flags |= 0x40;
            node.action.deadZone = a->deadzone;
         }
         node.action.scale = 1.0f;
         if (a->scale != 0.0f)
         {
            node.flags |= 0x80;
            node.action.scale = a->scale;
         }
         switch (a->rangeType)
         {
         case 1:
            node.flags |= 0x10;
            break;
         case 2:
            node.flags |= 0x20;
         }
         node.action.fValue = 0;
         axial = false;
         return;
      }
      InputConfig::ButtonDefault *b = &def->buttons[index];
      node.flags = 0;
      node.flags |= 2;
      axial = b->makeBreakPaired;
      axialValue = b->breakValue;
      node.action.fValue = b->makeValue;
      node.action.scale = 1.0f;
      node.action.deadZone = 0;
   }
}

};

