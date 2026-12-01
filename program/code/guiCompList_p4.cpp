// Reconstruction (retail 1.000), Starsiege-only: part p4 of guiCompList.cpp, retail 0x4e8698-0x4e87c7 (the stock functions); no data. Bounds and evidence: guiCompList.cpp's first comment.
// Names are GUESSES (guiCompList_p.h).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e8698 (script name getComponentStock): the stock of a component; the mounted one counts one more
int GuiCompList::getComponentStock(CompRec *c)
{
   if (inventory)
   {
      int n = inventory->b[c->id];
      if (!lockedStock && c->id == mountedId)
         n++;
      return n;
   }
   else
   {
      if (techLevel != 0 && techLevel < c->techLevel)
         return 0;
      return -1;
   }
}

// 0x4e86e4 (script name getVehicleStock: the weapons by id)
int GuiCompList::getVehicleStock(WeaponRecView *w)
{
   if (inventory)
   {
      int n = inventory->a[w->id];
      if (!lockedStock && w->id == mountedId)
         n++;
      return n;
   }
   else
   {
      if (techLevel != 0 && techLevel < w->techLevel)
         return 0;
      return -1;
   }
}

// 0x4e872c (script name swapComponentStock)
bool GuiCompList::swapComponentStock(int oldId, int newId)
{
   if (oldId == newId)
      return false;
   bool r = false;
   if (oldId != 0)
   {
      inventory->b[oldId]--;
      if (inventory->b[oldId] == 0)
         r = true;
   }
   if (newId != 0)
   {
      if (inventory->b[newId] == 0)
         r = true;
      inventory->b[newId]++;
   }
   return r;
}

// 0x4e8780 (GUESS 0.3): the same for the weapon counts
bool GuiCompList::swapWeaponStock(int oldId, int newId)
{
   if (oldId == newId)
      return false;
   bool r = false;
   if (oldId != 0)
   {
      inventory->a[oldId]--;
      if (inventory->a[oldId] == 0)
         r = true;
   }
   if (newId != 0)
   {
      if (inventory->a[newId] == 0)
         r = true;
      inventory->a[newId]++;
   }
   return r;
}

};
