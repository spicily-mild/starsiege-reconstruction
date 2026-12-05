// order 002 squawkEnabled (id 113), retail 0x4b014c, 189 B. Usage strings are retail's (the first one is printed for argc != 2 or 3).
if (argc == 2)
{
   squawkAll = stricmp(argv[1], "false") != 0;
   break;
}
if (argc == 3)
{
   SimObject *mate = ((SimManager *)serverManager)->findObject((const char *)argv[1]);
   if (mate)
   {
      *((bool *)((char *)mate + 0xb18)) = stricmp(argv[2], "false") != 0;   // Vehicle +0xb18 (padB18 in vehicle_p.h: request, a named bool squawkOn)
      break;
   }
   globalConsole->printf("squawkEnabled( squadmateId, t/f );");
   break;
}
globalConsole->printf("squawkEnabled( squadmateId, t/f );");
globalConsole->printf("squawkEnabled( t/f );  - for all squadmates");
break;
