// written (dc02 2026-12-03), retail 0x4111f3, 348 B. inventoryPilotSet(planet, pilot, available): the pilot is a pilot id or a pilot name (findPilotId, 0x556c94),
// the third argument "true"/"false" (stricmp 0x671af8, GUESS 0.6 for the compare; the 1999 scripts only use true/false). Names are guesses (0.5).
{
   if (!gFlag_74d85c)
   {
      con->printf("inventoryPilotSet: no save game loaded");
      break;
   }
   if (argc != 4)
   {
      echoCall(argc, argv);
      con->printf("inventoryPilotSet(planet, pilot, available)");
      break;
   }
   SaveGame::Inventory *inv = 0;
   inv = gSaveGame.campaign->getInventory(argv[1]);
   if (!inv)
   {
      con->printf("inventoryPilotSet(%s, %s, %s): not stash or a valid planet", argv[1], argv[2], argv[3]);
      break;
   }
   int pilot = atoi(argv[2]);
   if (pilot == 0)
   {
      pilot = gSaveGame.findPilotId(argv[2]);
      if (pilot == -1)
      {
         con->printf("inventoryPilotSet: %s not the name of a pilot", argv[2]);
         break;
      }
   }
   if (!stricmp(argv[3], "true"))
   {
      inv->setD(pilot, 1);
      break;
   }
   if (!stricmp(argv[3], "false"))
   {
      inv->setD(pilot, 0);
      break;
   }
   con->printf("inventoryPilotSet: third parameter should be true/false");
}
break;
