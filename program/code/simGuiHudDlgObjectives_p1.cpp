// Reconstruction (retail 1.000, Starsiege-only; class run `objectives1` 2026-11-30). Partial file p1 of simGuiHudDlgObjectives.cpp (bounds there): the
// functions 0x5297b4-0x529eb8 (onAdd, fillList, rebuild, onRemove, onPreRender), without the constructor (C30: it emits the vtable and thunks) and
// without slot 65 0x529eb8 (not written yet). Names are GUESSES, see simGuiHudDlgObjectives.h.
#include <g_surfac.h>
#include "simGuiCanvas.h"
#include "simGuiHudDlgObjectives.h"
#include "simTagDictionary.h"
#include "missionBrief_p.h"
#include "simAction.h"   // ".sae" (C38)
#include "grdBlock.h"    // ".dtb"
#include "grdFile.h"     // ".dtf"

namespace SimGui
{

// 0x5297b4 (slot 13)
bool HudDlgObjectives::onAdd()
{
   if (!HudTitleWin::onAdd())
      return false;
   objSets[0].fontTag[0] = 0x24a4c;
   objSets[0].fontTag[2] = 0x24a4a;
   objSets[0].fontTag[1] = 0x24a52;
   objSets[0].pos.set(objSets[0].margin, titleHeight(0) + objSets[0].margin);
   sets[0].size.set(0x118, objSets[0].width);
   objSets[1].fontTag[0] = 0x24a4d;
   objSets[1].fontTag[2] = 0x24a4b;
   objSets[1].fontTag[1] = 0x24a53;
   objSets[1].pos.set(objSets[1].margin, titleHeight(1) + objSets[1].margin);
   sets[1].size.set(400, objSets[0].width);
   scroll = new GuiScrollCtrl;
   scroll->willFirstRespond = false;
   scroll->pbaTag = 0x2981c;
   scroll->forceVScrollBar = 0;
   scroll->forceHScrollBar = 1;
   manager->addObject(scroll);
   addObject(scroll);
   content = new ActiveCtrl;
   content->position.set(0, 0);
   manager->addObject(content);
   scroll->addObject(content);
   missionBriefReload();
   fillList();
   return true;
}

// 0x52993c (GUESS 0.3): one header line, then a status label and a text row per primary objective, a second header line and the same for the secondary ones
void HudDlgObjectives::fillList()
{
   rowCount = 0;
   SimpleText *head = new SimpleText;
   manager->addObject(head);
   content->addObject(head);
   head->setText(SimTagDictionary::getString(0x1fdc3));
   labels.push_back(head);
   int i = 0;
   while(i < primaryObjectives.size())
   {
      if(SimTagDictionary::getString(0x1fe30) != primaryObjectives[i]->status)
         primaryOpen++;
      SimpleText *label = new SimpleText;
      GuiTextWrap *row = new GuiTextWrap;
      manager->addObject(label);
      manager->addObject(row);
      content->addObject(label);
      content->addObject(row);
      labels.push_back(label);
      rows.push_back(row);
      row->active = false;
      row->setText(primaryObjectives[i]->shortTxt);
      label->setText(primaryObjectives[i]->status);
      label->alignment = SimpleText::RightJustify;
      rowCount++;
      i++;
   }
   head = new SimpleText;
   manager->addObject(head);
   content->addObject(head);
   head->setText(SimTagDictionary::getString(0x1fdce));
   labels.push_back(head);
   for(i = 0; i < secondaryObjectives.size(); i++)
   {
      if(SimTagDictionary::getString(0x1fe30) != secondaryObjectives[i]->status)
         secondaryOpen++;
      SimpleText *label = new SimpleText;
      GuiTextWrap *row = new GuiTextWrap;
      manager->addObject(label);
      manager->addObject(row);
      content->addObject(label);
      content->addObject(row);
      labels.push_back(label);
      rows.push_back(row);
      row->active = false;
      row->setText(secondaryObjectives[i]->shortTxt);
      label->setText(secondaryObjectives[i]->status);
      label->alignment = SimpleText::RightJustify;
      rowCount++;
   }
   hudSlot65(hudMode);
   hudSlot63(hudScale);
}

// 0x529ccc (GUESS 0.3)
void HudDlgObjectives::rebuild()
{
   int i;
   for(i = 0; i < labels.size(); i++)
   {
      content->removeObject(labels[i]);
      manager->deleteObject(labels[i]);
   }
   for(i = 0; i < rows.size(); i++)
   {
      content->removeObject(rows[i]);
      manager->deleteObject(rows[i]);
   }
   rows.setSize(0);
   labels.setSize(0);
   fillList();
}

// 0x529d7c (slot 14)
void HudDlgObjectives::onRemove()
{
   rows.setSize(0);
   labels.setSize(0);
   HudBaseCtrl::onRemove();
}

// 0x529dc4 (slot 43): when the registry holds other objectives, or a status changed, the lines are made again (GUESS 0.3)
void HudDlgObjectives::onPreRender()
{
   missionBriefReload();
   if(primaryObjectives.size() + secondaryObjectives.size() != rowCount)
      rebuild();
   else
   {
      int n = 1;
      int i;
      for(i = 0; i < primaryObjectives.size(); i++)
      {
         if(stringTable.insert(labels[n++]->getText(), false) != primaryObjectives[i]->status)
         {
            hudSlot65(hudMode);
            return;
         }
      }
      n++;
      for(i = 0; i < secondaryObjectives.size(); i++)
      {
         if(stringTable.insert(labels[n++]->getText(), false) != secondaryObjectives[i]->status)
         {
            hudSlot65(hudMode);
            return;
         }
      }
   }
}

};
