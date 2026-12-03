// order 035 smoothCameraPath (id 10), retail 0x4b1a94, 159 B: smoothCameraPath(cameraName). Sends a SimMessageEvent (message 0x61b4a, built on the stack,
// vtable 0x6b5544, type 0x401) to the camera found by name in the server manager. The odd guard (no server manager and argc != 2: nothing) is retail's.
if (!serverManager && argc != 2)
   break;
{
   SimObject *cam = serverManager->findObject(argv[1]);
   if (cam)
   {
      SimMessageEvent ev;
      ev.message = 0x61b4a;   // GUESS: a camera-path smoothing message id (0.2)
      cam->processEvent(&ev);
   }
}
break;
