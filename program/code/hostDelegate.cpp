// Reconstruction (retail 1.000), Starsiege-only: the host-game screen, SimGui::HostDelegate (retail 0x530e74-0x535400, ONE 1999 file; the
// recruit-a-pilot screen's file, recruitDelegate.cpp, ends at 0x530e74). Names are GUESSES (0.3-0.5); layout: recon/include/recruitDelegate_p.h.
// Bounds (evidence, recdel 2026-11-22): the file OPENS at 0x530e74 with a copy of the Axis/Timer helper set (0x530e74-0x530f67: float accessors and
// Timer::reset/getElapsed callers; NOT written, the delinker keeps it from retail, as the vehicle files B/C and esNavMarker.cpp open), then the file-local
// qsort comparator 0x530f68 (a case-blind compare of the name field of two {id, name} pairs; used by the three button builders), then the HostDelegate
// constructor 0x530fcc (first user of the vtable 0x6e32c4). The data starts at 0x6e2310 with the three page-tag/message tables of getVisiblePageTab/
// showPage (function-local statics), the 256-byte "prev_" buffer of updatePreview (a local char array initialised from a static template), then
// ".sae" ".dtb" ".dtf" (C38) and the literals in function order (0x6e244c-0x6e32b0), the type descriptor 0x6e32b4, the vtable 0x6e32c4 (33 slots) and the
// Responder vtable 0x6e3350 (slot 0x6e3384 = the thunk 0x5353f8 into onMessage). The code ends with the Vector<{id, name}> dtor/ctor/resize triple
// (0x535314/0x535344/0x535360, 48/28/152 B: the template instance of the local Vectors of the button builders) and that 8-byte thunk. 0x535400 starts
// the JoinDelegate file (AddressBook constructor; written by joindel).
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"

// the {id, name} pair the button builders sort by name
struct NamedEntry
{
   int id;
   const char *name;
};

// 0x530f68: file-local qsort comparator, a case-blind compare of the names (null names sort first)
static int __cdecl compareNames(const void *pa, const void *pb)
{
   NamedEntry a = *(const NamedEntry *) pa;
   NamedEntry b = *(const NamedEntry *) pb;
   if (a.name && b.name)
      return stricmp(a.name, b.name);
   if (!a.name && !b.name)
      return 0;
   if (!a.name)
      return -1;
   return 1;
}

namespace SimGui
{

// 0x530fcc (C30: emits the vtable, the Responder vtable and the 8-byte thunk 0x5353f8)
HostDelegate::HostDelegate()
{
}

// 0x530ffc: the message of the tab button belonging to the visible page tab (the first if none is visible)
int HostDelegate::getVisiblePageTab()
{
   static int pageTags[5] = { 0x22ea3, 0x22ea4, 0x22ea5, 0x22eaa, 0x22eab };
   static int tabMessages[5] = { 0x22e99, 0x22e9a, 0x22e9b, 0x22e9c, 0x22e9d };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 5; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page && page->isVisible())
         return tabMessages[i];
   }
   return tabMessages[0];
}

// 0x531058: shows the page with this tag and hides the others
void HostDelegate::showPage(int pageTag)
{
   static int pageTags[5] = { 0x22ea3, 0x22ea4, 0x22ea5, 0x22eaa, 0x22eab };
   Control *content = canvas->getContentControl();
   for (int i = 0; i < 5; i++)
   {
      Control *page = content->findControlWithTag(pageTags[i]);
      if (page)
         page->setVisible(pageTag == pageTags[i]);
   }
   content->setUpdate();
}

// 0x5310a8
void HostDelegate::focusEdit(DWORD tag)
{
   Control *content = canvas->getContentControl();
   GuiButton *ctrl = dynamic_cast<GuiButton *>(content->findControlWithTag(tag));
   if (ctrl)
   {
      if (ctrl->active)
         ctrl->onAction();
      canvas->makeFirstResponder(ctrl);
   }
}


// the check box view of the retail check controls (+0x2f0 the state; as CheckCtrl_g of optionsDelegate_p.h)
struct CheckCtrl_hd
{
   char pad[0x2f0];
   bool value;
};

