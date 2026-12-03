// order 015 serverInitScoreBoard, retail 0x4b0b99, 89 B (SERVER = 1 in the retail enum: simGame.h WorldType FOCUSED=0, SERVER, CLIENT)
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
serverPM->initScoreBoard();
break;
