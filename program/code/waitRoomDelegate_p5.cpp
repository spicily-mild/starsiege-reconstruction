// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part 5 of waitRoomDelegate.cpp: retail 0x53e040-0x53e1ec (setTabA .. setTabE, 428 B; no data).
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there); light header, no literals.
#include "waitRoomDelegate_p.h"

namespace SimGui
{

// 0x53e040 .. 0x53e1d0: five small dispatchers that hand one value to the pages (names GUESSES: the callers are in other files)
void WaitRoomDelegate::setTabA(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientChanged(v);
   PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
   if (info)
      info->selectPlayer(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientChanged(v);
   ((VehicleLab_g *) content->findControlWithTag(0x2259c))->refresh();
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerChanged(v);
}

void WaitRoomDelegate::setTabB(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientAdded(v);
   PlayerInfo_g *info = (PlayerInfo_g *) content->findControlWithTag(0x226c9);
   if (info)
      info->selectPlayer(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientAdded(v);
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerAdded(v);
}

void WaitRoomDelegate::setTabC(int v)
{
   Control *content = canvas->getContentControl();
   PageA_g *a = (PageA_g *) content->findControlWithTag(0x22921);
   if (a)
      a->onClientRemoved(v);
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientRemoved(v);
   GuiAdminController *c = (GuiAdminController *) content->findControlWithTag(0x229e9);
   if (c)
      c->playerRemoved(v);
}

void WaitRoomDelegate::setTabD(int v)
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onVehicleChanged(v);
   VehicleLab_g *lab = (VehicleLab_g *) content->findControlWithTag(0x2259c);
   lab->refresh();
   lab->setPhase(v);
}

void WaitRoomDelegate::setTabE()
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->showMissionName();
}

};