// 0x531110: the $server:: variables from the controls of the host screen
void HostDelegate::saveServerSettings()
{
   char buf[256];
   Control *content = canvas->getContentControl();
   Console->evaluate("deleteVariables(\"$server::*\");", true, 0, 0);
   const char *mission = ((ComboBox_hd *) content->findControlWithTag(0x1fc0b))->getArrayCtrl()->getSelectedText();
   Console->setVariable("$server::Mission", mission ? mission : "");
   const char *type = ((ComboBox_hd *) content->findControlWithTag(0x1fc33))->getArrayCtrl()->getSelectedText();
   bool teamPlay = type && !strcmp(type, SimTagDictionary::getString(manager, 0x1fc35));
   Console->setBoolVariable("$server::TeamPlay", teamPlay);
   ((TextEdit *) content->findControlWithTag(0x1fbe7))->getText(buf);
   Console->setVariable("$server::HostName", buf);
   ((TextEdit *) content->findControlWithTag(0x1fc37))->getText(buf);
   Console->setIntVariable("$server::UDPPortNumber", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fd59))->getText(buf);
   Console->setIntVariable("$server::IPXPortNumber", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fbe8))->getText(buf);
   Console->setIntVariable("$server::MaxPlayers", atoi(buf));
   ((TextEdit *) content->findControlWithTag(0x1fc31))->getText(buf);
   Console->setVariable("$server::FragLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fc32))->getText(buf);
   Console->setVariable("$server::TimeLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fd4d))->getText(buf);
   Console->setVariable("$server::SpawnLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fbf3))->getText(buf);
   Console->setVariable("$server::Password", buf);
   Console->setBoolVariable("$server::DropInProgress", ((CheckCtrl_hd *) content->findControlWithTag(0x1fcce))->value);
   Console->setBoolVariable("$server::AllowMixedTech", ((CheckCtrl_hd *) content->findControlWithTag(0x1fee6))->value);
   Console->setBoolVariable("$server::FactoryVehOnly", ((CheckCtrl_hd *) content->findControlWithTag(0x1ff21))->value);
   ((TextEdit *) content->findControlWithTag(0x1fcd1))->getText(buf);
   Console->setVariable("$server::TechLevelLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fcd0))->getText(buf);
   Console->setVariable("$server::CombatValueLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x1fcd2))->getText(buf);
   Console->setVariable("$server::MassLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x223b4))->getText(buf);
   Console->setVariable("$server::TeamCombatValueLimit", buf);
   ((TextEdit *) content->findControlWithTag(0x223b5))->getText(buf);
   Console->setVariable("$server::TeamMassLimit", buf);
   saveTransport();
   saveTeamAllowance();
}

// 0x531438: the team buttons' states into $server::AllowTeam*
void HostDelegate::saveTeamAllowance()
{
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
      for (Control::iterator i = teams->begin(); i < teams->end(); i++)
      {
         GuiButton *b = dynamic_cast<GuiButton *>(*i);
         if (b)
         {
            switch (b->value)
            {
               case 4: Console->setBoolVariable("$server::AllowTeamRed", b->active && b->checked); break;
               case 1: Console->setBoolVariable("$server::AllowTeamYellow", b->active && b->checked); break;
               case 2: Console->setBoolVariable("$server::AllowTeamBlue", b->active && b->checked); break;
               case 8: Console->setBoolVariable("$server::AllowTeamPurple", b->active && b->checked); break;
            }
         }
      }
   }
}

// 0x531590: the transport combo into $server::UDPActivate / IPXActivate
void HostDelegate::saveTransport()
{
   const char *sel = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x22ea8))->getArrayCtrl()->getSelectedText();
   Console->setBoolVariable("$server::UDPActivate", false);
   Console->setBoolVariable("$server::IPXActivate", false);
   if (!stricmp(sel, SimTagDictionary::getString(0x1fc64)))
      Console->setBoolVariable("$server::UDPActivate", true);
   else if (!stricmp(sel, SimTagDictionary::getString(0x1fc68)))
      Console->setBoolVariable("$server::IPXActivate", true);
   else
   {
      Console->setBoolVariable("$server::UDPActivate", true);
      Console->setBoolVariable("$server::IPXActivate", true);
   }
}


// 0x531650: starts the server: loads the loading screen, builds the server objects, activates the transports and connects the host's own client
void HostDelegate::startServer()
{
   char name[256];
   int errors;
   Console->evaluate("guiLoad(\"Loading.gui\");", true, 0, 0);
   clearObject3();
   Console->setBoolVariable("$Gui::ServerCreated", false);
   Console->setVariable("$Gui::OnErrScreen", "GuiLoadContentCtrl(simCanvas,\"Host.gui\");");
   Console->setIntVariable("$Gui::OnExitWaitRoom", 0x186ad);
   Console->evaluate("newServer();", false, 0, 0);
   Console->evaluate("focusServer();", false, 0, 0);
   Console->evaluate("initializeServer();", false, 0, 0);
   SimManager *serverManager = SimGame::get()->getManager(1);
   Console->evaluate("newObject( serverDelegate, ESCSDelegate, true, \"LOOPBACK\", 0);", false, 0, 0);
   Console->evaluate("newObject( \"\", ChatDispatcher);", false, 0, 0);
   ESCSDelegate *delegate = dynamic_cast<ESCSDelegate *>(serverManager->findObject("serverDelegate"));
   Console->evaluate("deleteVariables(\"$Gui::TransportActivateErr*\");", true, 0, 0);
   errors = 0;
   if (Console->getBoolVariable("$server::UDPActivate", false))
   {
      int port = Console->getIntVariable("$server::UDPPortNumber", 0);
      if (!delegate->activateTransport("IP", port))
      {
         sprintf(name, "$Gui::TransportActivateErr%d", errors++);
         Console->setVariable(name, SimTagDictionary::getString(0x1fd54));
      }
   }
   if (Console->getBoolVariable("$server::IPXActivate", false))
   {
      int port = Console->getIntVariable("$server::IPXPortNumber", 0);
      if (!delegate->activateTransport("IPX", port))
      {
         sprintf(name, "$Gui::TransportActivateErr%d", errors++);
         Console->setVariable(name, SimTagDictionary::getString(0x1fd55));
      }
   }
   Console->evaluate("loadMission( $server::Mission );", true, 0, 0);
   Console->evaluate("focusClient();", false, 0, 0);
   Console->setVariable("$Gui::OnGameExit", "deleteServer();");
   Console->setBoolVariable("$Gui::ServerCreated", true);
   Console->setIntVariable("$client::team", 4);
   Console->setVariable("$client::Password", Console->getVariable("$server::Password"));
   Console->setIntVariable("$Gui::WaitRoomCancelText", 0x1fd38);
   Console->evaluate("connect(LOOPBACK);", true, 0, 0);
}

// 0x5318f4: fills the mission combo with the Multiplayer\*.mis files (without the extension)
void HostDelegate::loadMissionList()
{
   WIN32_FIND_DATA found;
   ComboBox_hd *combo = (ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b);
   TextList_hd *list = combo->getArrayCtrl();
   combo->setText("");
   HANDLE find = FindFirstFile("Multiplayer\\*.mis", &found);
   if (find != INVALID_HANDLE_VALUE)
   {
      do
      {
         *strrchr(found.cFileName, '.') = 0;
         list->addEntry(found.cFileName);
      } while (FindNextFile(find, &found));
      FindClose(find);
   }
   list->sort();
   list->setSelected(0);
   combo->updateFromArrayCtrl();
   updatePreview();
}

// 0x531998
void HostDelegate::resetMissionCycling()
{
   Console->evaluate("deleteVariables(\"$MissionCycling::*\");", true, 0, 0);
}


// Stand-in (2026-12-05, 178th): retail builds the Point2I temporary before it reloads the array pointer (0x531a04, 0x531a34): the 1999
// header had inline accessors taking Point2I by value (setGap/setCellSize: GUESSED names 0.3; no source names them; sources.py GuiActiveArray).
// They belong in GuiActiveArray (guiActiveList.h) / GuiActiveArray_hd (recruitDelegate_p.h): a header request. With them buildVehicleButtons
// 0x5319b0 and buildItemButtons 0x531df0 are strict SAME-SHAPE (with `defs` declared after the cellSize line).
struct ActiveArrayAcc_hd : SimGui::GuiActiveArray_hd { void setGap(Point2I p) { gap = p; } void setCellSize(Point2I p) { cellSize = p; } };

// 0x5319b0: the vehicle buttons of the host screen (one per selectable vehicle, sorted by name; every listed vehicle starts allowed)
void HostDelegate::buildVehicleButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      int i;
      GuiActiveArray_hd *array = (GuiActiveArray_hd *) canvas->getContentControl()->findControlWithTag(0x22ea6);
      array->setMode(1);
      ((ActiveArrayAcc_hd *) array)->setGap(Point2I(5, 5));
      ((ActiveArrayAcc_hd *) array)->setCellSize(Point2I(0x13c, 0x14));
      VectorPtr<VehDef_rd *> &defs = vehicleDefs;
      Vector<NamedEntry> entries(5);
      for (i = 0; i < defs.size(); i++)
      {
         if (defs[i]->kind != 2 && defs[i]->selectable && !defs[i]->noSelect)
         {
            NamedEntry e;
            e.id = defs[i]->id;
            e.name = SimTagDictionary::getString(manager, defs[i]->nameTag);
            entries.push_back(e);
            defs[i]->allowed = true;
         }
      }
      m_qsort(entries.address(), entries.size(), sizeof(NamedEntry), compareNames);
      for (i = 0; i < entries.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(entries[i].name);
         b->value = entries[i].id;
         b->message = 0x22ea6;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
   }
}

// 0x531be4: the weapon buttons (ids from 100 up; the same shape as the vehicle buttons)
void HostDelegate::buildWeaponButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      int i;
      GuiActiveArray_hd *array = (GuiActiveArray_hd *) canvas->getContentControl()->findControlWithTag(0x22ea7);
      array->extent.x = 0x146;
      array->setMode(1);
      ((ActiveArrayAcc_hd *) array)->setGap(Point2I(5, 5));
      ((ActiveArrayAcc_hd *) array)->setCellSize(Point2I(0x13c, 0x14));
      VectorPtr<WeaponDef_rd *> &defs = weaponDefs;
      Vector<NamedEntry> entries(5);
      for (i = 0; i < defs.size(); i++)
      {
         if (defs[i]->id >= 100)
         {
            NamedEntry e;
            e.id = defs[i]->id;
            e.name = SimTagDictionary::getString(defs[i]->nameTag);
            entries.push_back(e);
            defs[i]->allowed = true;
         }
      }
      m_qsort(entries.address(), entries.size(), sizeof(NamedEntry), compareNames);
      i = 0;
      while (i < entries.size())
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(entries[i].name);
         b->value = entries[i].id;
         b->message = 0x22ea7;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
         i++;
      }
   }
}


