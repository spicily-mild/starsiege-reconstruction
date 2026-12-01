// Reconstruction (retail 1.000), Starsiege-only: SimGui::MapViewDelegate, the delegate of the full-screen map view. Layout and names:
// mapViewDelegate_p.h (names GUESSES 0.3-0.4).
// Bounds (evidence, decided from the code): the file starts with the constructor 0x5471dc (first vtable user of vtable 0x6e680c; the 288 B
// before it, 0x5470bc, are SmkCinDelegate's vfunc 29, the previous file) and ends with the three Responder thunks 0x547b4c/54/5c (8 B each:
// add eax,-0x4c / jmp slot function; Responder table 0x6e68a0), i.e. at 0x547b64 where InputConfigDelegate's constructor (swapped part
// inputConfigDelegate_p1.cpp, file of its own) begins. Data: the file's literals start at 0x6e6717 (no ".sae/.dtb/.dtf" header literals:
// the file includes none of those headers), RTTI words, vtable 0x6e680c, Responder vtable 0x6e68a0. It includes console.h: every part emits the
// Vector<const char*> communals (lead pins them).
#include "mapViewDelegate_p.h"

namespace SimGui
{

// 0x5471dc (C30: emits the vtable and the Responder thunks)
MapViewDelegate::MapViewDelegate()
   : canvas(0), large(0), lastSize(0, 0)
{
   help = 0;
}

// 0x547228 (slot 32): the zoom-in / zoom-out / centre buttons act on the map control (tag 0x23493), the back button leaves the map view
DWORD MapViewDelegate::onMessage(SimObject *sender, DWORD msg)
{
   HudMapView *map;
   switch (msg)
   {
      case 0x23498:
         Console->setBoolVariable("$Client::InMapView", false);
         ((ActionCoordinator *) manager->findObject(ActionCoordinatorId))->onGameResume();
         return 0;
      case 0x23496:
         map = (HudMapView *) canvas->getContentControl()->findControlWithTag(0x23493);
         if (map)
            map->zoom(true);
         return 0;
      case 0x23497:
         map = (HudMapView *) canvas->getContentControl()->findControlWithTag(0x23493);
         if (map)
            map->zoom(false);
         return 0;
      case 0x2349b:
         map = (HudMapView *) canvas->getContentControl()->findControlWithTag(0x23493);
         if (map)
            map->resetView();
         return 0;
   }
   return Responder::onMessage(sender, msg);
}

// 0x5472d8 (slot 23): lay the buttons out again when the content control's size changed
void MapViewDelegate::preRender()
{
   Point2I size = canvas->getContentControl()->extent;
   if (size.x != lastSize.x || size.y != lastSize.y)
   {
      lastSize = size;
      layout();
   }
}

// 0x547324 (slot 13)
bool MapViewDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   help = new GuiSPHelpCtrl;
   Console->setBoolVariable("$Gui::ResumeNoFade", true);
   return true;
}

// 0x547390 (slot 25)
void MapViewDelegate::onGainDelegation()
{
   if (help)
      canvas->setHelpCtrl(help);
}

// 0x5473a4 (slot 24)
void MapViewDelegate::onLoseDelegation()
{
   help = 0;
   canvas->setHelpCtrl(0);
}

// 0x5473b4 (slot 29): the map view is left: cursor on again, layout reset, and a throw-away palette-mode object puts the palette back
void MapViewDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   // WORKAROUND (unknown 1999 cause): retail spills newGui (ecx) to a 4-byte stack slot at entry (push ecx / mov [esp],ecx) and never reads it; a dead reference
   // to the parameter makes bcc allocate that slot (also `Control **pp = &newGui;`). The real source probably passed the parameter on somewhere that was optimised out.
   Control *&keepSlot = newGui;
   Console->evaluate("clientCursorOn();", true);
   lastSize.set(0, 0);
   layout();
   HudPalModCtrl *pal = new HudPalModCtrl;
   manager->addObject(pal);
   pal->setPalMode(pal->palMode);
   manager->deleteObject(pal);
}

// 0x547428 (slot 33)
void MapViewDelegate::onKeyRepeat(const Event &event)
{
   if (event.diKeyCode != 1)
      onKeyDown(event);
}

