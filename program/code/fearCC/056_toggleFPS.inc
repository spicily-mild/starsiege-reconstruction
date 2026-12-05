// order 056 toggleFPS, retail 0x4b41bb, 43 B (ternary: retail branches test al / xor / mov cl,1)
con->setBoolVariable("ConsoleWorld::DisplayFPS", con->getBoolVariable("ConsoleWorld::DisplayFPS", false) ? false : true);
break;
