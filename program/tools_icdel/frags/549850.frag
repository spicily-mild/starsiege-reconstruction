// 0x549850: take over what the controls of page `p` of the screen hold into the binding (false = a field was not a number)
bool InputConfigDelegate::activatePage(short p)
{
   Control *dlg = canvas->getTopDialog();
   if (!dlg || dlg->getTag() != 0x1adc4)
      return false;
   float value;
   char text[0x50];
   switch (p)
   {
   case 0:
      node.action.action = ((TextList_g *) dynamic_cast<GuiTextList *>(dlg->findControlWithTag(0x234e5)))->getSelectedTag();
      return true;
   case 1:
      removeFromSet(0x19);
      return true;
   case 2:
      if (!dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234f3))->checked)
         node.event = saved;
      return true;
   case 4:
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234f9))->getText(text);
      if (!parseFloat(text, 0x234f9, &value))
         return false;
      node.action.fValue = value;
      node.flags = (axial || node.action.fValue != 0.0f ? 2 : 0) | (node.flags & ~2);
      if (axial)
      {
         dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fa))->getText(text);
         if (!parseFloat(text, 0x234fa, &value))
            return false;
         axialValue = value;
      }
      return true;
   case 5:
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fc))->getText(text);
      if (!parseFloat(text, 0x234fc, &value))
         return false;
      node.action.scale = value;
      node.flags = (node.action.scale != 1.0f ? 0x80 : 0) | (node.flags & ~0x80);
      dynamic_cast<GuiTextEdit *>(dlg->findControlWithTag(0x234fb))->getText(text);
      if (!parseFloat(text, 0x234fb, &value))
         return false;
      node.action.deadZone = value;
      node.flags = (node.action.deadZone != 0.0f ? 0x40 : 0) | (node.flags & ~0x40);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fe))->checked ? 8 : 0) | (node.flags & ~8);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x234fd))->checked ? 4 : 0) | (node.flags & ~4);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23500))->checked ? 0x10 : 0) | (node.flags & ~0x10);
      node.flags = (dynamic_cast<GuiButton *>(dlg->findControlWithTag(0x23501))->checked ? 0x20 : 0) | (node.flags & ~0x20);
   }
   return true;
}

