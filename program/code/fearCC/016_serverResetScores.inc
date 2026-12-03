// order 016 serverResetScores, retail 0x4b0bf2, 89 B (retail calls 0x41d98c = PlayerManager::resetKills in the header)
if (SimGame::get()->getManager(SimGame::SERVER) != manager)
{
   con->printf("focus server first");
   break;
}
if (!serverPM)
{
   con->printf("could not locate player manager on server");
   break;
}
serverPM->resetKills();
break;
