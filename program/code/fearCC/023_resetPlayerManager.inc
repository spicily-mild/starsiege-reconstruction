// order 023 resetPlayerManager, retail 0x4b11d2, 85 B
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("resetPlayerManager: only works in server");
   break;
}
{
   PlayerManager *pmgr = (PlayerManager *)manager->findObject(0x273);   // fc_int2: retail keeps the result in a frame temp [ebp-0x120]
   pmgr->missionReset();
}
break;
