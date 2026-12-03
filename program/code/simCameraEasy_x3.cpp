// Reconstruction (Starsiege-only; part x3 of the SimCameraEasy source, retail 1.000 0x40a1cc: onDeleteNotify; draft of wa_cameasy 2026-12-03). Class: simCameraEasy_p.h (names are GUESSES).
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include "simGuiTSCtrl.h"
#include <string.h>

// 0x40a1cc (slot 18)
void SimCameraEasy::onDeleteNotify(SimObject *object)
{
   if (object == aim.obj2 || object == aim.obj1)
   {
      clearMode();
      Console->evaluate("focusCamera(\"player\");", true, 0, 0);
   }
}
