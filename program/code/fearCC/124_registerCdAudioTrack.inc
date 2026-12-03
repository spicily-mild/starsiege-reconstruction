// order 124 registerCdAudioTrack, retail 0x4b9633, 218 B. cdTrackNames = 32 names of 32 B at 0x720900 (GUESS name 0.3; bss of retail)
if (argc != 3)
{
   globalConsole->printf("registerCdAudioTrack(%trackNo, %trackName)");
   break;
}
{
   int trackNo = atoi(argv[1]);
   if (trackNo < 1 || trackNo >= 32)
   {
      globalConsole->printf("registerCdAudioTrack: bad track no. \"%s\"", argv[1]);
      break;
   }
   if (strlen(argv[2]) > 31)
   {
      globalConsole->printf("registerCdAudioTrack: track name max 31 chars");
      break;
   }
   strcpy(cdTrackNames[trackNo], argv[2]);
}
break;