// 0x531df0: the component buttons, in seven groups (by the component's class bits) each under a heading
void HostDelegate::buildItemButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      int i;
      GuiActiveArray_hd *array = (GuiActiveArray_hd *) canvas->getContentControl()->findControlWithTag(0x22bdb);
      array->extent.x = 0x146;
      array->setMode(1);
      ((ActiveArrayAcc_hd *) array)->setGap(Point2I(5, 5));
      ((ActiveArrayAcc_hd *) array)->setCellSize(Point2I(0x13c, 0x14));
      VectorPtr<ItemDef_rd *> &defs = componentDefs;
      Vector<NamedEntry> listA(5);
      Vector<NamedEntry> listB(5);
      Vector<NamedEntry> listC(5);
      Vector<NamedEntry> listD(5);
      Vector<NamedEntry> listE(5);
      Vector<NamedEntry> listF(5);
      Vector<NamedEntry> listG(5);
      for (i = 0; i < defs.size(); i++)
      {
         NamedEntry e;
         e.id = defs[i]->id;
         e.name = SimTagDictionary::getString(defs[i]->nameTag);
         defs[i]->allowed = true;
         unsigned flags = defs[i]->flags4;
         if (flags & 0x10)
            listA.push_back(e);
         else if (flags & 4)
            listB.push_back(e);
         else if (flags & 0x20)
            listC.push_back(e);
         else if (flags & 1)
            listD.push_back(e);
         else if (flags & 8)
            listE.push_back(e);
         else if (flags & 0x200)
            listG.push_back(e);
         else
            listF.push_back(e);
      }
      m_qsort(listA.address(), listA.size(), sizeof(NamedEntry), compareNames);
      m_qsort(listB.address(), listB.size(), sizeof(NamedEntry), compareNames);
      m_qsort(listC.address(), listC.size(), sizeof(NamedEntry), compareNames);
      m_qsort(listD.address(), listD.size(), sizeof(NamedEntry), compareNames);
      m_qsort(listE.address(), listE.size(), sizeof(NamedEntry), compareNames);
      m_qsort(listF.address(), listG.size(), sizeof(NamedEntry), compareNames);   // retail sorts F's array with G's count (and never sorts G)
      m_qsort(listF.address(), listF.size(), sizeof(NamedEntry), compareNames);
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fca8));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listA.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listA[i].name);
         b->value = listA[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fca7));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listB.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listB[i].name);
         b->value = listB[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fd12));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listC.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listC[i].name);
         b->value = listC[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fd10));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listD.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listD[i].name);
         b->value = listD[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fca9));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listE.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listE[i].name);
         b->value = listE[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1fcaa));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listG.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listG[i].name);
         b->value = listG[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
      {
         SimpleText *head = new SimpleText;
         manager->addObject(head);
         head->setTextVDelta(-5);
         head->extent.x = 0x13b;
         head->setText(SimTagDictionary::getString(0x1ff26));
         head->setFont(0x24e17);
         array->addObject(head);
      }
      for (i = 0; i < listF.size(); i++)
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         array->addObject(b);
         b->setStyle(8);
         b->setText(listF[i].name);
         b->value = listF[i].id;
         b->message = 0x22bdb;
         b->extent.x = 0x13b;
         b->checked = true;
         b->setUpdate();
      }
   }
}

