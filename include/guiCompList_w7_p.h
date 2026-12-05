// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/guiCompList_w7*.cpp (SimGui::GuiCompList 0x4e87c8-0x4ea9f8:
// buildSkinList, addCell, the vfunc 68). Includes the class header guiCompList_p.h unchanged. The answer of the object query 0x494 is declared
// here as in guiVehicleView_p.h (VehicleShapeQuery; same layout, +0x18 the shape instance; the stack frame of retail 0x4e87c8).
#ifndef _GUICOMPLIST_W7_P_H_
#define _GUICOMPLIST_W7_P_H_

#include "guiCompList_p.h"
#include "esShapeInstance.h"

struct SkinShapeQuery : public SimQuery
{
   int d04;
   unsigned char flag08;
   int pad0c;
   int d10, d14;
   ESShapeInstance *shape;              // +0x18 (answer)
   int thread;                          // +0x1c (answer)
   SkinShapeQuery() { type = 0x494; flag08 = 0; d10 = 0; d14 = 0; }
};

int __cdecl stricmp(const char *, const char *);   // retail 0x671af8

#endif
