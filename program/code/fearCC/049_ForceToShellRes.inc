// order 049 ForceToShellRes (id 32), retail 0x4b3506, 222 B. Locals GUESSES (0.2): GoToShellRes without the prefs.
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas || canvas->isSizeLocked())
      return "false";
   canvas->setClientSize(Point2I(640, 480));
   canvas->lockSize();
   LONG style = GetWindowLong(canvas->getHandle(), GWL_STYLE);   // retail: named local, `or [slot],0x10000` (fearcc3)
   style |= WS_MAXIMIZEBOX;
   SetWindowLong(canvas->getHandle(), GWL_STYLE, style);
   break;
}