// 0x532964: one toggle button per team (bits 1, 2, 4, 8), in the team array (tag 0x22ea9)
void HostDelegate::buildTeamButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
      int y = 5;
      int i = 0;
      do
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         teams->addObject(b);
         b->position.x = 5;
         b->position.y = y;
         y += 0x14;
         b->setStyle(8);
         b->setText(getTeamName(1 << i, manager));
         b->value = 1 << i;
         b->message = 0x22ea9;
         b->extent.x = 0x13b;
         switch (b->value)
         {
            case 4: b->checked = Console->getBoolVariable("$server::AllowTeamRed", true); b->setUpdate(); break;
            case 1: b->checked = Console->getBoolVariable("$server::AllowTeamYellow", true); b->setUpdate(); break;
            case 2: b->checked = Console->getBoolVariable("$server::AllowTeamBlue", true); b->setUpdate(); break;
            case 8: b->checked = Console->getBoolVariable("$server::AllowTeamPurple", true); b->setUpdate(); break;
         }
         i++;
      } while (i < 4);
   }
}

// 0x532ae4: fills the transport combo with the transports the client delegate has (IP, IPX, both) and selects the ones in use
void HostDelegate::fillTransportCombo()
{
   ComboBox_hd *combo = (ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x22ea8);
   TextList_hd *list = combo->getArrayCtrl();
   list->clear();
   ESCSDelegate *cDel = (ESCSDelegate *) manager->findObject("cDel");
   bool udpOn = Console->getBoolVariable("$server::UDPActivate", false);
   bool ipxOn = Console->getBoolVariable("$server::IPXActivate", false);
   bool hasIPX = cDel->findTransport("IPX");
   bool hasIP = cDel->findTransport("IP");
   if (hasIP)
   {
      list->addEntry(SimTagDictionary::getString(0x1fc64));
      if (udpOn)
         list->setSelected(list->getNumEntries() - 1);
   }
   if (hasIPX)
   {
      list->addEntry(SimTagDictionary::getString(0x1fc68));
      if (ipxOn)
         list->setSelected(list->getNumEntries() - 1);
   }
   if (hasIP && hasIPX)
   {
      list->addEntry(SimTagDictionary::getString(0x1ff0c));
      if (udpOn && ipxOn)
         list->setSelected(list->getNumEntries() - 1);
   }
   if (list->getSelectedIndex() < 0)
      list->setSelected(0);
   combo->updateFromArrayCtrl();
}

// 0x532c30: the vehicle filter buttons (none / ... ): checks the vehicle buttons the filter lets through and stores the state in the definitions
void HostDelegate::setVehicleFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea6);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         VehDef_rd *def = findVehicleDefinition(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 2:
                  if (def->kind == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 1:
                  if (def->kind == 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if (def->flags8 & 2)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if (def->flags8 & 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
            }
            def->allowed = b->checked;
         }
      }
   }
}

// 0x532d54: the weapon filter buttons
void HostDelegate::setWeaponFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea7);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         WeaponDef_rd *def = findWeaponData(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 1:
               {
                  int count = 0;
                  unsigned flags = def->flags94;
                  if (flags & 2)
                     count++;
                  if (flags & 1)
                     count++;
                  if (flags & 4)
                     count++;
                  if (count > 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               }
               case 2:
                  if ((def->flags94 & 2) && (def->flags94 & ~2) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if ((def->flags94 & 1) && (def->flags94 & ~1) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if ((def->flags94 & 4) && (def->flags94 & ~4) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 5:
                  if (def->flagd4)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 6:
                  if (!def->flagd4)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 7:
                  if (def->flagd5 || def->id == 0x6e || def->id == 0x96)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
            }
            def->allowed = b->checked;
         }
      }
   }
}

// 0x532f34: the component filter buttons
void HostDelegate::setItemFilter(int filter)
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22bdb);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         ItemDef_rd *def = findComponent(b->value);
         if (def)
         {
            switch (filter)
            {
               case 0:
                  b->checked = false;
                  b->setUpdate();
                  break;
               case 1:
               {
                  int count = 0;
                  unsigned flags = def->flags14;
                  if (flags & 2)
                     count++;
                  if (flags & 1)
                     count++;
                  if (flags & 4)
                     count++;
                  if (count > 1)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               }
               case 2:
                  if ((def->flags14 & 2) && (def->flags14 & ~2) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 3:
                  if ((def->flags14 & 1) && (def->flags14 & ~1) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
               case 4:
                  if ((def->flags14 & 4) && (def->flags14 & ~4) == 0)
                  {
                     b->checked = true;
                     b->setUpdate();
                  }
                  break;
            }
            def->allowed = b->checked;
         }
      }
   }
}

// 0x533084: fills the game type combo (deathmatch / team play, as the server prefs allow)
void HostDelegate::fillGameTypeCombo()
{
   ComboBox_hd *combo = (ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc33);
   TextList_hd *list = combo->getArrayCtrl();
   list->clear();
   bool teamPlay = Console->getBoolVariable("$server::AllowTeamPlay", true);
   bool deathmatch = Console->getBoolVariable("$server::AllowDeathmatch", true);
   if (!teamPlay || deathmatch)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc34));
   if (teamPlay)
      list->addEntry(SimTagDictionary::getString(manager, 0x1fc35));
   list->setSelected(0);
   combo->updateFromArrayCtrl();
}

// 0x533120: shows the preview bitmap "prev_<mission>.bmp" of the selected mission
void HostDelegate::updatePreview()
{
   Control *content = canvas->getContentControl();
   TextList_hd *list = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b))->getArrayCtrl();
   BitmapCtrl *bmp = (BitmapCtrl *) content->findControlWithTag(0x1fc20);
   const char *mission = list->getSelectedText();
   bmp->setVisible(mission != 0);
   if (mission)
   {
      char name[256] = "prev_";
      strcat(name, mission);
      strcat(name, ".bmp");
      bmp->setBitmap(name);
   }
}

