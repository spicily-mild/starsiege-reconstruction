// Reconstruction (partial file p8 of the ActionCoordinator file, Starsiege-only; retail 1.000 0x45aabc-0x45abe0: getFade, then its literals 0.0f/1.0f).
// Its one string "simCanvas" is its _DATA. After it retail has an unreferenced 7-byte empty function (0x45abe0, `ret 0x10`) that this file does not hold.
// Names are GUESSES (see actionCoordinator.h and actionCoordinator.cpp for the file bounds and the evidence). W-052, 2026-11-29: the argument is SimCameraInfo.
#include "actionCoordinator.h"


// 0x45aabc (GUESS name 0.2; the six camera classes call it every frame): the fade value for the camera's render target
void ActionCoordinator::getFade(SimCameraInfo *info)
{
   if (fade.mode)
   {
      SimGui::Canvas *canvas = (SimGui::Canvas *) manager->findObject("simCanvas");
      canvas->resetUpdateRegions();
      if (fade.start == 0.0f)
         fade.start = manager->getCurrentTime();
      if (fade.duration <= 0.0f)
         fade.duration = 0.01f;
      float f = (manager->getCurrentTime() - fade.start) / fade.duration;
      f = (1.0f < f ? 1.0f : f) < 0.0f ? 0.0f : (1.0f < f ? 1.0f : f);       // the clamp to 0..1, expanded (min, then max)
      if (fade.mode == 1)
         f = 1.0f - f;
      else
         f = f * f * f;
      info->alphaBlend = f;
      (Point3F &) info->alphaColor = fade.color;
      if (fade.mode == 1 && fade.start + fade.duration <= manager->getCurrentTime())
         fade.mode = 0;
   }
}
