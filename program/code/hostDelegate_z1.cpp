// Reconstruction (retail 1.000), Starsiege-only: part z1 of the host-game screen file (hostDelegate.cpp): buildItemButtons 0x531df0-0x532964 and
// buildTeamButtons 0x532964-0x532ae4 (wd_host_a 2026-12-03). The button position is a local Point2I that is copied into the button and advanced
// (retail keeps x and y in two stack slots). 2026-12-06 (190th): buildItemButtons cut from the draft hostDelegate.cpp, strict exact there
// (scripts/draft_classes.py); it is in THIS part because its literal "Gui::NoAutoCreate" ends at 0x6e2a07, inside the dword where
// buildTeamButtons' literal starts (two parts cannot share a dword: docs/HARNESS.md "Partial files"). buildWeaponButtons 0x531be4 stays in the draft.
#include <windows.h>
#include "simAction.h"
#include "grdBlock.h"
#include "grdFile.h"
#include "recruitDelegate_p.h"
#include "guiActiveList.h"


// the {id, name} pair the button builders sort by name
struct NamedEntry
{
   int id;
   const char *name;
};

// 0x530f68: the file-local qsort comparator of the 1999 file (static there; its body is in the draft hostDelegate.cpp and in the parked part
// hostDelegate_x1.cpp). Declared here without a body so that this part holds one function only: the relink resolves it from the fixup site.
// The name is a stand-in (the 1999 name compareNames is a public of another swapped file at 0x4aedb4: with that name the relink bound the
// push at 0x531b21 to it: 24 bytes differed in the 190th relink; neither swap_preflight.py nor target_sweep.py saw it beforehand).
int __cdecl compareNames_530f68(const void *pa, const void *pb);

namespace SimGui
{


// Stand-in (2026-12-05, 178th): retail builds the Point2I temporary before it reloads the array pointer (0x531a04, 0x531a34): the 1999
// header had inline accessors taking Point2I by value (setGap/setCellSize: GUESSED names 0.3; no source names them; sources.py GuiActiveArray).
// They belong in GuiActiveArray (guiActiveList.h) / GuiActiveArray_hd (recruitDelegate_p.h): a header request. With them buildVehicleButtons
// 0x5319b0 and buildItemButtons 0x531df0 are strict SAME-SHAPE (with `defs` declared after the cellSize line).
struct ActiveArrayAcc_hd : SimGui::GuiActiveArray_hd { void setGap(Point2I p) { gap = p; } void setCellSize(Point2I p) { cellSize = p; } };

// 0x531df0: the component buttons, in seven groups (by the component's class bits) each under a heading
void HostDelegate::buildItemButtons()
{
   if (!Console->getBoolVariable("Gui::NoAutoCreate", false))
   {
      int i;
      GuiActiveArray_hd *array = (GuiActiveArray_hd *) canvas->getContentControl()->findControlWithTag(0x22bdb);
      array->extent.x = 0x146;
      ((GuiActiveArray *) array)->setNumCols(1);   // 0x4f639c: the stand-in GuiActiveArray_hd::setMode of recruitDelegate_p.h is GuiActiveArray::setNumCols (guiActiveList.h, in the relink as guiActiveList_p1.cpp); the cast makes no code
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
      m_qsort(listA.address(), listA.size(), sizeof(NamedEntry), compareNames_530f68);
      m_qsort(listB.address(), listB.size(), sizeof(NamedEntry), compareNames_530f68);
      m_qsort(listC.address(), listC.size(), sizeof(NamedEntry), compareNames_530f68);
      m_qsort(listD.address(), listD.size(), sizeof(NamedEntry), compareNames_530f68);
      m_qsort(listE.address(), listE.size(), sizeof(NamedEntry), compareNames_530f68);
      m_qsort(listF.address(), listG.size(), sizeof(NamedEntry), compareNames_530f68);   // retail sorts F's array with G's count (and never sorts G)
      m_qsort(listF.address(), listF.size(), sizeof(NamedEntry), compareNames_530f68);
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
      Point2I p(5, 5);
      int i = 0;
      do
      {
         GuiButton *b = new GuiButton;
         manager->addObject(b);
         teams->addObject(b);
         b->position = p;
         p.y += 0x14;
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

}
