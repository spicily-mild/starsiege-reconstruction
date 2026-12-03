// order 122 cdAudioStoponEndCurTrack, retail 0x4b951d, 243 B (sends a CDAudioCommandEvent, command 3, to the PlayerManager; retail sets command and count again after the inline ctor)
{
   PlayerManager *cdpm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (cdpm)
   {
      CDAudioCommandEvent ev;
      ev.command = 3;
      cdpm->processEvent(&ev);
      return "True";
   }
   return "False";
}
