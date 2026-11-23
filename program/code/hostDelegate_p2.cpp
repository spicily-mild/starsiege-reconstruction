// Reconstruction (retail 1.000), Starsiege-only, PART 2 of the host-game screen's file (hostDelegate.cpp; retail 0x532c30-0x532d54: setVehicleFilter; 289 B, no literal data). Bounds, layout and names:
// hostDelegate.cpp and recruitDelegate_p.h; this part uses the light header hostDelegate_t.h (no ".sae" literals in front of its data).
#include "hostDelegate_t.h"

namespace SimGui
{

// 0x532c30: the vehicle filter buttons (none / ... ): checks the vehicle buttons the filter lets through and stores the state in the definitions
void HostDelegate::setVehicleFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea6);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         VehDef_rd *def = findVehicleDefinition(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 2:
                  if (def->kind == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 1:
                  if (def->kind == 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if (def->flags8 & 2)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if (def->flags8 & 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
            }
            def->allowed = b->checked;
         }
      }
   }
}

};
