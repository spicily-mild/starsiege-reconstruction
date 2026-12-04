// written (dc02 2026-12-03), retail 0x41134f, 441 B. inventoryList(planet, id): prints the entry of each of the four tables at that index
// (component 0x400 entries at +0x410, weapon 0x100 at +0x10, vehicle 0x40 at +0x1410, pilot 0x20 bytes at +0x1510). Retail does not leave the
// case after "no inventory, somehow" (it carries on with the null pointer).
{
   if (!gFlag_74d85c)
   {
      con->printf("inventoryList: no save game loaded");
      break;
   }
   if (argc != 3)
   {
      con->printf("inventoryList(planet, component/weapon/vehicle id)");
      break;
   }
   int planet = atoi(argv[1]);
   SaveGame::Inventory *inv = 0;
   if (planet == -1)
      inv = &gSaveGame.inventory;
   else
      inv = gSaveGame.campaign->getInventory(argv[1]);
   if (!inv)
      con->printf("inventoryList: no inventory, somehow");
   int i = atoi(argv[2]);
   if (i < 0x400)
      con->printf("Component %d: %d", i, inv->b[i]);
   if (i < 0x100)
      con->printf("Weapon %d: %d", i, inv->a[i]);
   if (i < 0x40)
      con->printf("Vehicle %d: %d", i, inv->c[i]);
   if (i < 0x20)
      con->printf("Pilot %d: %s", i, inv->d[i] ? "true" : "false");
}
break;
