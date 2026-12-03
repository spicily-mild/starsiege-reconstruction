// Reconstruction (retail 1.000), Starsiege-only: extra part x2 of vehCustController.cpp: retail 0x4f1fa0 selectWeaponMount (GUESS name).
#include "vehCustController_p.h"

struct LabWeapons2 { char pad[0x60]; Vector<WeaponMount> mounts; WeaponMount *mountAt(int i) { if (i >= mounts.size()) return 0; else return &mounts[i]; } };   // retail range test order (GUESS name)

static int weaponGroupIds[6] = { 8, 9, 10, 11, 12, 13 };

namespace SimGui
{

// 0x4f1fa0 (GUESS name): a weapon mount button was pressed: shows the component panel and fills it with the components that fit the mount
void GuiVehCustController::selectWeaponMount(int index)
{
   setPanelVisible(0x22560);
   WeaponArray *w = vehicle->weapons;
   if (w->mounts.size() >= index + 1)
   {
      WeaponMount *mount = ((LabWeapons2 *) w)->mountAt(index);
      Weapon *wp = mount->weapon;
      GuiCompList *list = dynamic_cast<GuiCompList *>(findControlWithTag(0x22564));
      i1cc = wp ? wp->typeId : 0;
      if (list)
      {
         if (isCampaignGame())
            list->labInventory = &labInventory;
         else
            list->labInventory = 0;
         list->buildComponentList(i1b0, weaponGroupIds[index], *(int *) ((char *) mount + 0x24), i1cc);
      }
   }
}

}