// 0x5331c0: enables/disables the controls that depend on the game type and the transports
void HostDelegate::updateControls()
{
   char text[256];
   Control *content = canvas->getContentControl();
   if (content->getTag() != 0x1fc0e)
      return;
   TextList_hd *missions = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b))->getArrayCtrl();
   ActiveCtrl *start = (ActiveCtrl *) content->findControlWithTag(0x1fbee);
   ((TextEdit *) content->findControlWithTag(0x1fbe8))->getText(text);
   TextList_hd *types = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc33))->getArrayCtrl();
   const char *type = types->getSelectedText();
   bool teamPlay = type && !strcmp(type, SimTagDictionary::getString(manager, 0x1fc35));
   ActiveCtrl *teamCV = (ActiveCtrl *) content->findControlWithTag(0x223b4);
   teamCV->active = teamPlay;
   teamCV->setUpdate();
   ActiveCtrl *teamMass = (ActiveCtrl *) content->findControlWithTag(0x223b5);
   teamMass->active = teamPlay;
   teamMass->setUpdate();
   start->active = types->getSelectedText() != 0;
   start->setUpdate();
   TextList_hd *transports = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x22ea8))->getArrayCtrl();
   const char *transport = transports->getSelectedText();
   bool udp = false;
   bool ipx = false;
   if (!stricmp(transport, SimTagDictionary::getString(0x1fc64)))
      udp = true;
   else if (!stricmp(transport, SimTagDictionary::getString(0x1fc68)))
      ipx = true;
   else
   {
      udp = true;
      ipx = true;
   }
   if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
   {
      Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
      for (Control::iterator i = teams->begin(); i < teams->end(); i++)
      {
         GuiButton *b = dynamic_cast<GuiButton *>(*i);
         if (b)
         {
            b->active = teamPlay;
            if (teamPlay)
            {
               switch (b->value)
               {
                  case 4: b->active = !Console->getBoolVariable("$server::DisableTeamRed", false); break;
                  case 1: b->active = !Console->getBoolVariable("$server::DisableTeamYellow", false); break;
                  case 2: b->active = !Console->getBoolVariable("$server::DisableTeamBlue", false); break;
                  case 8: b->active = !Console->getBoolVariable("$server::DisableTeamPurple", false); break;
               }
            }
         }
         b->setUpdate();
      }
      ActiveCtrl *udpEdit = (ActiveCtrl *) content->findControlWithTag(0x1fc37);
      if (udpEdit)
      {
         udpEdit->active = udp;
         udpEdit->setUpdate();
      }
      ActiveCtrl *ipxEdit = (ActiveCtrl *) content->findControlWithTag(0x1fd59);
      if (ipxEdit)
      {
         ipxEdit->active = ipx;
         ipxEdit->setUpdate();
      }
   }
}

// 0x5334cc (slot 32): the buttons of the host screen
DWORD HostDelegate::onMessage(SimObject *sender, DWORD msg)
{
   switch (msg)
   {
      case 0x1fc33:
      {
         Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
         for (Control::iterator i = teams->begin(); i < teams->end(); i++)
         {
            GuiButton *b = dynamic_cast<GuiButton *>(*i);
            if (b)
            {
               b->checked = true;
               b->setUpdate();
               b->setUpdate();
            }
         }
         updateControls();
         break;
      }
      case 0x22ea8:
         updateControls();
         break;
      case 0x22ea6:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findVehicleDefinition(b->value)->allowed = b->checked;
         break;
      }
      case 0x22ea7:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findWeaponData(b->value)->allowed = b->checked;
         break;
      }
      case 0x22bdb:
      {
         GuiButton *b = dynamic_cast<GuiButton *>(sender);
         findComponent(b->value)->allowed = b->checked;
         break;
      }
      case 0x1fd4e:
         setVehicleFilter(2);
         break;
      case 0x1fd4f:
         setVehicleFilter(1);
         break;
      case 0x22ea0:
         setVehicleFilter(0);
         break;
      case 0x22e9f:
         setVehicleFilter(4);
         break;
      case 0x22e9e:
         setVehicleFilter(3);
         break;
      case 0x22bd3:
         setWeaponFilter(0);
         break;
      case 0x22ea2:
         setWeaponFilter(2);
         break;
      case 0x22ea1:
         setWeaponFilter(3);
         break;
      case 0x22bd5:
         setWeaponFilter(4);
         break;
      case 0x22bd4:
         setWeaponFilter(1);
         break;
      case 0x1fd33:
         setWeaponFilter(5);
         break;
      case 0x1fd34:
         setWeaponFilter(6);
         break;
      case 0x1fd35:
         setWeaponFilter(7);
         break;
      case 0x22bda:
         setItemFilter(0);
         break;
      case 0x22bd7:
         setItemFilter(2);
         break;
      case 0x22bd6:
         setItemFilter(3);
         break;
      case 0x22bd9:
         setItemFilter(4);
         break;
      case 0x22bd8:
         setItemFilter(1);
         break;
      case 0x22e9b:
         showPage(0x22ea5);
         break;
      case 0x22e99:
         showPage(0x22ea3);
         break;
      case 0x22e9a:
         showPage(0x22ea4);
         break;
      case 0x22e9c:
         showPage(0x22eaa);
         break;
      case 0x22e9d:
         showPage(0x22eab);
         break;
      case 0x1fbee:
         if (validate())
         {
            if (!Console->getBoolVariable("$IRC::OnInSim", false))
            {
               IRCClient *irc = (IRCClient *) manager->findObject(0x2e);
               irc->disconnect();
            }
            saveServerSettings();
            saveServerPrefs();
            if (Console->getBoolVariable("$Pref::PromptToRecord", false))
               Console->evaluate("GuiPushDialog(simCanvas, \"MPRecord.dlg\");", false, 0, 0);
            else
               startServer();
         }
         break;
      case 0x186ad:
         Console->setIntVariable("$Gui::MainMenuTab", 0x22ab2);
         saveServerSettings();
         saveServerPrefs();
         break;
      case 0x1fc0b:
         saveServerSettings();
         saveServerPrefs();
         onMissionChanged();
         updatePreview();
      default:
         updateControls();
         break;
   }
   return Parent::onMessage(sender, msg);
}

