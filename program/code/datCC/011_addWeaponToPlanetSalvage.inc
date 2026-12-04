// written (dc_skel 2026-12-03), retail 0x411523, 142 B
if (!gFlag_74d85c)
{
   con->printf("AddWeaponToSalvage: no save game loaded");
   break;
}
if (argc != 3)
{
   echoCall(argc, argv);
   con->printf("AddWeaponToPlanetSalvage(weapon, amount)");
   break;
}
gSaveGame.campaign->extraInventory1.addA(atoi(argv[1]), atoi(argv[2]));
break;
