// order 020 ban (id 79), retail 0x4b0e66, 299 B: ban(playerId, minutes [, reason]) on the server's ESCSDelegate (object 0x23, typeid 0x423004)
{
if (argc != 3 && argc != 4)
{
   con->printf("ban(playerId, minutes, <reason>);");
   break;
}
if (!serverManager)
{
   con->printf("no server to ban player from");
   break;
}
ESCSDelegate *csd = dynamic_cast<ESCSDelegate *>(serverManager->findObject(0x23));
if (argc == 3)
   csd->banKick(atoi(argv[1]), atoi(argv[2]), 0);
else
   csd->banKick(atoi(argv[1]), atoi(argv[2]), argv[3]);
break;
}
