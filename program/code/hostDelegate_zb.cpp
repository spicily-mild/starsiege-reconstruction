// Reconstruction (retail 1.000), Starsiege-only: part zb of the host-game screen file (hostDelegate.cpp): setWeaponFilter, setItemFilter, 0x532d54-0x533084 (wd_host_b 2026-12-03). Bounds, layout and guessed names: hostDelegate.cpp.
// Compiler note: the count of set kind bits is read from def->flags (no cached local), which gives retail's count=eax / flags=edx.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

namespace SimGui
{
void HostDelegate::setWeaponFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea7);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         WeaponDef_rd *def = findWeaponData(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 1:
               {
                  int count = 0;
                  if (def->flags94 & 2)
                     count++;
                  if (def->flags94 & 1)
                     count++;
                  if (def->flags94 & 4)
                     count++;
                  if (count > 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               }
               case 2:
                  if ((def->flags94 & 2) && (def->flags94 & ~2) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if ((def->flags94 & 1) && (def->flags94 & ~1) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if ((def->flags94 & 4) && (def->flags94 & ~4) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 5:
                  if (def->flagd4)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 6:
                  if (!def->flagd4)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 7:
                  if (def->flagd5 || def->id == 0x6e || def->id == 0x96)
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

void HostDelegate::setItemFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22bdb);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         ItemDef_rd *def = findComponent(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 1:
               {
                  int count = 0;
                  if (def->flags14 & 2)
                     count++;
                  if (def->flags14 & 1)
                     count++;
                  if (def->flags14 & 4)
                     count++;
                  if (count > 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               }
               case 2:
                  if ((def->flags14 & 2) && (def->flags14 & ~2) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if ((def->flags14 & 1) && (def->flags14 & ~1) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if ((def->flags14 & 4) && (def->flags14 & ~4) == 0)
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

}
