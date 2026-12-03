// order 023 resetPlayerManager, retail 0x4b11d2, 85 B
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("resetPlayerManager: only works in server");
   break;
}
((PlayerManager *)manager->findObject(0x273))->missionReset();
break;
