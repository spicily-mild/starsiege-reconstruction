// 0x547c48: fill the action-map combo with the action map types the InputConfig plugin knows and select the one named by tag 0x7a440
void InputConfigDelegate::fillActionMaps()
{
   ComboBox_g *combo = (ComboBox_g *) canvas->getContentControl()->findControlWithTag(0x234d9);
   TextList_g *list = combo->getArrayCtrl();
   for (int i = 0; i < InputConfig::Plugin::actionMapTypes.size(); i++)
      list->addEntry(InputConfig::Plugin::actionMapTypes[i]->name);
   list->sort();
   int index = list->findEntry(SimTagDictionary::getString(0x7a440));
   if (index < 0)
      index = 0;
   list->setSelected(index);
   combo->updateFromArrayCtrl();
}

