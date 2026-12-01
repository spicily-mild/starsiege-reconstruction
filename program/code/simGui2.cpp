// Reconstruction (retail 1.000, Starsiege-only), partial file simGui2: HudMtrIntDamage::updateLines (GUESS 0.2), retail 0x524284-0x5244c4.
// Bounds (evidence): 0x5241a8-0x524284 is simGuiHud_p9 (nextLine, slot-76 setter); 0x5244c4 and 0x5244c8 are empty 4 B returns (inline virtuals
// of the class), 0x5244cc-0x524510 are the nine 8 B Responder thunks (add eax,-0x6c; jmp ActiveCtrl/HudBaseCtrl::...) and 0x524514 starts
// simGuiHudIntDamage_p0 (chat helpers, another 1999 file). The class is HudMtrIntDamage of the IntDamage HUD file 0x523a30-0x5246b8 (see
// simGuiHud.cpp); the thunks and empty virtuals are emitted with the class vtable (constructor 0x523a30), so they cannot be written apart.
// The callee 0x462398 is Damage::getPart(int) (esDamage_p1; the draft's findSystemEntry was a stand-in; the status list at +0x234 is the vehicle's Damage part, GUESS 0.3).
// Body: the draft of simGuiHud.cpp (not copied from anywhere else); no new header; no _DATA of its own besides the format literal.
#include <g_surfac.h>
#include <g_font.h>
#include "simGuiHud.h"
#include <string.h>
#include <stdio.h>
#include "simTagDictionary.h"
#include "esDamage.h"
// Vehicle::announce 0x474d98 (H-020: the HudVehicle::announce stand-in is folded into it). vehicle_p.h cannot be included here (its Damage/ESDamage
// stand-ins clash with esDamage.h), so only the member that is called is declared (same signature as vehicle_p.h:971).
class Vehicle { public: void announce(int msg, const char *text); };

namespace SimGui
{

// 0x524284
void HudMtrIntDamage::updateLines(HudStatusList *list)
{
   int y = 0;
   listCtrl->extent.y = 0;
   Control::iterator it = listCtrl->begin();
   TextWrap *tw = nextLine(&it, y);
   y += tw->extent.y + 4;
   bool any = false;
   for (int i = 0; i < sysIds.size(); i++)
   {
      Damage::Component *e = reinterpret_cast<Damage *>(list)->getPart(sysIds[i]);
      if (e->health < 0.9999f * e->maxHealth)
      {
         int ann = (target->statusFlags & 0x400) != 0;
         if (!ann)
         {
            target->statusFlags |= 0x400;
            reinterpret_cast<Vehicle *>(target)->announce(0x72c17, 0);
         }
         any = true;
         tw = nextLine(&it, y);
         const char *name;
         const char *nm = reinterpret_cast<const char *>(e->field8);
         if (nm)
            name = nm;
         else if (e->tag != -1)
            name = SimTagDictionary::getString(manager, e->tag);
         else
            name = SimTagDictionary::getString(manager, 0x1fc77);
         char buf[128];
         sprintf(buf, "%s: %i%", name, (int)(e->health / e->maxHealth * 100.0f));
         tw->setText(buf);
         tw->extent.y = tw->getMinYExtent();
         y += tw->extent.y;
      }
   }
   while (listCtrl->end() != it)
   {
      SimObject *o = *it;
      listCtrl->removeObject(o);
      manager->deleteObject(o);
   }
   listCtrl->extent.y = y;
   if (!any)
      listCtrl->extent.y += tw->extent.y;
   extent.y = listCtrl->extent.y + 6;
}

};
