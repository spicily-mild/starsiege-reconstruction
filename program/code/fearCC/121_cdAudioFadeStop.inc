// order 121 cdAudioFadeStop, retail 0x4b942a, 243 B (sends a CDAudioCommandEvent, command 2, to the PlayerManager; retail sets command and count again after the inline ctor)
{
   PlayerManager *cdpm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (cdpm)
   {
      CDAudioCommandEvent ev;
      ev.command = 2;
      cdpm->processEvent(&ev);
      return "True";
   }
   return "False";
}
