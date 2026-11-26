// Reconstruction (partial file p6 of the HUD manager file B, Starsiege-only; retail 1.000 0x509f6c-0x50a454: resize, setStatusText, sub_50a1b8, setStatusVisible and the end block; data 0x6dc758 ("simCanvas")). Names are GUESSES (see hudManager_p.h).
// See hudManager.cpp for the file bounds and the evidence.
#include "simGuiCanvas.h"
#include "hudManager_p.h"

namespace SimGui
{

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
