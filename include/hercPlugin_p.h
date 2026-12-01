// Reconstruction (private header of recon/program/code/hercPlugin*.cpp; nothing else includes it). Retail 1.000: class HercPlugin (RTTI 164 B = 0xa4,
// base SimConsolePlugin; vtable 0x6b4cf0: 0 consoleCallback 0x4a5268, 1 destructor 0x403794 (shared), 2 SimConsolePlugin::setManager,
// 3 init 0x4a4e6c, 4 startFrame (SimConsolePlugin's), 5 endFrame 0x4a5264 (empty)). The mission/vehicle script commands (goto, drop, order,
// camera commands ...). Member names are GUESSES (0.2): init clears +0xc..+0x1c, nothing names them yet (consoleCallback not written).
// +0x24 (hercplugin2 run, 2026-11-30): the return buffer of getVehicleName (consoleCallback case 0x12 copies the name string to this+0x24 and
// returns that address; the getVehicleAvailableMass case 0x13 does the same through avar-like printf); GUESS name retBuf, 0.5; it runs to 0xa4 (0x80 B).
// Other files (esMain.cpp, netStats.cpp) keep their own size stand-ins for HercPlugin; both must give 0xa4.
#ifndef _HERCPLUGIN_P_H_
#define _HERCPLUGIN_P_H_

#include "simConsolePlugin.h"

class HercPlugin : public SimConsolePlugin
{
  public:
   int field0c;            // +0x0c (GUESS 0.2; init clears)
   int field10;            // +0x10 (GUESS 0.2; init clears)
   int field14;            // +0x14 (GUESS 0.2; init clears)
   int field18;            // +0x18 (GUESS 0.2; init clears)
   char field1c;           // +0x1c (GUESS 0.2; init clears)
   char pad1d[0x24 - 0x1d];
   char retBuf[0xa4 - 0x24];   // +0x24 (GUESS 0.5, see above)
   const char *consoleCallback(CMDConsole *, int id, int argc, const char *argv[]);
   void init();
   void endFrame();
};

#endif
