// Reconstruction (retail 1.000): SimGui::GuiCompList::buildComponentList (agent wa_complist; GUESS name 0.3)
// Retail stores the 4th stack argument at +0x2fc and the 5th at +0x2f4 (Ghidra param_4/param_5): the declaration in
// guiCompList_p.h has the two parameter names the other way round (HEADER REQUEST: names only).
#include "guiCompList_p.h"
#include <m_base.h>

extern VectorPtr<MountableDefinition *> componentDefs;       // 0x71e064
extern VectorPtr<WeaponData *> weaponDefs;                  // 0x7208c0

namespace SimGui
{

// 0x4e83ac
void GuiCompList::buildComponentList(int tech, int slotKind, int p4, MountInfo *p5)
{
   m_fpuSetControlState(0xf7f);
   clearList();
   techLevel = tech;
   kind = slotKind;
   mountedId = (int) p4;
   mount = p5;
   skinMode = false;
   unsigned netFlags = vehicle->getNetFlags();
   bool lab = root->getContentControl()->getTag() == 0x186b3;
   unsigned k = kind;
   if (k < 8)
   {
      addCell(0);
      unsigned mask = allowedTypes(kind);
      VectorPtr<MountableDefinition *> list = componentDefs;
      for (int i = 0; i < list.size(); i++)
      {
         if ((!lab || (list[i]->techBase & netFlags) != 0) && (!lab || list[i]->fb0 != 0) && (list[i]->type & mask) != 0)
            addCell(list[i]->id);
      }
   }
   else if (k < 14)
   {
      addCell(0);
      VectorPtr<WeaponData *> list = weaponDefs;
      for (int i = 0; i < list.size(); i++)
      {
         if ((!lab || (list[i]->techBase & netFlags) != 0) && (!lab || list[i]->allowed))
            addCell(list[i]->id);
      }
   }
   else if (k == 14)
   {
      int n = buildSkinList();
      setSelected(n);
   }
   if (p5 == 0)
   {
      if (kind != 14)
         setSelected(0);
   }
   else
      selectId((int) p5);
   resize(position, extent);
   scrollToSelected();
}

}
