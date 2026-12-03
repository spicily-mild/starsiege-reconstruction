// order 112 setHudMapViewOffset, retail 0x4b8c31, 234 B (4096.0f = 0x4bb750; the Point2F goes by value on the stack, retail 0x4b8cc3-0x4b8d0b)
if (argc != 3)
{
   con->printf("setHudMapViewOffset(originX, originY);");
   break;
}
if (!serverManager)
{
   con->printf("setHudMapViewOffset requires a server");
   break;
}
{
   PlayerManager *hudPM = findPlayerManager(serverManager);
   hudPM->setMapViewOffset(Point2F(atof(argv[1]) - 4096.0f, atof(argv[2]) + 4096.0f));
}
break;
