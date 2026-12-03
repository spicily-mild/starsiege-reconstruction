// order 049 ForceToShellRes (id 32), retail 0x4b3506, 222 B. Locals GUESSES (0.2): GoToShellRes without the prefs.
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas || canvas->isSizeLocked())
      return "false";
   canvas->setClientSize(Point2I(640, 480));
   canvas->lockSize();
   SetWindowLong(canvas->getHandle(), GWL_STYLE, GetWindowLong(canvas->getHandle(), GWL_STYLE) | WS_MAXIMIZEBOX);
   break;
}
