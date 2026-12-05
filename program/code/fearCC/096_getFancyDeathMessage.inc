// order 096 getFancyDeathMessage, retail 0x4b75cf, 664 B (callees 0x6ae17c atoi, 0x6b3154 GetTickCount import thunk, 0x6aad50 sprintf; names of locals GUESS 0.3)
if (argc != 3)
{
   globalConsole->printf("getFancyDeathMessage(destroyedName, destroyerName)");
   break;
}
{
   const char *destroyed = argv[1];
   const char *destroyer = argv[2];
   if (!strcmp(destroyed, destroyer))
   {
      int genericCount = atoi(globalConsole->getVariable("deathMessage::genericCount"));
      if (genericCount > 0)
      {
         int pick = GetTickCount() % genericCount;
         sprintf(((char *)this + 0xe), "deathMessage::generic%d", pick);
         const char *fmt = globalConsole->getVariable(((char *)this + 0xe));
         if (*fmt)
         {
            sprintf(((char *)this + 0xe), fmt, destroyed);
            return (char *)this + 0xe;
         }
      }
      return 0;
   }
   int activeCount = atoi(globalConsole->getVariable("deathMessage::activeCount"));
   int passiveCount = atoi(globalConsole->getVariable("deathMessage::passiveCount"));
   int total = activeCount + passiveCount;
   int pick = GetTickCount() % total;
   if (pick >= activeCount)
   {
      pick -= activeCount;
      sprintf(((char *)this + 0xe), "deathMessage::passive%d", pick);
      const char *fmt = globalConsole->getVariable(((char *)this + 0xe));
      if (*fmt)
      {
         sprintf(((char *)this + 0xe), fmt, destroyed, destroyer);
         return (char *)this + 0xe;
      }
   }
   else
   {
      sprintf(((char *)this + 0xe), "deathMessage::active%d", pick);
      const char *fmt = globalConsole->getVariable(((char *)this + 0xe));
      if (*fmt)
      {
         sprintf(((char *)this + 0xe), fmt, destroyer, destroyed);
         return (char *)this + 0xe;
      }
   }
   return 0;
}
