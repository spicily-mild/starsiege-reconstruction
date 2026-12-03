// order 034 focusCamera (id 9), retail 0x4b17e1, 691 B: focusCamera(cameraName [, objectName]). Entered with the head flag set by case 033 playerFocusCamera
// (falls in); the flag is only tested here: while "$camera::lockFocus" is on and "$camera::lockFocusOverride" is off the command does nothing.
// The camera name is searched in the chosen manager, then in its "GhostGroup" (GUESS name of the group, retail literal). A Vehicle camera whose type bit 0x4000
// is set is left alone. Locals are GUESSES (0.2).
if (flag && globalConsole->getBoolVariable("$camera::lockFocus", false) && !globalConsole->getBoolVariable("$camera::lockFocusOverride", false))
   break;
{
   SimManager *camMgr = this->manager;
   if (SimGame::get()->getManager(SimGame::SERVER) == camMgr)
      camMgr = SimGame::get()->getManager(SimGame::CLIENT);
   if (camMgr && argc >= 2)
   {
      globalConsole->setVariable("$Client::Camera", argv[1]);
      SimGui::TSControl *tsc = (SimGui::TSControl *)camMgr->findObject(0x28b);
      SimObject *ghostGroup = camMgr->findObject("GhostGroup");
      if (tsc)
      {
         SimObject *cam = camMgr->findObject(argv[1]);
         if (!cam && ghostGroup)
            cam = ((SimGroup *)ghostGroup)->findObject(argv[1]);
         if (!cam)
         {
            con->dbprintf(2, "FocusCamera: Could not find camera %s", argv[1]);
            return "False";
         }
         Vehicle *veh = dynamic_cast<Vehicle *>(cam);
         if (veh && (((SimObject *)veh)->getType() & 0x4000))
            break;
         SimObject *obj = 0;
         if (argc >= 3)
         {
            obj = camMgr->findObject(argv[2]);
            if (!obj && ghostGroup)
               obj = ((SimGroup *)ghostGroup)->findObject(argv[2]);
            if (!obj)
            {
               con->dbprintf(2, "FocusCamera: Could not find object %s", argv[2]);
               return "False";
            }
         }
         if (cam && !cam->isRemoved())
         {
            tsc->setObject(cam, obj);
            PlayerPacketStreamClient *pps = (PlayerPacketStreamClient *)camMgr->findObject(0x27c);
            if (pps)
               pps->setCamera(obj, (SimNetObject *)cam);
         }
      }
   }
}
break;
