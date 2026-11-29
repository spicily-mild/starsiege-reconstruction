// Reconstruction (private header of recon/program/code/DatPlugin_p*.cpp; nothing else includes it, esMain_p.h keeps its own pad stand-in
// for esMain's use: both must give RTTI size 0x54). Retail 1.000: class DatPlugin (RTTI 84 B = 0x54, base SimConsolePlugin; vtable 0x6b7028:
// 0 consoleCallback 0x41092c, 1 destructor 0x4188d4, 2 SimConsolePlugin::setManager, 3 init 0x40ff00, 4 startFrame 0x4191fc (empty),
// 5 endFrame 0x419200). The script commands of the data files (datVehicle.cs, datWeapon.cs ... : newHerc, newTank, newWeapon, ...).
// Member names are GUESSES (0.3): the constructor clears them, consoleCallback fills them with "the definition the next field command
// edits" (evidence: the first writes in consoleCallback, case numbers = the ids init gives addCommand).
#ifndef _DATPLUGIN_P_H_
#define _DATPLUGIN_P_H_

#include "simConsolePlugin.h"

class DatPlugin : public SimConsolePlugin
{
   typedef SimConsolePlugin Parent;
  public:
   void *curWeapon;        // +0x0c (case 0x37 newWeapon)
   char pad10[0x18 - 0x10];
   void *curHerc;          // +0x18 (case 1 newHerc)
   char pad1c[0x20 - 0x1c];
   void *curFlyer;         // +0x20 (case 0x1e newFlyer)
   void *curSensor;        // +0x24 (case 0x4c newSensor)
   void *curTurret;        // +0x28 (case 0x2c newTurret)
   void *curReactor;       // +0x2c (case 0x50 newReactor)
   void *curArmor;         // +0x30 (case 0x61 newArmor)
   void *curShield;        // +0x34 (case 0x53 newShield)
   char pad38[0x3c - 0x38];
   void *curMountable;     // +0x3c (cases 0x45, 0x49, 0x4c, 0x50, 0x53, 0x56)
   void *curVehicle;       // +0x40 (cases 1, 0x0a, 0x15, 0x1e: newHerc/newTank/newDrone/newFlyer)
   void *curVehicleHard;   // +0x44 (that vehicle definition + 0x118)
   void *curVehicleMount;  // +0x48 (that vehicle definition + 0x128)
   char pad4c[0x54 - 0x4c];
   DatPlugin();
   ~DatPlugin();
   const char *consoleCallback(CMDConsole *, int id, int argc, const char *argv[]);
   void init();
   void echoCall(int argc, const char **argv);   // 0x40fe7c (GUESS name 0.3: twin CSDispatch::echoCall)
};

#endif
