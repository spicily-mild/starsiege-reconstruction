// Reconstruction (retail 1.000): the part of Starsiege's DataBlockManager that recon code uses. Only the nested class
// DataBlockManager::DataBlockBase is declared; the rest of the 1999 class is unknown.
// Evidence (sources.py DataBlockManager DataBlockBase, 2026-11-27): retail RTTI 0x5300b0 names DataBlockManager::DataBlockBase,
// 12 B, no bases, no vtable; RTTI 0x52e308 names SaveGame::Inventory with base DataBlockManager::DataBlockBase@0. Tribes has a
// DataBlockManager (tribes/program/code/dataBlockManager.cpp, a SimObject; its header dataBlockManager.h is not in the Tribes tree,
// so the file name is the one 38 Tribes files include) but no DataBlockBase; forks, Tribes 2 and the June 1999 debug build hold no
// name with DataBlockBase. The member layout is from the constructors of Pilot 0x553718, Inventory 0x5548cc and Campaign 0x554bc4,
// which all store 0, -1, 0 at +0, +4, +8 first (an inline base constructor). Member names are guesses (0.3).
// Was: struct SaveObject (stand-in name, recon/include/SaveGame.h and vehCustController_p.h, until 2026-11-27, W-047).
#ifndef _DATABLOCKMANAGER_H_
#define _DATABLOCKMANAGER_H_

class DataBlockManager
{
public:
   class DataBlockBase
   {
   public:
      char byte0;                        // +0x00
      int  int4;                         // +0x04, -1
      int  int8;                         // +0x08
      DataBlockBase() { byte0 = 0; int4 = -1; int8 = 0; }
   };
};

typedef char DataBlockBase_size_check[sizeof(DataBlockManager::DataBlockBase) == 12 ? 1 : -1];   // RTTI 0x5300b0: 12 B

#endif