// 0x5339d4: another mission was picked: takes the mission script's default options and items
void HostDelegate::onMissionChanged()
{
   TextList_hd *list = ((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x1fc0b))->getArrayCtrl();
   const char *mission = list->getSelectedText();
   if (mission && *mission)
   {
      Console->setBoolVariable("$server::AllowDeathmatch", true);
      Console->setBoolVariable("$server::AllowTeamPlay", true);
      Console->evaluate("function setDefaultMissionOptions() { }", true, 0, 0);
      Console->evaluate("function setDefaultMissionItems() { }", true, 0, 0);
      Console->setVariable("$temp", mission);
      Console->evaluate("exec(strcat($temp, \".cs\"));", true, 0, 0);
      Console->evaluate("setDefaultMissionOptions();", true, 0, 0);
      Console->evaluate("setDefaultMissionItems();", true, 0, 0);
      loadVehicleChecks();
      loadWeaponChecks();
      loadItemChecks();
      loadSettings(false);
      if (!Console->getBoolVariable("$Gui::NoAutoCreate", false))
      {
         Control *teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
         for (Control::iterator i = teams->begin(); i < teams->end(); i++)
         {
            GuiButton *b = dynamic_cast<GuiButton *>(*i);
            if (b)
            {
               switch (b->value)
               {
                  case 4: b->checked = Console->getBoolVariable("$server::AllowTeamRed", true); b->setUpdate(); break;
                  case 1: b->checked = Console->getBoolVariable("$server::AllowTeamYellow", true); b->setUpdate(); break;
                  case 2: b->checked = Console->getBoolVariable("$server::AllowTeamBlue", true); b->setUpdate(); break;
                  case 8: b->checked = Console->getBoolVariable("$server::AllowTeamPurple", true); b->setUpdate(); break;
               }
            }
         }
      }
   }
}

// 0x533bd8 (slot 29): the host screen was made the content control: builds its lists and buttons from the server prefs
void HostDelegate::onNewContentControl(Control *oldGui, Control *newGui)
{
   if (newGui)
   {
      if (newGui->getTag() == 0x1fc0e)
      {
         loadMissionList();
         resetMissionCycling();
         buildVehicleButtons();
         buildItemButtons();
         buildWeaponButtons();
         buildTeamButtons();
         loadSettings(true);
         fillTransportCombo();
         updateControls();
         loadVehicleChecks();
         loadWeaponChecks();
         loadItemChecks();
         ActiveCtrl *start = (ActiveCtrl *) newGui->findControlWithTag(0x1fbee);
         if (start->active)
            canvas->makeFirstResponder(start);
         focusEdit(0x22e99);
      }
   }
}

// 0x533c80
bool HostDelegate::onAdd()
{
   if (!Parent::onAdd())
      return false;
   canvas = (Canvas *) manager->findObject("simCanvas");
   Console->setBoolVariable("$Gui::PromptedForRecord", false);
   return true;
}

// 0x533ccc: stores the $server:: prefs while the host screen is up
void HostDelegate::saveServerPrefs()
{
   Control *content = canvas->getContentControl();
   if (content->getTag() == 0x1fc0e)
      Console->evaluate("export(\"$server::*\",\"serverPrefs.cs\");", false, 0, 0);
}

