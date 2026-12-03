// order 004 resetSimTimer, retail 0x4b02dc, 49 B. Retail tests the SERVER manager first ([ebp-0x14]); SimManager::eventQueue (+0x70) is private: local cast (header request).
if (serverManager)
   EQ(serverManager)->setCurrentTime(0);
if (clientManager)
   EQ(clientManager)->setCurrentTime(0);
break;
