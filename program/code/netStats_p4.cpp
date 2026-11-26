// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 0x4022d4-0x4023c0 (clearObject3, setupPrefs). All names GUESSES (evidence in esMain.cpp's first comment).
#include "netStats_p.h"
#include "SimExplosion.h"
// 0x4022d4
void clearObject3()
{
   SimManager *mgr = SimGame::get()->getManager(SimGame::CLIENT);
   if (mgr)
   {
      RouterObj *obj = static_cast<RouterObj *>(mgr->findObject(3));
      if (obj)
         obj->slot25();
   }
}

// 0x4022fc
void setupPrefs()
{
   Console->addVariable(0, "$pref::softwareTranslucency", CMDConsole::Bool, &SimExplosion::SoftwareTranslucency);
   Console->addVariable(0, "$pref::neverDrawShadows", CMDConsole::Bool, &gNeverDrawShadows);
   Console->addVariable(0, "$pref::sceneryDetail", CMDConsole::Unit, &sceneryDetailCtl.value);
   Console->addVariable(0, "$pref::vehicleDetail", CMDConsole::Unit, &vehicleDetailCtl.value);
   Console->addVariable(0, "$pref::fxDetail", CMDConsole::Unit, &fxDetailCtl.value);
   Console->addVariable(0, "$pref::autoDetail", CMDConsole::Unit, &autoDetail);
   Console->addVariable(0, "$pref::backturnReversed", CMDConsole::Bool, &backturnReversed);
   Console->addVariable(0, "$pref::canvasCursorTrapped", CMDConsole::Bool, &SimGui::Canvas::canvasCursorTrapped);
}