// 0x533cf8: the controls of the host screen take their values from the $server:: variables (the first time also from the server prefs file)
void HostDelegate::loadSettings(bool first)
{
   int bad;
   char flag;
   Control *content = canvas->getContentControl();
   if (content->getTag() == 0x1fc0e)
   {
      if (first)
      {
         Console->evaluate("purgeResources();", false, 0, 0);
         Console->evaluate("purgeResources();", false, 0, 0);
         Console->evaluate("loadServerPref();", false, 0, 0);
         Console->evaluate("loadPlayerPref();", false, 0, 0);
         ComboBox_hd *missionCombo = (ComboBox_hd *) content->findControlWithTag(0x1fc0b);
         TextList_hd *missions = missionCombo->getArrayCtrl();
         const char *saved = Console->getVariable("$server::Mission");
         if (saved)
         {
            int index = missions->findEntry(saved);
            if (index >= 0)
            {
               missions->setSelected(index);
               missionCombo->updateFromArrayCtrl();
               updatePreview();
            }
         }
         if (missions->getSelectedText())
         {
            Console->evaluate("function setDefaultMissionItems() { }", true, 0, 0);
            Console->evaluate("function setDefaultMissionOptions() { }", true, 0, 0);
            Console->setVariable("$temp", missions->getSelectedText());
            Console->evaluate("exec(strcat($temp, \".cs\"));", true, 0, 0);
            Console->evaluate("setDefaultMissionOptions();", true, 0, 0);
            Console->evaluate("setDefaultMissionItems();", true, 0, 0);
            bool deathmatch = Console->getBoolVariable("$server::AllowDeathmatch", true);
            bool teamPlay = Console->getBoolVariable("$server::AllowTeamPlay", true);
            bool noRed = Console->getBoolVariable("$server::disableTeamRed", false);
            bool noYellow = Console->getBoolVariable("$server::disableTeamYellow", false);
            bool noPurple = Console->getBoolVariable("$server::disableTeamPurple", false);
            bool noBlue = Console->getBoolVariable("$server::disableTeamBlue", false);
            Console->evaluate("purgeResources();", false, 0, 0);
            Console->evaluate("purgeResources();", false, 0, 0);
            Console->evaluate("loadServerPref();", false, 0, 0);
            Console->evaluate("loadPlayerPref();", false, 0, 0);
            Console->setBoolVariable("$server::AllowDeathmatch", deathmatch);
            Console->setBoolVariable("$server::AllowTeamPlay", teamPlay);
            Console->getBoolVariable("$server::disableTeamRed", noRed);
            Console->getBoolVariable("$server::disableTeamYellow", noYellow);
            Console->getBoolVariable("$server::disableTeamPurple", noPurple);
            Console->getBoolVariable("$server::disableTeamBlue", noBlue);
         }
         TextEdit *edit = (TextEdit *) content->findControlWithTag(0x1fbe7);
         const char *value = Console->getVariable("$server::HostName");
         if (value)
            edit->setText(value);
         edit = (TextEdit *) content->findControlWithTag(0x1fbf3);
         value = Console->getVariable("$server::Password");
         if (value)
            edit->setText(value);
         edit = (TextEdit *) content->findControlWithTag(0x1fc37);
         value = Console->getVariable("$server::UDPPortNumber");
         if (*value)
            edit->setText(value);
         edit = (TextEdit *) content->findControlWithTag(0x1fd59);
         value = Console->getVariable("$server::IPXPortNumber");
         if (*value)
            edit->setText(value);
      }
      fillGameTypeCombo();
      ComboBox_hd *typeCombo = (ComboBox_hd *) content->findControlWithTag(0x1fc33);
      TextList_hd *types = typeCombo->getArrayCtrl();
      bool teamPlay = Console->getBoolVariable("$server::TeamPlay", false);
      int typeTag = 0x1fc35;
      if (!teamPlay)
         typeTag = 0x1fc34;
      int index = types->findEntry(SimTagDictionary::getString(manager, typeTag));
      if (index >= 0)
      {
         types->setSelected(index);
         typeCombo->updateFromArrayCtrl();
      }
      TextEdit *edit = (TextEdit *) content->findControlWithTag(0x1fbe8);
      const char *value = Console->getVariable("$server::MaxPlayers");
      if (*value)
         edit->setText(value);
      edit = (TextEdit *) content->findControlWithTag(0x1fc31);
      value = Console->getVariable("$server::FragLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x1fd4d);
      value = Console->getVariable("$server::SpawnLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x1fc32);
      value = Console->getVariable("$server::TimeLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      ((CheckCtrl_hd *) content->findControlWithTag(0x1fcce))->value = Console->getBoolVariable("$server::DropInProgress", true);
      ((CheckCtrl_hd *) content->findControlWithTag(0x1fee6))->value = Console->getBoolVariable("$server::AllowMixedTech", true);
      ((CheckCtrl_hd *) content->findControlWithTag(0x1ff21))->value = Console->getBoolVariable("$server::FactoryVehOnly", false);
      edit = (TextEdit *) content->findControlWithTag(0x1fcd1);
      value = Console->getVariable("$server::TechLevelLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x1fcd0);
      value = Console->getVariable("$server::CombatValueLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x1fcd2);
      value = Console->getVariable("$server::MassLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x223b4);
      value = Console->getVariable("$server::TeamCombatValueLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
      edit = (TextEdit *) content->findControlWithTag(0x223b5);
      value = Console->getVariable("$server::TeamMassLimit");
      flag = isNumber(value);
      if (!flag && (!parseNumber(value, &bad) || bad != 0))
         edit->setText(value);
      else
         edit->setText("");
   }
}

// 0x5344bc: checks the host screen's fields; shows the first error and returns false, or returns true (name GUESS 0.4)
bool HostDelegate::validate()
{
   Control *content;
   bool blank;
   bool isNum;
   bool teamPlay;
   int value;
   int minCombat;
   int minMass;
   Control *teams;
   int groupA;
   int groupB;
   int groupC;
   char text[0x51];
   char unused;
   content = canvas->getContentControl();
   if (content->getTag() != 0x1fc0e)
      return false;
   const char *mission = ((ComboBox_hd *) content->findControlWithTag(0x1fc0b))->getArrayCtrl()->getSelectedText();
   if (!mission || !*mission)
   {
      showError(0xe);
      return false;
   }
   const char *type = ((ComboBox_hd *) content->findControlWithTag(0x1fc33))->getArrayCtrl()->getSelectedText();
   teamPlay = type && !strcmp(type, SimTagDictionary::getString(manager, 0x1fc35));
   unused = 0;
   TextEdit *edit = (TextEdit *) content->findControlWithTag(0x1fc37);
   if (edit->active)
   {
      edit->getText(text);
      if (!parseNumber(text, &value))
      {
         showError(2);
         return false;
      }
   }
   edit = (TextEdit *) content->findControlWithTag(0x1fd59);
   if (edit->active)
   {
      edit->getText(text);
      if (!parseNumber(text, &value))
      {
         showError(3);
         return false;
      }
   }
   edit = (TextEdit *) content->findControlWithTag(0x1fc31);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum)
      {
         showError(5);
         return false;
      }
   }
   else
      edit->setText("");
   edit = (TextEdit *) content->findControlWithTag(0x1fc32);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum || (isNum && value > 0x5a0))
      {
         showError(6);
         return false;
      }
   }
   else
      edit->setText("");
   edit = (TextEdit *) content->findControlWithTag(0x1fcd1);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum || (isNum && value > 10))
      {
         showError(7);
         return false;
      }
   }
   else
      edit->setText("");
   edit = (TextEdit *) content->findControlWithTag(0x1fcd0);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   minCombat = value;
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum)
      {
         showError(8);
         return false;
      }
   }
   else
      edit->setText("");
   edit = (TextEdit *) content->findControlWithTag(0x1fcd2);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   minMass = value;
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum)
      {
         showError(9);
         return false;
      }
   }
   else
      edit->setText("");
   edit = (TextEdit *) content->findControlWithTag(0x223b4);
   if (teamPlay)
   {
      edit->getText(text);
      blank = isNumber(text);
      isNum = parseNumber(text, &value);
      if (!blank && (!isNum || value != 0))
      {
         if (!isNum)
         {
            showError(10);
            return false;
         }
         if (value != 0 && value < minCombat)
         {
            showError(0x14);
            return false;
         }
      }
      else
         edit->setText("");
   }
   edit = (TextEdit *) content->findControlWithTag(0x223b5);
   if (teamPlay)
   {
      edit->getText(text);
      blank = isNumber(text);
      isNum = parseNumber(text, &value);
      if (!blank && (!isNum || value != 0))
      {
         if (!isNum)
         {
            showError(0xb);
            return false;
         }
         if (value != 0 && value < minMass)
         {
            showError(0x15);
            return false;
         }
      }
      else
         edit->setText("");
   }
   ((TextEdit *) content->findControlWithTag(0x1fbe8))->getText(text);
   if (!parseNumber(text, &value) || value < 1 || Console->getIntVariable("$server::NoneDedicatedPlayerLimit", 0x10) < value)
   {
      showError(4);
      return false;
   }
   if (((ComboBox_hd *) canvas->getContentControl()->findControlWithTag(0x22ea8))->getArrayCtrl()->getSelectedIndex() < 0)
   {
      showError(1);
      return false;
   }
   if (teamPlay)
   {
      if (Console->getBoolVariable("$Gui::NoAutoCreate", false))
         return false;
      teams = canvas->getContentControl()->findControlWithTag(0x22ea9);
      int count = 0;
      for (Control::iterator i = teams->begin(); i < teams->end(); i++)
      {
         GuiButton *b = dynamic_cast<GuiButton *>(*i);
         if (b && b->checked)
            count++;
      }
      if (count < 2)
      {
         showError(0xc);
         return false;
      }
   }
   Control *vehicles = canvas->getContentControl()->findControlWithTag(0x22ea6);
   int count = 0;
   for (Control::iterator i = vehicles->begin(); i < vehicles->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b && b->checked)
         count++;
   }
   if (count < 1)
   {
      showError(0xd);
      return false;
   }
   Control *weapons = canvas->getContentControl()->findControlWithTag(0x22ea7);
   count = 0;
   for (Control::iterator i = weapons->begin(); i < weapons->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b && b->checked)
         count++;
   }
   if (count < 1)
   {
      showError(0xf);
      return false;
   }
   Control *items = canvas->getContentControl()->findControlWithTag(0x22bdb);
   groupA = 0;
   groupB = 0;
   groupC = 0;
   for (Control::iterator i = items->begin(); i < items->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b && b->checked)
      {
         unsigned flags = findComponent(b->value)->flags4;
         if (flags & 0x10)
            groupA++;
         else if (flags & 4)
            groupB++;
         else if (flags & 0x20)
            groupC++;
      }
   }
   edit = (TextEdit *) content->findControlWithTag(0x1fd4d);
   edit->getText(text);
   blank = isNumber(text);
   isNum = parseNumber(text, &value);
   if (!blank && (!isNum || value != 0))
   {
      if (!isNum)
      {
         showError(0x13);
         return false;
      }
   }
   else
      edit->setText("");
   if (groupA < 1)
   {
      showError(0x10);
      return false;
   }
   if (groupB < 1)
   {
      showError(0x11);
      return false;
   }
   if (groupC < 1)
   {
      showError(0x12);
      return false;
   }
   return true;
}

