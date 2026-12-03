// Reconstruction (retail 1.000), Starsiege-only: SimGui::WaitRoomDelegate, part x3 of waitRoomDelegate.cpp: retail 0x53def4-0x53e3bc
// (checkVehicleAllowed, setTabA .. setTabE, setHelpTagText). Parts x1, p5 and x2 merged (2026-12-03): x1's literals end at 0x6e5432 and
// x2's begin there, mid-dword, so no cut is possible between them; p5 (no data) lay between their code.
// Cut out of the whole-file draft waitRoomDelegate.cpp (bounds and evidence there).
// x1: retail compares `edi, ecx` (playerId first); `playerId == (int) manager->getId()` gives that, the plain form emits `cmp ecx, edi` (wa_waitroom, 2026-12-03).
// x2: loops copy with a delayed increment (push_back(*p); p++), as retail does.
#include "waitRoomDelegate_p.h"
#include "tVector.h"

namespace SimGui
{

// 0x53def4: the server answered a ready request (reason: 1..4 = why the player's vehicle was refused)
void WaitRoomDelegate::checkVehicleAllowed(int playerId, int reason)
{
   Control *content = canvas->getContentControl();
   PageB_g *b = (PageB_g *) content->findControlWithTag(0x22985);
   if (b)
      b->onClientChanged(playerId);
   if (playerId == (int) manager->getId())
   {
      PlayerManager *pm = findPlayerManager(manager);
      if (pm)
      {
         PlayerRep_g *rep = pm->findClient(playerId);
         if (rep)
         {
            if (ready && !rep->flagC8)
            {
               setButtonsEnabled(false);
               switch (reason)
               {
               case 1:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd41));
                  break;
               case 2:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd48));
                  break;
               case 3:
                  Console->setVariable("Dlg::Error", SimTagDictionary::getString(manager, 0x1fd49));
                  break;
               case 4:
                  Console->setVariable("Dlg::Error", "Your Vehicle Type is not allowed on this server");
                  break;
               }
               canvas->onMessage(0, 0x1adb4);
               ready = false;
            }
            updateButtons();
         }
      }
   }
}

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

// 0x53e1ec: format a message with <tTAG> references to tag-dictionary strings into the TextFormat control, then lay the lists out
void WaitRoomDelegate::setHelpTagText(const char *text)
{
   Control *content = canvas->getContentControl();
   GuiTextFormat *format = dynamic_cast<GuiTextFormat *>(content->findControlWithTag(0x22b7a));
   Vector<char> buffer;
   buffer.setSize(0x800);
   buffer.clear();
   if (text)
   {
      const char *p = text;
      while (*p)
      {
         if (strnicmp(p, "<t", 2) == 0)
         {
            char name[256];
            p += 2;
            int n = 0;
            char *dst = name;
            while (n < 255 && *p && *p != '>')
            {
               *dst = *p++;
               n++;
               dst++;
            }
            if (*p)
               p++;
            name[n] = 0;
            const char *value = 0;
            if (name[0])
               value = SimTagDictionary::getString(SimTagDictionary::getDefine(name));
            if (value)
               for (; *value; value++)
                  buffer.push_back(*value);
         }
         else
         {
            buffer.push_back(*p);
            p++;
         }
      }
   }
   buffer.push_back(0);
   format->formatControlString(buffer.address(), format->extent.x, false, true);
   layoutLists();
}

};
