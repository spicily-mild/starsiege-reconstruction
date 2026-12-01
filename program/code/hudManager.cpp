// Reconstruction (retail 1.000, Starsiege-only): the HUD manager, SimGui::HudManager (RTTI 648 B, base SimGui::TSControl, vtable 0x6dc7d8) and Hud::HudLayout (0x290 B, tag 'ESh l').
// This file is the complete draft of file B (0x509120-0x50a454, SimGui::HudManager); file A (0x508aa0-0x509120, the meter table, Hud::HudLayout) is hudManager_p1.cpp and hudManager_p2.cpp. The parts hudManager_pN.cpp are cut from the drafts (recon/program/tools_hudmgr/mkparts.py); every name is a GUESS (see hudManager_p.h) except those fixed by swapped callers
// (HudManager::setVehicle, HudManager::show, HudManager::sub_509ca4, SimGui::hudChatShowAlways/Override).
//
// FILE BOUNDS (evidence, hudmgr 2026-11-22). The brief's range 0x508aa0-0x50a548 is TWO 1999 files plus the start of a third:
//  * file A = 0x508aa0-0x509120. Start: the nine 8-byte Responder thunks 0x508a58-0x508a98 end the file before it (the GUI class end marker, a vtable of the previous class at 0x6dc260-0x6dc274), and
//    the meter table 0x6dc274 (18 rows of 28 B, the first data of this file) is followed by ".sae .dtb .dtf" and the table's class names. Contents: hudCanvasLarge 0x508aa0, Hud::HudLayout (getClass 0x508b04 slot 5, constructor
//    0x508b0c = first user of vtable 0x6dc698, get 0x508b70, write 0x508d80, read 0x508e54), the end block: static initialiser/destructor of the registration object HudLayout::t (0x6dc5c8, 0x508f60/0x508fa8), the empty element
//    constructor 0x508fb8, the type descriptors 0x508fbc and 0x50903c, the inline destructor 0x509014, TaggedClass<HudLayout>::create/dump/initFields (0x5090ac-0x5090e8), the inline virtuals processEvent/processQuery
//    (0x5090f0, 0x5090f4) and the TaggedClass destructor 0x5090f8. End: 0x509120, where the next file's helper set begins.
//  * file B = 0x509120-0x50a454. Start: a copy of the Axis/Timer helper set (0x509120-0x509214: Timer::getElapsed/reset callers, getters; not written, the delinker keeps it), then the HudManager constructor 0x509214
//    (first user of vtable 0x6dc7d8). Data 0x6dc6f4 (the two flags SimGui::hudChatShowAlways/Override, 2 B), ".dtb .dtf .sae" (grdBlock.h, grdFile.h, simAction.h in that order), the literals of onAdd/setMode/onRender/resize
//    (0x6dc705-0x6dc762), then the communal vtables of SimLoseFocusEvent (0x6dc770) and SimGainFocusEvent (0x6dc7a4) and the HudManager vtable 0x6dc7d8 + the Responder vtable 0x6dc8cc. End: the Vector<Hud::MeterType> instances
//    (dtor 0x50a204, ctor 0x50a234, copy constructor 0x50a250, resize 0x50a294), the type descriptors 0x50a32c/0x50a3a4, the SimLoseFocusEvent/SimGainFocusEvent destructors 0x50a388/0x50a400 and the seven Responder thunks
//    0x50a41c-0x50a44c; the next file (0x50a454, inline getters of a HudMtr class; its own helper set) starts after the last thunk.
//
// STATUS. Exact (funcdiff identical): hudCanvasLarge, HudLayout constructor/get/write/read, HudManager constructor, findHitControl, hudSetMode, hudSub5093b8, onAdd, onRemove, onDeleteNotify, setVehicle, removeTemporary, showMeter,
// hideMeter, sub_509c44, sub_509ca4, onRightMouseDown, processEvent, onActionEvent, onPreRender, resize, setStatusText, sub_50a1b8, setStatusVisible. Functional (register choice only, funcdiff -S identical): show (0x5098ac: the tag expression goes through ecx and edx where retail uses edx and eax), removeMeter (m and the vector pointer swap edi/ebp; 3 B longer
// because [ebp] needs a displacement). Not exact: onRender (the load of the manager pointer is hoisted above the sound id in retail), onWake (retail keeps `this` and the loop counter on the stack; ours in registers),
// setMode (two differences that the headers decide: HudBaseCtrl::hudSlot64 takes a bool in retail, simGuiHud.h declares none; and the inline SimEvent constructor of simEv.h expands with other temporaries and a frame of
// 0x14 instead of 0xc).
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "simGuiCanvas.h"
#include "hudManager_p.h"
#include "vehicle_p.h"           // Vehicle (+0x514 computerOn, sub_46f0ac); was a stub in hudManager_p.h (W-046)
#include "simTagDictionary.h"
#include "simGame.h"

