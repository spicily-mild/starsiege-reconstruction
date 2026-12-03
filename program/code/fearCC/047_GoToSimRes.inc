// order 047 GoToSimRes (id 31), retail 0x4b315c, 557 B. Names of the locals are GUESSES (0.2); shape from the retail disassembly.
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas || !canvas->isSizeLocked())
      break;
   int w, h;
   if (canvas->isFullScreen())
   {
      w = globalConsole->getIntVariable("$pref::GWC::SIM_FS_WIDTH", 640);
      h = globalConsole->getIntVariable("$pref::GWC::SIM_FS_HEIGHT", 480);
   }
   else
   {
      w = globalConsole->getIntVariable("$pref::GWC::SIM_WIN_WIDTH", 640);
      h = globalConsole->getIntVariable("$pref::GWC::SIM_WIN_HEIGHT", 480);
   }
   canvas->unlockSize();
   canvas->setClientSize(Point2I(w, h));
   if (canvas->isFullScreen())
      break;
   Point2I pos = canvas->getPosition();
   if (pos.x < 0)
      pos.x = 0;
   if (pos.y < 0)
      pos.y = 0;
   int maxX = GetSystemMetrics(SM_CXSCREEN) - 50;
   int maxY = GetSystemMetrics(SM_CYSCREEN) - 50;
   if (maxX < pos.x)
      pos.x = maxX;
   if (maxY < pos.y)
      pos.y = maxY;
   canvas->setPosition(pos);
   break;
}
