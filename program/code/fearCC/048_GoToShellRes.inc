// order 048 GoToShellRes (id 30), retail 0x4b3389, 381 B. Locals GUESSES (0.2). Retail writes the size of the canvas to the SIM_* prefs, then
// forces 640x480 and locks the size and sets the window style (0x6b358e/0x6b36a8 = GetWindowLong/SetWindowLong, index -0x10 = GWL_STYLE).
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas || canvas->isSizeLocked())
      return "false";
   Point2I size = canvas->getClientSize();
   if (canvas->isFullScreen())
   {
      globalConsole->setIntVariable("$pref::GWC::SIM_FS_WIDTH", size.x);
      globalConsole->setIntVariable("$pref::GWC::SIM_FS_HEIGHT", size.y);
   }
   else
   {
      globalConsole->setIntVariable("$pref::GWC::SIM_WIN_WIDTH", size.x);
      globalConsole->setIntVariable("$pref::GWC::SIM_WIN_HEIGHT", size.y);
   }
   canvas->setClientSize(Point2I(640, 480));
   canvas->lockSize();
   LONG style = GetWindowLong(canvas->getHandle(), GWL_STYLE);   // retail: named local, `or [slot],0x10000` (fearcc3)
   style |= WS_MAXIMIZEBOX;
   SetWindowLong(canvas->getHandle(), GWL_STYLE, style);
   break;
}
