// Reconstruction (retail 1.000), Starsiege-only: part p1 of simGuiYNButton.cpp, retail 0x4db394-0x4db52c (onAction .. onRender, 5 functions;
// no data). Bounds of the whole 1999 file, the layout evidence and the names (GUESSES): see simGuiYNButton.cpp and guiYNButton_p.h.
#include "guiYNButton_p.h"

namespace SimGui
{

// 0x4db394 (slot 52): the message of the selected half
void GuiYNButton::onAction()
{
   if (active)
      onMessage(this, yes ? yesMessage : noMessage);
}

// 0x4db3c4 (slot 66, Responder onMouseEnter): the click sound of an active button (as GuiButton)
void GuiYNButton::onMouseEnter(const Event &event)
{
   if (active)
   {
      SimManager *m = manager;
      Sfx::Manager *sfx = (Sfx::Manager *)m->findObject(0x15);
      if (sfx)
         sfx->play(0x708c8);
   }
   Responder::onMouseEnter(event);
}

// 0x4db3fc (slot 54): a click selects the half under the mouse
void GuiYNButton::onMouseDown(const Event &event)
{
   if (!active)
      Parent::onMouseDown(event);
   else
   {
      root->mouseLock(this);
      root->makeFirstResponder(this);
      stateDepressed = true;
      Point2I pt = globalToLocalCoord(event.ptMouse);
      yes = pt.x <= (extent.x >> 1);
   }
}

// 0x4db464 (slot 59): Return toggles the selection
void GuiYNButton::onKeyDown(const Event &event)
{
   if (!active || event.diKeyCode != DIK_RETURN)
   {
      Parent::onKeyDown(event);
      return;
   }
   if (root->getMouseLockedControl() != this)
   {
      yes = !yes;
      stateDepressed = true;
   }
}

// 0x4db4a8 (slot 30)
void GuiYNButton::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   if (bool(hFont) && bool(hFontHL))
   {
      renderYes(sfc, offset);
      renderNo(sfc, offset);
   }
}

};
