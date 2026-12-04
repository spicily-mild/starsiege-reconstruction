// order 113 setGameInfo, retail 0x4b8d1b, 168 B
if (argc != 2)
{
   con->printf("setGameInfo(mesg);");
   break;
}
if (!serverManager)
{
   con->printf("setGameInfo requires a server");
   break;
}
{
   PlayerManager *spm = findPlayerManager(serverManager);   // retail: the cast result is a named slot (fearcc3)
   spm->setText(argv[1]);
}
break;
