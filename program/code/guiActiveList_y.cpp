// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiActiveList, part y of guiActiveList.cpp: GuiActiveList::onKeyDown, retail 0x4f7098-0x4f73dc
// (between p4 and p5). Layout and names (all GUESSES): guiActiveList.h.
// The retail tail "jmp end; jmp loop" (a dead loop-back jump) is reproduced by a for(;;) whose post-edge code sits inside `if (edge)`, the nested
// `if (resp == current) {...; return;} else return;`; and `if (c) if (c->isVisible())` (two nested ifs, found with cpp_permuter split_and) fixes the
// argument order of makeFirstResponder. Both are reconstruction guesses of the 1999 shape (confidence 0.4). 
#include "guiActiveList.h"
#include "simGuiActiveCtrl.h"

namespace SimGui
{

// 0x4f7098 (slot 51; Responder vtable thunk 0x4f77fc)
void GuiActiveList::onKeyDown(const Event &event)
{
   iterator i;
   Control *c;
   Control *current;
   bool prev = false;
   bool next = false;
   switch (event.diKeyCode)
   {
      case DIK_DOWN:
         next = orientation == 0;
         break;
      case DIK_UP:
         prev = orientation == 0;
         break;
      case DIK_LEFT:
         prev = orientation == 1;
         break;
      case DIK_RIGHT:
         next = orientation == 1;
         break;
      case DIK_TAB:
         prev = (event.modifier & SI_SHIFT) != 0;
         next = !prev;
         break;
      default:
         Responder::onKeyDown(event);
   }
   if (prev)
   {
      for (i = begin(); i < end(); i++)
      {
         c = static_cast<Control *>(*i);
         root->makeFirstResponder(c);
         if (root->getFirstResponder() == c)
            break;
      }
      root->tabPrev();
   }
   else if (next)
   {
      for (i = end() - 1; i >= begin(); i--)
      {
         c = static_cast<Control *>(*i);
         root->makeFirstResponder(c);
         if (root->getFirstResponder() == c)
            break;
      }
      root->tabNext();
   }
   else
   {
      for (i = begin(); i < end(); i++)
         if (static_cast<Control *>(*i) == root->getFirstResponder())
            break;
      current = static_cast<Control *>(root->getFirstResponder());
      bool edge = false;
      for (;;)
      {
         switch (event.diKeyCode)
         {
            case DIK_DOWN:
            case DIK_RIGHT:
               i++;
               break;
            case DIK_UP:
            case DIK_LEFT:
               i--;
               break;
            default:
               return;
         }
         if (i < begin())
         {
            edge = true;
            i = begin();
         }
         if (i >= end())
         {
            i = end() - 1;
            edge = true;
         }
         c = dynamic_cast<Control *>(*i);
         if (c) if (c->isVisible())
         {
            root->makeFirstResponder(c);
            if (root->getFirstResponder() == c)
            {
               ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(c);
               if (active)
                  active->onAction();
               scrollTo(c);
               return;
            }
         }
         if (edge)
         {
            root->makeFirstResponder(current);
            if (root->getFirstResponder() == current)
            {
            ActiveCtrl *active = dynamic_cast<ActiveCtrl *>(c);
            if (active)
               active->onAction();
            scrollTo(current);
               return;
            }
            else
               return;
         }
      }
   }
}

}
