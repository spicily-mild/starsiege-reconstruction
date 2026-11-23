// Reconstruction (Starsiege-only; partial file p7 of the SimCameraOrbit source, retail 1.000 0x407854-0x407888). The function is exact and swapped since 2026-11-23: the integration relink failed (+52 B at 0x4078e0 and at 0x451aa8, bss376's diagnosis, recon/notes/reports/bss376_2026-11-23.md) until the delinker's exported-communal rule dropped its unused ~SimNetObject copy and the function took the name 18 swapped objects reference, findObject(SimManager*, SimObjectId, SimContainer*).
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x407854 findObject (name from 18 swapped objects' references and Tribes simTemplates.cpp, which instantiates findObject<SimContainer> from simBase.h; confidence 0.9): a container of the manager by id (a SimContainer cast of the object)
SimContainer *findObject(SimManager *m, SimObjectId id, SimContainer *)
{
   SimObject *o = m->findObject(id);
   return o ? dynamic_cast<SimContainer *>(o) : 0;
}

