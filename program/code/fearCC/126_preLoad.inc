// order 126 preLoad, retail 0x4b9922, 47 B
if (!globalConsole->getBoolVariable("$pref::preLoad", true))
   return "False";
manager->preLoad();
break;