// 0x534d44: is this text a whole number (blanks allowed around digits)? stores its value (name GUESS 0.3)
bool HostDelegate::parseNumber(const char *text, int *value)
{
   int len = strlen(text);
   bool ok = false;
   int i = 0;
   const char *p = text;
   while (i < len && isspace(*p))
   {
      i++;
      p++;
   }
   p = text + i;
   while (i < len && isdigit(*p))
   {
      ok = true;
      i++;
      p++;
   }
   p = text + i;
   for (;;)
   {
      if (i >= len)
         break;
      if (!isspace(*p))
      {
         ok = false;
         break;
      }
      i++;
      p++;
   }
   if (ok)
      *value = atoi(text);
   return ok;
}

// 0x534dc8: is this text only digits (name GUESS 0.3)
bool HostDelegate::isNumber(const char *text)
{
   int len = strlen(text);
   int i = 0;
   if (0 < len)
   {
      do
      {
         if (!isspace(*text))
            return false;
         i++;
         text++;
      } while (i < len);
   }
   return true;
}

// 0x534df8: sets $Dlg::Error to the text of error `code` and asks the canvas to push the error dialog
void HostDelegate::showError(int code)
{
   switch (code)
   {
      case 1:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd53));
         break;
      case 3:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd58));
         break;
      case 2:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc61));
         break;
      case 4:
      {
         char text[0x400];
         sprintf(text, SimTagDictionary::getString(0x1fc5c), Console->getIntVariable("$server::NoneDedicatedPlayerLimit", 0x10));
         Console->setVariable("Dlg::Error", text);
         break;
      }
      case 5:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc5d));
         break;
      case 6:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fc5e));
         break;
      case 0x13:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff4c));
         break;
      case 7:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fcdf));
         break;
      case 8:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fce0));
         break;
      case 9:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fce1));
         break;
      case 10:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd3d));
         break;
      case 0xb:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd3e));
         break;
      case 0xc:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd71));
         break;
      case 0xd:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fd92));
         break;
      case 0xe:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1fde6));
         break;
      case 0xf:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff27));
         break;
      case 0x10:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff28));
         break;
      case 0x11:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff29));
         break;
      case 0x12:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff2a));
         break;
      case 0x15:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff51));
         break;
      case 0x14:
         Console->setVariable("Dlg::Error", SimTagDictionary::getString(0x1ff50));
         break;
   }
   canvas->onMessage(NULL, 0x1adb4);
}

// 0x535138 (slot 28)
Int32 HostDelegate::onDialogPop(Control *dialogGui, Int32 message)
{
   switch (dialogGui->getTag())
   {
      case 0x1adc6:
         if (!Console->getBoolVariable("$Gui::PromptedForRecord", false))
         {
            Console->setBoolVariable("$Gui::PromptedForRecord", true);
            startServer();
         }
         break;
   }
   return 0;
}

// 0x53517c: the vehicle buttons take their state from the definitions
void HostDelegate::loadVehicleChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea6);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findVehicleDefinition(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

// 0x535204
void HostDelegate::loadWeaponChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22ea7);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findWeaponData(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

// 0x53528c
void HostDelegate::loadItemChecks()
{
   Control *array = canvas->getContentControl()->findControlWithTag(0x22bdb);
   for (Control::iterator i = array->begin(); i < array->end(); i++)
   {
      GuiButton *b = dynamic_cast<GuiButton *>(*i);
      if (b)
      {
         bool a = findComponent(b->value)->allowed;
         b->checked = a;
         b->setUpdate();
         b->setUpdate();
      }
   }
}

};
