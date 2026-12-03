// order 119 cdAudioNew, retail 0x4b91d2, 357 B. redbookName = the "redbook" pointer at 0x6c9a34 (fearPlugin.cpp header note). GUESS names 0.3.
if (clientManager)
{
   SimCanvas *canvas = dynamic_cast<SimCanvas *>(clientManager->findObject("simCanvas"));
   CDAudio *cd = dynamic_cast<CDAudio *>(clientManager->findObject(redbookName));
   if (!cd)
   {
      cd = new CDAudio;
      clientManager->addObject(cd);
      clientManager->assignName(cd, redbookName);
      if (cd->open(canvas))
         return "True";
      clientManager->deleteObject(cd);
      con->printf("Err, could not open a device.");
   }
   else
      con->printf("cdAudio object already created");
   return "true";
}
return "false";
