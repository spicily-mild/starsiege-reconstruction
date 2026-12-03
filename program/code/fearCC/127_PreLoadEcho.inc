// order 127 PreLoadEcho, retail 0x4b9951, 417 B. One argument: write the sorted pre-loaded list to that file; none: echo it.
if (!globalConsole->getBoolVariable("$pref::preLoad", true))
   return "False";
{
   SimPreLoadManager *plm = SimPreLoadManager::get(manager);
   if (plm)
   {
      if (argc == 1)
         plm->echoPreLoadedList();
      else
      {
         FileWStream fs(true);
         if (fs.open(argv[1]))
         {
            Vector<StringTableEntry> names;
            plm->getPreLoadedList(names);
            m_qsort(names.address(), names.size(), 4, compareNames);
            for (int i = 0; i < names.size(); i++)
            {
               fs.write((int)strlen(names[i]), names[i]);
               fs.write((Int8)'\n');
            }
            fs.close();
         }
      }
   }
}
break;