namespace SimGui
{

// 0x509214
HudManager::HudManager()
{
   player = 0;
   mode = 0;
   computerTime = 0;
   for (int i = 0; i < 2; i++)
      status[i] = 0;
}

// 0x50926c (slot 36): the control under a point; the hit-test of a HUD meter whose flag +0x1c8 is clear is skipped
Control *HudManager::findHitControl(const Point2I &pt)
{
   Point2I ptemp = pt;
   iterator i;
   for (i = end();;)
   {
      if (i == begin())
         break;
      i--;
      Control *ctrl = dynamic_cast<Control *>(*i);
      if (ctrl->flags.test(Visible) && ctrl->pointInControl(ptemp))
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(ctrl);
         if (m && !m->hudFlag1c8)
            continue;
         ptemp.x -= ctrl->position.x;
         ptemp.y -= ctrl->position.y;
         return ctrl->findHitControl(ptemp);
      }
   }
   return this;
}

bool hudChatShowAlways;      // 0x6dc6f4 (GUESS 0.2 in simGuiHudChat.cpp, written by hudSetMode; the layout flag of resize)
bool hudChatShowOverride;      // 0x6dc6f5

// 0x509350 (GUESS name 0.3): remembers the two flags (hudChatShowAlways: the 16:10 letterbox layout) and lays the HUD out again
void hudSetMode(bool a, bool b)
{
   hudChatShowAlways = a;
   hudChatShowOverride = b;
   SimManager *manager = SimGame::get()->getManager(SimGame::CLIENT);
   HudManager *hud = dynamic_cast<HudManager *>(manager->findObject(0x28b));
   if (hud)
      hud->resize(hud->position, hud->extent);
}

// 0x5093b8 (GUESS name 0.2): looks the HUD manager up and returns it (the orbit camera calls setStatusVisible on the result; was void until W-049)
HudManager *hudSub5093b8()
{
   SimManager *manager = SimGame::get()->getManager(SimGame::CLIENT);
   return dynamic_cast<HudManager *>(manager->findObject(0x28b));
}

// 0x5093fc (slot 44): the two status windows, children of the content control
void HudManager::onWake()
{
   for (int i = 0; i < 2; i++)
   {
      HudSimpleText *w = new HudSimpleText;   // was HudStatusWin
      status[i] = w;
      w->sets[0].fontTag = 0x24a46;
      w->sets[1].fontTag = 0x24a47;
      manager->addObject(w);
      root->getContentControl()->addObject(status[i]);
      status[i]->setVisible(false);
      status[i]->hudFlag1bc = false;
      status[i]->hudSlot63(status[i]->hudScale);
   }
   resize(position, extent);
}

// 0x5094d4 (slot 13)
bool HudManager::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (Console->getBoolVariable("$Gui::NoAutoCreate"))
      return true;
   manager->assignId(this, 0x28b);
   HudMtrSelectPopUp *popup = new HudMtrSelectPopUp;
   manager->addObject(popup);
   addObject(popup);
   show(9);
   HudBitmapCtrl *hint = new HudBitmapCtrl;   // was HudHintWin
   manager->addObject(hint);
   manager->assignId(hint, 0x276);
   addObject(hint);
   hint->hudSlot63(Point2F(0.65f, 0.0f));
   hint->setBitmapTag(0x2712d, 0);
   hint->setBitmapTag(0x2712e, 1);
   hint->shown = false;
   resize(position, extent);
   return true;
}

// 0x5095ec (slot 14)
void HudManager::onRemove()
{
   if (player)
      clearNotify(player);
   player = 0;
   Parent::onRemove();
}

// 0x509614 (slot 18)
void HudManager::onDeleteNotify(SimObject *obj)
{
   Parent::onDeleteNotify(obj);
   if (obj == player)
   {
      removeTemporary();
      player = 0;
   }
}

// 0x509640 (name as tank_p.h): the vehicle the HUD follows; its computer-on state is copied
void HudManager::setVehicle(Vehicle *obj)
{
   if (player)
   {
      clearNotify(player);
      onDeleteNotify(player);
   }
   player = obj;
   if (player)
   {
      computerOn = player->computerOn;
      deleteNotify(player);
   }
}

// 0x509690 (GUESS name 0.3): mode 1 = the mouse cursor is on (the meters are made clickable), mode 0 = playing
void HudManager::setMode(int newMode)
{
   if (newMode != mode)
   {
      mode = newMode;
      HudMtrSelectPopUp *popup = dynamic_cast<HudMtrSelectPopUp *>(findControlWithTag(hudMeterTable[4].tag));
      if (newMode == 0)
      {
         if (popup && popup->hudSlot68())
            hideMeter((Hud::MeterType) 4);
         root->mouseUnlock();
         Console->evaluate("clientCursorOff();", false);
         if (player)
            SimGainFocusEvent::post(player);
      }
      else
      {
         Console->evaluate("clientCursorOn();", false);
         if (player)
            SimLoseFocusEvent::post(player);
         if (popup)
            popup->setItems(meters);
      }
      for (int i = 0; i < meters.size(); i++)
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[meters[i]].tag));
         if (m)
            m->hudSlot64(newMode == 1);   // retail: cmp ebp,1; sete dl (66th: hudSlot64 takes the bool now)
      }
   }
}

