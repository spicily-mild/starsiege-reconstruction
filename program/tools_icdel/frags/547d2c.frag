// 0x547d2c: load the binding list of the key map file selected in the file combo
void InputConfigDelegate::selectFileName()
{
   TextList_g *list = ((ComboBox_g *) canvas->getContentControl()->findControlWithTag(0x234d9))->getArrayCtrl();
   BindingList_g *bindings = (BindingList_g *) canvas->getContentControl()->findControlWithTag(0x234df);
   if (bindings)
   {
      if (list->getSelectedText())
         bindings->load(stringTable.insert(list->getSelectedText(), true));
   }
}

