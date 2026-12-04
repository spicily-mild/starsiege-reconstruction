// written (dc_skel 2026-12-03), retail 0x4116cb, 141 B
if (!gFlag_74d85c)
{
   con->printf("AddComponentToStashSalvage: no save game loaded");
   break;
}
if (argc != 3)
{
   echoCall(argc, argv);
   con->printf("AddComponentToStashSalvage(component, amount)");
   break;
}
gSaveGame.campaign->extraInventory2.addB(atoi(argv[1]), atoi(argv[2]));
break;
