// order 138 lockUserInput, retail 0x4ba1c4, 304 B. Canvas +0x33c is a byte set to the argument (member unnamed in simGuiCanvas.h: local cast, header request)
if (argc == 2)
{
   if (clientManager)
   {
      struct CanvasLockView { char pad[0x33c]; bool locked; void setLock(bool b) { locked = b; } };
      bool lock;
      if (stricmp(argv[1], "true") != 0)
      {
         if (stricmp(argv[1], "false") != 0)
         {
            globalConsole->printf("lockUserInput(<true / false>);");
            return "false";
         }
         lock = false;
      }
      else
         lock = true;
      SimGui::Canvas *canvas = dynamic_cast<SimGui::Canvas *>(clientManager->findObject("simCanvas"));
      if (canvas)
      {
         ((CanvasLockView *)canvas)->setLock(lock);   // local view GUESS 0.2: inline setter of the byte at +0x33c (retail spills the argument)
         return "true";
      }
      globalConsole->printf("lockUserInput: unable to locate root canvas");
      return "false";
   }
}
else
   globalConsole->printf("lockUserInput(<true / false>);");
return "false";
