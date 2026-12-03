// order 014 SquadVictoryYell, retail 0x4b0b1d, 124 B (loop over the squadmates 1..3 of the client manager; playOrderSound 0x2b)
if (isMultiplayerFlag)
{
   for (int i = 1; i < 4; i++)
   {
      SimObject *mate = clientManager->findObject(avar("PlayerSquad\\squadmate%i", i));
      if (mate)
         ((Vehicle *)mate)->playOrderSound(0x2b, 1, 0.0f, 5.0f, 0x3f800000);   // retail pushes 1.0f as the 5th argument (header: int unk; request: float)
   }
}
break;