// 0x547438 (slot 34): arrow / numpad keys scroll the map, +/- zoom, 5 centres, Delete clears the selection, Escape leaves
void MapViewDelegate::onKeyDown(const Event &event)
{
   GuiScrollCtrl *scroll = dynamic_cast<GuiScrollCtrl *>(canvas->getContentControl()->findControlWithTag(0x23494));
   if (event.diKeyCode == 1)
   {
      if (canvas->getTopDialog() && canvas->getTopDialog()->getTag() == 0x1adc2)
         return;
      onMessage(0, 0x23498);
      return;
   }
   HudMapView *map = (HudMapView *) canvas->getContentControl()->findControlWithTag(0x23493);
   if (!map)
      return;
   bool atLeft = map->position.x <= 0;
   bool atTop = map->position.y <= 0;
   switch (event.diKeyCode)
   {
      case 0xd3:
         map->clearSelection();
         break;
      case 0x4c:
         onMessage(0, 0x2349b);
         break;
      case 0x4a:
         onMessage(0, 0x23497);
         break;
      case 0x4e:
         onMessage(0, 0x23496);
         break;
      case 0x48:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::UpArrow);
         break;
      case 0x50:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::DownArrow);
         break;
      case 0x4b:
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::LeftArrow);
         break;
      case 0x4d:
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::RightArrow);
         break;
      case 0x47:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::UpArrow);
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::LeftArrow);
         break;
      case 0x49:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::UpArrow);
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::RightArrow);
         break;
      case 0x4f:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::DownArrow);
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::LeftArrow);
         break;
      case 0x51:
         if (atTop)
            scroll->scrollByRegion(GuiScrollCtrl::DownArrow);
         if (atLeft)
            scroll->scrollByRegion(GuiScrollCtrl::RightArrow);
         break;
      default:
         Responder::onKeyDown(event);
   }
}

// 0x547698: size and place the map's buttons (back, zoom in, zoom out, centre), the frame, the scroll control and the help text
void MapViewDelegate::layout()
{
   large = hudCanvasLarge(manager);
   Control *content = canvas->getContentControl();
   GuiButton *back = dynamic_cast<GuiButton *>(content->findControlWithTag(0x23498));
   GuiButton *zoomIn = dynamic_cast<GuiButton *>(content->findControlWithTag(0x23496));
   GuiButton *zoomOut = dynamic_cast<GuiButton *>(content->findControlWithTag(0x23497));
   GuiButton *center = dynamic_cast<GuiButton *>(content->findControlWithTag(0x2349b));
   Control *frame = content->findControlWithTag(0x23499);
   Control *spacer = content->findControlWithTag(0x2349a);
   Control *scroll = content->findControlWithTag(0x23494);
   GuiTextFormat *text = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x23495));
   int gap;
   if (!large)
   {
      gap = 2;
      back->extent.set(0x1e, 0x1c);
      back->loadPba("but_hud_back_low.pba");
      zoomIn->loadPba("but_hud_zoomin_low.pba");
      zoomOut->loadPba("but_hud_zoomout_low.pba");
      center->loadPba("but_hud_center_low.pba");
   }
   else
   {
      gap = 5;
      back->extent.set(0x28, 0x20);
      back->loadPba("but_hud_back.pba");
      zoomIn->loadPba("but_hud_zoomin.pba");
      zoomOut->loadPba("but_hud_zoomout.pba");
      center->loadPba("but_hud_center.pba");
   }
   zoomIn->extent = back->extent;
   zoomOut->extent = back->extent;
   spacer->extent = back->extent;
   center->extent = back->extent;
   back->position.set(gap, (content->extent.y - back->extent.y) - gap);
   zoomOut->position.set((content->extent.x - gap) - zoomOut->extent.x, back->position.y);
   zoomIn->position.set((zoomOut->position.x - gap) - zoomIn->extent.x, back->position.y);
   center->position.set((zoomIn->position.x - gap) - center->extent.x, back->position.y);
   spacer->extent.x = (center->position.x - gap * 3) - back->extent.x;
   spacer->position.set(back->position.x + back->extent.x + gap, back->position.y);
   frame->position.set(gap, gap);
   frame->extent.set(content->extent.x - gap - gap, back->position.y - gap - gap);
   scroll->position.set(1, 1);
   scroll->extent = frame->extent;
   scroll->extent -= 2;
   scroll->resize(scroll->position, scroll->extent);
   text->setFont(0, large == 1 ? 0x24a4b : 0x24a4a);
   text->position.set(3, 6);
   text->extent = spacer->extent;
   text->extent.x -= 6;
   if (help)
      help->setRect(text);
}

}
