// 0x549628: lay out the option buttons of the options panel (tag 0x234f6): one per default, created on demand, stacked top down and centred
void InputConfigDelegate::layoutOptionButtons(Control *dlg, int count)
{
   Control *panel = dlg->findControlWithTag(0x234f6);
   panel->position.x = 0;
   panel->extent.x = panel->getParent()->extent.x;
   panel->resize(panel->position, panel->extent);
   for (int missing = count - panel->size(); missing > 0; missing--)
   {
      GuiButton *button = new GuiButton;
      manager->addObject(button);
      button->setLook(8);
      button->flag418 = true;
      panel->addObject(button);
   }
   int index = 0;
   int y = 0;
   int widest = 0;
   for (Control::iterator it = panel->begin(); it < panel->end(); it++)
   {
      Control *button = (Control *) *it;
      button->position.x = 0;
      button->position.y = y;
      y += button->extent.y + 5;
      button->extent.x = panel->extent.x;
      ((GuiButton *) button)->index = index;
      ((GuiButton *) button)->message = 0x234f6;
      ((GuiButton *) button)->checked = index == 0;
      button->setUpdate();
      if (index < count)
      {
         button->setVisible(true);
         if (isAxialEvent(&node.event))
            ((GuiButton *) button)->setText(def->axials[index].moreInfo);
         else
            ((GuiButton *) button)->setText(def->buttons[index].moreInfo);
         int width = ((GuiButton *) button)->getTextWidth();
         if (widest < width)
            widest = width;
      }
      else
         button->setVisible(false);
      index++;
   }
   int x = (panel->extent.x - widest) / 2;
   for (Control::iterator it = panel->begin(); it < panel->end(); it++)
   {
      Control *button = (Control *) *it;
      button->position.x = x;
      button->resize(button->position, button->extent);
      button->setUpdate();
   }
   panel->setUpdate();
}

