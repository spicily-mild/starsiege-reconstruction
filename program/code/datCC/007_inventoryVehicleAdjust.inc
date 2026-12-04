// written (dc02 2026-12-03), retail 0x411113, 224 B. Argument meanings: (planet name or -1 for the stash, vehicle id, amount); message texts from retail.
{
   if (!gFlag_74d85c)
   {
      con->printf("inventoryVehicleAdjust: no save game loaded");
      break;
   }
   if (argc != 4)
   {
      echoCall(argc, argv);
      con->printf("inventoryVehicleAdjust(planet, vehicle, amount)");
      break;
   }
   int planet = atoi(argv[1]);
   SaveGame::Inventory *inv = 0;
   if (planet == -1)
      inv = &gSaveGame.inventory;      // -1 = the stash (retail 0x74c324 = gSaveGame + 0x1b8)
   else
      inv = gSaveGame.campaign->getInventory(argv[1]);
   if (!inv)
   {
      con->printf("inventoryVehicleAdjust(%s, %s, %s): not a valid planet", argv[1], argv[2], argv[3]);
      break;
   }
   inv->addC(atoi(argv[2]), atoi(argv[3]));
}
break;
