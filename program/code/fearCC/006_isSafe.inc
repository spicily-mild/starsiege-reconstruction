// order 006 isSafe (id 74), retail 0x4b04b3, 308 B: isSafe(team, centerObjectId, radius [, any]); sideClear is the 0x4bd2a4 helper (esShapeInstance2.cpp)
if (argc >= 4 && serverManager)
{
   int team = sub_419414(argv[1], manager);
   if (team)
   {
      SimObject *center = serverManager->findObject(argv[2]);
      if (center)
      {
         bool clear;
         if (argc == 5)
            clear = sideClear(team, center, true, (float)atof(argv[3]));
         else
            clear = sideClear(team, center, false, (float)atof(argv[3]));
         if (clear)
            return "True";
         return "False";
      }
      else   // retail: dead `jmp` after the returns = the else skip (fearcc3)
         globalConsole->printf("error: isSafe, param 2 must be object: %s;", argv[2]);
   }
   else
      globalConsole->printf("error: isSafe, param 1 must be team other than Neutral: %s;", argv[1]);
}
globalConsole->printf("error: isSafe( team, centerObjectId, radius );");
return "False";