// 0x5098ac (name as tank_p.h): puts a meter on screen (making it from the table when it does not exist)
void HudManager::show(int panel)
{
   Hud::MeterType type = (Hud::MeterType) panel;
   int group = hudMeterTable[type].type;
   for (int i = 0; i < meters.size(); i++)
   {
      if (group == hudMeterTable[meters[i]].type)
         removeMeter(meters[i]);
   }
   HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[type].tag));
   if (!m)
   {
      SimObject *obj = (SimObject *) Persistent::AbstractTaggedClass::create(hudMeterTable[type].className);
      m = dynamic_cast<HudMtrCtrl *>(obj);
      if (m->mtrFlag1ea)
         m->target = reinterpret_cast<HudVehicle *>(player);
      m->setTag(hudMeterTable[type].tag);
      m->hudInt1e4 = type;
      manager->addObject(obj);
      addObject(obj);
      meters.push_back(type);
   }
   Hud::HudLayout *layout = (Hud::HudLayout *) manager->findObject(0x27b);
   if (!layout || layout->entry[hudMeterTable[type].type].visible)
      showMeter(type);
   else
      hideMeter(type);
   Control *popup = findControlWithTag(hudMeterTable[4].tag);
   if (popup)
   {
      objectList.removeStable(popup);
      objectList.pushBack(popup);
   }
}

// 0x509a48 (GUESS name 0.3): takes a meter off the screen and deletes it
void HudManager::removeMeter(Hud::MeterType type)
{
   HudMtrCtrl *m;
   for (int i = 0; i < meters.size(); i++)
   {
      if (type == meters[i])
      {
         m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[type].tag));
         if (!m)
            return;
         meters.erase(i);
         removeObject(m);
         manager->deleteObject(m);
         if (root)
            root->rebuildTabList();
         return;
      }
   }
}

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

// 0x509dfc (slot 30): follows the vehicle's computer-on flag (at most every 2 seconds) and tells the meters and the player
void HudManager::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (player && player->computerOn != computerOn && (!computerOn || computerTime + 2.0f <= manager->getCurrentTime()))
   {
      computerOn = player->computerOn;
      if (computerOn)
      {
         computerTime = manager->getCurrentTime();
         player->sub_46f0ac();
      }
      for (int i = 0; i < meters.size(); i++)
      {
         HudMtrCtrl *m = dynamic_cast<HudMtrCtrl *>(findControlWithTag(hudMeterTable[meters[i]].tag));
         if (m && m->mtrFlag1ea)
            hudMeterShow(m, computerOn);
      }
      if (!Console->getBoolVariable("$muteComputer"))
      {
         Sfx::Manager::Play(manager, computerOn ? 0x706df : 0x706e0);   // the soundFX.h inline (was: findObject(0x15), hudPlaySound
                                                                        // stand-in, int sound + sound++: 97.4%); SAME-SHAPE 2026-11-30
      }
      else
         Console->setBoolVariable("$mutComputer", true);
   }
   Parent::onRender(sfc, offset, updateRect);
}

// 0x509f6c (slot 32): the HUD covers the canvas; in the letterbox layout (hudChatShowAlways) it is 0.6 of the width high, centred, between two black bars
void HudManager::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Canvas *canvas = (Canvas *) manager->findObject("simCanvas");
   Control *content = canvas->getContentControl();
   if (content)
   {
      Control *barTop = content->findControlWithTag(0x223c1);
      Control *barBottom = content->findControlWithTag(0x223c2);
      if (hudChatShowAlways)
      {
         extent.x = canvas->getClientSize().x;
         extent.y = (int) (extent.x * 0.6f);
         position.x = 0;
         if (canvas->getClientSize().y <= extent.y)
         {
            extent.y = canvas->getClientSize().y;
            position.y = 0;
         }
         else
            position.y = (canvas->getClientSize().y - extent.y) >> 1;
         if (barTop && barBottom)
         {
            barTop->setVisible(true);
            barBottom->setVisible(true);
            barTop->position.set(0, 0);
            barTop->extent.set(extent.x, position.y - 1);
            barTop->mbOpaque = true;
            barTop->fillColor = 0;
            barBottom->position.set(0, position.y + extent.y + 1);
            barBottom->extent.set(extent.x, canvas->getClientSize().y - barBottom->position.y);
            barBottom->mbOpaque = true;
            barBottom->fillColor = 0;
         }
      }
      else
      {
         extent = canvas->getClientSize();
         position.set(0, 0);
         if (barTop && barBottom)
         {
            barTop->setVisible(false);
            barBottom->setVisible(false);
         }
      }
      Control::resize(position, extent);
   }
}

// 0x50a190 (GUESS name 0.3)
void HudManager::setStatusText(int index, const char *text)
{
   if (status[index])
   {
      status[index]->setText(text);
      status[index]->update();
   }
}

// 0x50a1b8 (GUESS name 0.2)
void HudManager::sub_50a1b8(int index, Point2F scale)
{
   if (status[index])
      status[index]->hudSlot63(scale);
}

// 0x50a1e8 (GUESS name 0.3)
void HudManager::setStatusVisible(int index, bool visible)
{
   if (status[index])
      status[index]->setVisible(visible);
}

};
