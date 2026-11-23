// 0x549d4c: read a float from an edit field; report the field's error (tags 0x234f9-0x234fc) when the text is not a number
bool InputConfigDelegate::parseFloat(const char *text, int tag, float *out)
{
   if (!sscanf(text, "%f", out))
   {
      switch (tag)
      {
      case 0x234f9:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe25));
         break;
      case 0x234fa:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe26));
         break;
      case 0x234fb:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe27));
         break;
      case 0x234fc:
         Console->setVariable("$Dlg::Error", SimTagDictionary::getString(0x1fe51));
         break;
      }
      canvas->onMessage(this, 0x1adb4);
      return false;
   }
   return true;
}

