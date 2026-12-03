// order 130 preLoadMaterialList, retail 0x4b9c84, 201 B (GUESS names 0.3: the SimPreLoadManager is found by id 0x30 like case 127)
if (!globalConsole->getBoolVariable("$pref::preLoad", true))
   return "False";
if (argc == 2)
{
   SimPreLoadManager *plm = SimPreLoadManager::get(manager);
   if (plm)
      plm->preLoadMaterialList(argv[1], false);
   return "True";
}
else
   con->printf("preLoadMaterialList(<filename>);");
return "False";
