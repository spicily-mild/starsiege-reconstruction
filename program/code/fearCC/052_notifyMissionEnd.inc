// order 052 notifyMissionEnd (id 37), retail 0x4b3741, 203 B
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("NotifyMissionEnd: only works in server");
   break;
}
if (argc != 2)
{
   con->printf("NotifyMissionEnd <SimTag/Text>");
   break;
}
{
   PlayerManager *playerMgr = dynamic_cast<PlayerManager *>(manager->findObject(0x273));
   if (playerMgr)
      playerMgr->missionEndNotify(argv[1]);
}
break;
