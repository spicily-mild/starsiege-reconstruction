// Reconstruction (partial file p5 of the HUD manager file B, Starsiege-only; retail 1.000 0x509b18-0x509dfc: removeTemporary, showMeter, hideMeter, sub_509c44, sub_509ca4, onRightMouseDown, processEvent, onActionEvent, onPreRender). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence.
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "simGuiCanvas.h"
#include "hudManager_p.h"

namespace SimGui
{

// 0x509b18 (GUESS name 0.3): removes the meters that belong to the vehicle (flag +0x1ea) and leaves the cursor mode
void HudManager::removeTemporary()
{
   for (int i = meters.size() - 1; i >= 0; i--)
   {
      HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[meters[i]].tag));
      if (m && m->mtrFlag1ea)
         removeMeter(meters[i]);
   }
   if (mode == 1)
      setMode(0);
}

// 0x509ba4 (GUESS name 0.3)
void HudManager::showMeter(Hud::MeterType type)
{
   HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[type].tag));
   if (m)
      m->hudSlot66();
}

// 0x509bf4 (GUESS name 0.3)
void HudManager::hideMeter(Hud::MeterType type)
{
   HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[type].tag));
   if (m)
      m->hudSlot67();
}

// 0x509c44 (GUESS name 0.2)
void HudManager::sub_509c44(Hud::MeterType type)
{
   HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[type].tag));
   if (m && m->hudSlot68())
      m->hudSlot76();
}

// 0x509ca4 (GUESS name 0.2): the same for every table row of one type
void HudManager::sub_509ca4(int type)
{
   for (int i = 0; i < 18; i++)
   {
      if (type == hudMeterTable[i].type)
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[i].tag));
         if (m && m->hudSlot68())
            m->hudSlot76();
      }
   }
}

// 0x509d18 (slot 56): with the cursor on, a right click opens the meter menu (the select popup) unless it is open
void HudManager::onRightMouseDown(const Event &evt)
{
   if (mode == 1)
   {
      HudMtrSelectPopUp *popup = dynamic_cast<HudMtrSelectPopUp *>(findControlWithTag(hudMeterTable[4].tag));
      if (popup && !popup->hudSlot68())
         popup->setItems(meters);
   }
   Parent::onRightMouseDown(evt);
}

// 0x509d90 (slot 8)
bool HudManager::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimActionEventType:
         return onActionEvent(static_cast<const SimActionEvent *>(event));
      default:
         return Parent::processEvent(event);
   }
}

// 0x509da8 (GUESS name 0.3): the action 0x7a17b toggles the cursor mode, unless a dialog is open
bool HudManager::onActionEvent(const SimActionEvent *event)
{
   if (root->getNumDialogs() != 0)
      return false;
   switch (event->action)
   {
      case 0x7a17b:
         setMode(mode == 0 ? 1 : 0);
         break;
   }
   return true;
}

// 0x509df0 (slot 43)
void HudManager::onPreRender()
{
   root->resetUpdateRegions();
}

};
