// Reconstruction (retail 1.000, Starsiege-only; class run `objectives1` 2026-11-30). The 1999 file of SimGui::HudDlgObjectives (the objectives
// dialog of the HUD), retail 0x529684-0x52ab74.
// BOUNDS (evidence): starts at the constructor 0x529684, right after the eleven Responder thunks 0x52962c-0x52967c that belong to the Pref file
// (hudDlgPref.cpp); ends with its own ten 8-byte Responder thunks 0x52ab24-0x52ab6c (Responder vtable 0x6dfd9c); 0x52ab74 on is the IRC chat file.
// Functions: ctor 0x529684, onAdd 0x5297b4, fillList 0x52993c, rebuild 0x529ccc, onRemove 0x529d7c, onPreRender 0x529dc4, slot 65 0x529eb8 (not
// written), then the Vector instances (dtor 0x52a95c, ctor 0x52a98c, resize 0x52a9a8 for the first element type; 0x52aa40.. for the second).
// Names are GUESSES (0.2-0.3), see simGuiHudDlgObjectives.h; the objective fields are the registered script names (missionBrief_p.h).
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

// 0x529684
HudDlgObjectives::HudDlgObjectives()
{
   tag = 0x223bb;
   hudInt1e4 = 0x11;
   hudFlag1c8 = true;
   titleTag = 0x1fdc2;
   scroll = 0;
   content = 0;
   sets[0].size.set(0x118, 0x8c);
   sets[0].fontTag = 0x24a46;
   objSets[0].margin = 1;
   objSets[0].frameTag = 0x2981d;
   objSets[0].width = 100;
   objSets[0].height = 0x8c;
   sets[1].size.set(400, 300);
   sets[1].fontTag = 0x24a47;
   objSets[1].margin = 2;
   objSets[1].frameTag = 0x2981c;
   objSets[1].width = 0x96;
   objSets[1].height = 300;
   primaryOpen = 0;
   secondaryOpen = 0;
   rowCount = 0;
}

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

// 0x529eb8 (slot 65; GUESS 0.3): lays out the scroll pane, the header lines, the status labels and the text rows for size mode `mode`
void HudDlgObjectives::hudSlot65(int mode)
{
   int i;
   sets[mode].size.y = objSets[mode].width;
   if (scroll)
   {
      scroll->position = objSets[mode].pos;
      scroll->extent.x = sets[mode].size.x - objSets[mode].margin * 2;
      scroll->extent.y = 0x3c;
      scroll->pbaTag = objSets[mode].frameTag;
      scroll->loadBitmapArray();
      scroll->onWake();
      if (content)
      {
         content->extent.x = scroll->getScrollContentCtrl()->extent.x - 1;
         content->extent.y = 100;
         int ri = 0;
         Point2I lineSize(sets[mode].font->getStrWidth(SimTagDictionary::getString(0x1fe32)), sets[mode].font->getHeight() + 2);
         int rowW = content->extent.x - objSets[mode].margin * 5 - lineSize.x;
         if (content->size())
         {
            int y = objSets[mode].margin;
            if (primaryOpen)
            {
               labels[0]->position.set(objSets[mode].margin, y);
               labels[0]->extent.set(content->extent.x - objSets[mode].margin * 2, lineSize.y);
               labels[0]->setFont(sets[mode].fontTag);
               labels[0]->setVisible(true);
               y += objSets[mode].margin + lineSize.y;
            }
            else
               labels[0]->setVisible(false);
            int li = 1;
            primaryOpen = 0;
            for(i = 0; i < primaryObjectives.size(); i++)
            {
               labels[li]->position.set(objSets[mode].margin * 3, y + 2);
               labels[li]->extent = lineSize;
               labels[li]->setText(primaryObjectives[i]->status);
               labels[li]->setVisible(false);
               rows[ri]->setVisible(false);
               if (SimTagDictionary::getString(0x1fe30) == primaryObjectives[i]->status)
               {
                  li++;
                  ri++;
                  continue;
               }
               {
                  primaryOpen++;
                  labels[li]->setVisible(true);
                  rows[ri]->setVisible(true);
                  if (SimTagDictionary::getString(0x1fe32) == primaryObjectives[i]->status)
                     labels[li]->setFont(objSets[mode].fontTag[2]);
                  else if (SimTagDictionary::getString(0x1fe33) == primaryObjectives[i]->status)
                     labels[li]->setFont(objSets[mode].fontTag[1]);
                  else
                     labels[li]->setFont(objSets[mode].fontTag[0]);
                  rows[ri]->position.set(objSets[mode].margin * 6 + lineSize.x, y);
                  rows[ri]->extent.x = rowW;
                  rows[ri]->setFont(sets[mode].fontTag);
                  y += rows[ri]->getMinYExtent() + objSets[mode].margin;
               }
               li++;
               ri++;
            }
            if (secondaryOpen)
            {
               labels[li]->position.set(objSets[mode].margin, y);
               labels[li]->extent.set(content->extent.x - objSets[mode].margin * 2, lineSize.y);
               labels[li]->setFont(sets[mode].fontTag);
               labels[li]->setVisible(true);
               y += objSets[mode].margin + lineSize.y;
            }
            else
               labels[li]->setVisible(false);
            li++;
            secondaryOpen = 0;
            for(i = 0; i < secondaryObjectives.size(); i++)
            {
               labels[li]->position.set(objSets[mode].margin * 3, y + 2);
               labels[li]->extent = lineSize;
               labels[li]->setText(secondaryObjectives[i]->status);
               labels[li]->setVisible(false);
               rows[ri]->setVisible(false);
               if (SimTagDictionary::getString(0x1fe30) == secondaryObjectives[i]->status)
               {
                  li++;
                  ri++;
                  continue;
               }
               {
                  secondaryOpen++;
                  labels[li]->setVisible(true);
                  rows[ri]->setVisible(true);
                  if (SimTagDictionary::getString(0x1fe32) == secondaryObjectives[i]->status)
                     labels[li]->setFont(objSets[mode].fontTag[2]);
                  else if (SimTagDictionary::getString(0x1fe33) == secondaryObjectives[i]->status)
                     labels[li]->setFont(objSets[mode].fontTag[1]);
                  else
                     labels[li]->setFont(objSets[mode].fontTag[0]);
                  rows[ri]->position.set(objSets[mode].margin * 6 + lineSize.x, y);
                  rows[ri]->extent.x = rowW;
                  rows[ri]->setFont(sets[mode].fontTag);
                  y += rows[ri]->getMinYExtent() + objSets[mode].margin;
               }
               li++;
               ri++;
            }
            content->extent.y = y;
            y += titleHeight(mode) + objSets[mode].margin * 2 + 2;
            if (sets[mode].size.y < y)
               sets[mode].size.y = y;
            if (sets[mode].size.y > objSets[mode].height)
               sets[mode].size.y = objSets[mode].height;
            scroll->extent.y = sets[mode].size.y - objSets[mode].margin * 2 - titleHeight(mode);
         }
      }
      scroll->onWake();
   }
   HudTitleWin::hudSlot65(mode);
}

};
