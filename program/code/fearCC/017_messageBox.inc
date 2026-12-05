// order 017 messageBox (id 71), retail 0x4b0c4b, 390 B: messageBox(id, mesg [, true/false]); id 0 = broadcast to all teams (0xf); ids below 0xc00 are
// client ids, larger ones object ids (Vehicle, typeid 0x40764c) resolved through the plugin's manager. sendPriorityMessage args (Borland fastcall pushes
// the stack args left to right): (msg, mask, playerId, flag).
{
if (!serverManager || !serverPM)
{
   con->printf("No server running.");
   break;
}
if (argc != 3 && argc != 4)
{
   con->printf("messageBox( id, mesg ); - id of 0 implies broadcast");
   return "false";
}
PlayerManager::PlayerRep *rep;   // fc_int2: declared first (retail slot [ebp-0xe0] above excl [ebp-0xe1])
bool excl = false;
if (argc == 4)
   excl = !stricmp(argv[3], "true");
int target = atoi(argv[1]);
if (target == 0)
{
   serverPM->sendPriorityMessage(argv[2], 0xf, 0, excl);
   break;
}
if (target < 0xc00)
   rep = serverPM->findClient(target);
else
{
   Vehicle *veh = dynamic_cast<Vehicle *>(manager->findObject(target));   // fc_int2: retail stores the cast result in [ebp-0xf0]
   rep = serverPM->findClient(veh);
}
if (!rep)
   return "false";
serverPM->sendPriorityMessage(argv[2], 0, rep->id, excl);
break;
}
