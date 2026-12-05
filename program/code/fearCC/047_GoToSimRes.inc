// order 047 GoToSimRes (id 31), retail 0x4b315c, 557 B. Names of the locals are GUESSES (0.2); shape from the retail disassembly.
// The size is one Point2I local (retail slots [ebp-0x2d0]/[ebp-0x2cc] adjacent, copied to the by-value argument).
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas || !canvas->isSizeLocked())
      break;
   Point2I size;
   if (canvas->isFullScreen())
   {
      size.x = globalConsole->getIntVariable("$pref::GWC::SIM_FS_WIDTH", 640);
      size.y = globalConsole->getIntVariable("$pref::GWC::SIM_FS_HEIGHT", 480);
   }
   else
   {
      size.x = globalConsole->getIntVariable("$pref::GWC::SIM_WIN_WIDTH", 640);
      size.y = globalConsole->getIntVariable("$pref::GWC::SIM_WIN_HEIGHT", 480);
   }
   canvas->unlockSize();
   canvas->setClientSize(size);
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
