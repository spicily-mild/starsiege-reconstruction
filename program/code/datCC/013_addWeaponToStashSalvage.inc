// written (dc_skel 2026-12-03), retail 0x41163e, 141 B
if (!gFlag_74d85c)
{
   con->printf("AddWeaponToStashSalvage: no save game loaded");
   break;
}
if (argc != 3)
{
   echoCall(argc, argv);
   con->printf("AddWeaponToStashSalvage(weapon, amount)");
   break;
}
gSaveGame.campaign->extraInventory2.addA(atoi(argv[1]), atoi(argv[2]));
break;
