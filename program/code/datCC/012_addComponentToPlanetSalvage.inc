// written (dc_skel 2026-12-03), retail 0x4115b1, 141 B
if (!gFlag_74d85c)
{
   con->printf("AddComponentToPlanetSalvage: no save game loaded");
   break;
}
if (argc != 3)
{
   echoCall(argc, argv);
   con->printf("AddComponentToSalvage(component, amount)");
   break;
}
gSaveGame.campaign->extraInventory1.addB(atoi(argv[1]), atoi(argv[2]));
break;
