// order 050 GoFullWhenBoth640x480 (id 29), retail 0x4b35e4, 229 B. Locals GUESSES (0.2). GWWindow (tribes gwBase.h) layout: guaranteeRequestedClientSize
// is +0x118 and centerBloatedWindow +0x119 (hWnd +0x108), the two inline setters. The surface cast targets 0x4bb968 (OpenGL::Surface) from
// 0x4bb920 (GFXSurface), as in guiSlider.cpp / LensFlare::render.
{
   GWCanvas *canvas = dynamic_cast<GWCanvas *>(manager->findObject("simCanvas"));
   if (!canvas)
      return "false";
   canvas->guaranteeReqClientSize(true);
   if (!dynamic_cast<OpenGL::Surface *>(canvas->getSurface()))
      canvas->centerBloatedWin(true);
   canvas->setMinSize(Point2I(320, 200));
   break;
}
