// Reconstruction (part 1 of the Vehicle file A event handlers, Starsiege-only; retail 1.000 0x46a88c-0x46ab2c: processEvent; matcher vehw14, 2026-12-05). Names are GUESSES (vehicle_w14_p.h).
// Bounds: file A (vehicle_m5.cpp holds the evidence): processEvent follows onDeleteNotify 0x46a71c and precedes baseMessageEvent 0x46ab2c; no file boundary inside.
// Own literal: "Camera" 0x6c5cb8 (ends on a dword at 0x6c5cc0).
// Retail has no exception frame here (the Ghidra output's state words are artefacts): a plain switch on the event type.
#include "grdBlock.h"
#include "grdFile.h"
#include "vehicle_w14_p.h"
#include "hudManager_p.h"
#include "esNavMarker_p.h"
#include "console.h"
#include <m_mat3.h>

// 0x46a88c (retail name Vehicle::processEvent)
bool Vehicle::processEvent(const SimEvent *ev)
{
   switch (ev->type)
   {
   case 0x40b:
      return baseActionEvent((const SimActionEvent *)ev);
   case 0x420:
      return sub_46c4d0((const TriggerEvent *)ev);
   case 0x451:
      return sub_46b4c0(ev);
   case 0x452:
      return sub_46b4cc((const ContactEvent *)ev);
   case 0x454:
      return sub_4abc20(this, ev);
   case 0x455:
      return sub_4abc30(this, ev);
   case 0x467:
      return sub_4abc90(this, ev);
   case 0x453:
      return sub_471e88(this, ev);
   case 0x466:
      return sub_471ee4(ev);
   case 0x401:
      return baseMessageEvent((const SimMessageEvent *)ev);
   case 0x464:
      return sub_4abca8(this, (const IssueOrderEvent *)ev);
   case 0x469:
      return sub_46b474(ev);
   case 0x403:
      ((SimGui::TSControl *)manager->findObject(0x28b))->setObject(this, 0);
      break;
   case 0x402:
      sub_4701c4();
      break;
   case 0x414:
      loadSoundAnimEvents();
      Console->setVariable("Camera", getName());
      if (!flag2fd)
      {
         SimGui::hudSub5093b8();
         SimGui::hudSetMode(false, false);
      }
      break;
   case 0x419:
      {
         const VehSelectEvent *se = (const VehSelectEvent *)ev;
         if (se->what == 0x1f)
         {
            unk6c5b04 = se->value;
            gFlag6b8f98 = se->value;
         }
      }
      break;
   case 0x46b:
      if (((const ESNavMarkerEvent *)ev)->marker)
      {
         ((const ESNavMarkerEvent *)ev)->marker->setEnabled(((const ESNavMarkerEvent *)ev)->enabled);
         sub_469130(((NavMarker *)((const ESNavMarkerEvent *)ev)->marker)->index198);
      }
      break;
   case 0x446:
      setPosition(((const VehTransformEvent *)ev)->tm, true);
      xform = ((const VehTransformEvent *)ev)->tm;
      break;
   default:
      return SimObject::processEvent(ev);
   }
   return true;
}
