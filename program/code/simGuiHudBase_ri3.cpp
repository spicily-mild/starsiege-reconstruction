// Reconstruction (partial file of the HudBaseCtrl / HudSimpleText file, retail 1.000 0x512460-0x5125d8: HudMapView issueOrder (GUESS 0.2), the click acting on the selected squadmate by what hitKind() reports: drop a nav marker, order guard/formation/attack through console commands). Needs console.h: emits the Vector<const char*> communals (the lead pins them). Class header: code/hudMapOrd_p.h (copy of hudMapZoom_p.h plus issueOrder). 153rd run wf_hudbase_b.
#include "code/hudMapOrd_p.h"
#include <string.h>
#include <stdio.h>
#include "console.h"

namespace SimGui
{

// 0x512460 (GUESS 0.2): a click with something selected issues an order by what kind of hit hitKind() found; 0 and 1 and unknown cases only click
void HudMapView::issueOrder(float x, float y)
{
   if (selIcon == 0)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x706e1);
      return;
   }
   Console->evaluatef("$Order::Recipient = \"PlayerSquad\\\\squadmate%d\";", selIcon->int4c);
   switch (hitKind())
   {
   case 2:
      Console->evaluatef("playerDropNavMarker(%f, %f);", y, x);
      selIcon = 0;
      break;
   case 3:
      Console->evaluatef("orderSquadMate($Order::Recipient, \"guard\", %f, %f, 0);", y, x);
      selIcon = 0;
      break;
   case 4:
      Console->evaluate("order($Order::Recipient, \"formation\");", true, 0, 0);
      selIcon = 0;
      break;
   case 5:
      Console->evaluatef("order($Order::Recipient, \"guard\", %d);", hoverIcon->id);
      selIcon = 0;
      break;
   case 6:
      Console->evaluatef("order($Order::Recipient, \"attack\", %d);", hoverIcon->id);
      selIcon = 0;
      break;
   default:
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x706e1);
      break;
   }
   }
}

}
