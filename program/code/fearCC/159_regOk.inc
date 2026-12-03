// order 159 regOk (id 164), retail 0x4bb4c8, 597 B. A registry check (Registry of Core/inc/registry.h: key argv[1], value argv[2]): "true" when the value reads, else the console
// variable "Version" is set to the string "V 001.000r" (with [1] = '.') and an inline SimMessageEvent (0x401) is posted to the manager with a time 240 s +- up to 180 s ahead and a
// computed address pointer (GUESS 0.2: a copy-protection style trap; the pointer expression is retail's, the meaning is not known). Locals are GUESSES (0.2).
{
   Registry reg;
   if (reg.open(argv[1]))
   {
      DWORD len = 0x400;
      char value[0x400];
      if (reg.readString(argv[2], value, len))
      {
         reg.close();
         return "true";
      }
      reg.close();
   }
   char version[0x400];
   strcpy(version, "V 001.000r");   // retail scans the literal (repne scasb + rep movs), ours unrolls the constant copy: a pointer variable also did not match (round 1)
   if (strlen(version) > 3)
      version[1] = '.';
   globalConsole->setVariable("Version", version);
   SimMessageEvent *ev = new SimMessageEvent;
   ev->address.pObject = (SimObject *)(GetTickCount() % 100000 * 16652 + (int)manager + 0x8218);
   ev->address.objectId = -1;
   ev->address.managerId = 0;
   ev->time = GetTickCount() % 180 + (manager->getCurrentTime() + 240.0f);
   manager->postEvent(ev);
   return "true";
}
