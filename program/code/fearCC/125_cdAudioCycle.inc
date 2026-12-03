// order 125 cdAudioCycle, retail 0x4b970d, 533 B. Each argument is a track number or a registered name (cdTrackNames, case 124).
if (argc >= 2)
{
   PlayerManager *cdpm = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (cdpm)
   {
      CDAudioCommandEvent ev;
      ev.command = 0;
      for (int i = 1; i < argc; i++)
      {
         int trackNo = atoi(argv[i]);
         if (!trackNo)
         {
            for (int j = 1; j < 32; j++)
            {
               if (!stricmp(cdTrackNames[j], argv[i]))
               {
                  trackNo = j;
                  break;
               }
            }
            if (!trackNo)
               globalConsole->printf("ERROR: cdAudioCycle: unregistered track \"%s\"", argv[i]);
         }
         ev.ids[i - 1] = trackNo;
      }
      ev.count = argc - 1;
      cdpm->processEvent(&ev);
      return "True";
   }
   return "False";
}
else
   con->printf("cdAudioCycle <track num 1> <track num 2> <track num n>");
return "False";
