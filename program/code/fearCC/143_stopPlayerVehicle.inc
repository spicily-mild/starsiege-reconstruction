// order 143 stopPlayerVehicle (id 149), retail 0x4ba6c0, 231 B. The CLIENT manager's 0x27c object (PlayerPacketStreamClient, tpid 0x41b388) holds the controlled
// vehicle (+0x68, controlObject); IDACTION_STOP (0x7a133, as guiCanvas.cpp) with fValue 1.0 is sent to it
if (argc == 2)
{
   if (clientManager)
   {
      PlayerPacketStreamClient *pps = dynamic_cast<PlayerPacketStreamClient *>(clientManager->findObject(0x27c));
      SimObject *obj = pps->controlObject;
      if (obj)
      {
         SimActionEvent ev;
         ev.fValue = 1.0f;
         ev.action = 0x7a133;
         obj->processEvent(&ev);
         return "true";
      }
   }
}
else
   globalConsole->printf("stopPlayerVehicle(<Player ID>);");
return "false";
