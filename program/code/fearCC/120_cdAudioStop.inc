// order 120 cdAudioStop, retail 0x4b9337, 243 B (sends a CDAudioCommandEvent, command 1, to the PlayerManager; retail sets command and count again after the inline ctor)
{
   PlayerManager *cdpm = findPlayerManager(manager);
   if (cdpm)
   {
      CDAudioCommandEvent ev;
      ev.command = 1;
      cdpm->processEvent(&ev);
      return "True";
   }
   return "False";
}
