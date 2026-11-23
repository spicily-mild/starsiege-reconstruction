// 0x5495a4: highlight the option page button that matches the binding's current flags (GUESS name 0.3)
void InputConfigDelegate::markMatchingOption(InputConfig::ActionDefault *a)
{
   Control *dlg = canvas->getTopDialog();
   if (dlg && dlg->getTag() == 0x1adc4)
   {
      Control *panel = dlg->findControlWithTag(0x234f6);
      int match = findMatchingOption(a, &node.flags, axial, axialValue);
      int i = 0;
      for (Control::iterator it = panel->begin(); it < panel->end(); it++)
      {
         ((GuiButton *) *it)->checked = i == match;
         ((Control *) *it)->setUpdate();
         i++;
      }
   }
}

