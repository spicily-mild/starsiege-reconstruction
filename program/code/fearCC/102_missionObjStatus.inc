// order 102 missionObjStatus, retail 0x4b7a7b, 249 B (0x74c2cc = squadDefs[0], byte +0x10 = active; 0x74c11c = primaryObjectives)
// NEEDS declarations in fearPlugin_cc.cpp: see recon/program/tools_cc06/extra_decls.txt
if (argc != 1)
{
   globalConsole->printf("missionObjStatus() returns \"ALL_COMPLETED\", \"ONE_OR_MORE_FAILED\", \"IN_PROGRESS\", \"NO_PRIMARY_OBJS\"");
   break;
}
if (!squadDefs[0] || !squadDefs[0]->active)
   return "ONE_OR_MORE_FAILED";
if (!primaryObjectives.size())
{
   globalConsole->printf("No mission objectives loaded");
   return "NO_PRIMARY_OBJS";
}
{
   bool allCompleted = true;
   for (int i = 0; i < primaryObjectives.size(); i++)
   {
      if (SimTagDictionary::getString(0x1fe33) == primaryObjectives[i]->status)
         return "ONE_OR_MORE_FAILED";
      if (SimTagDictionary::getString(0x1fe30) != primaryObjectives[i]->status &&
          SimTagDictionary::getString(0x1fe32) != primaryObjectives[i]->status)
         allCompleted = false;
   }
   if (allCompleted)
      return "ALL_COMPLETED";
   return "IN_PROGRESS";
}
