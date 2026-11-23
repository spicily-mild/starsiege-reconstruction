// Reconstruction (Starsiege-only; partial file p7 of the SimCameraOrbit source, retail 1.000 0x407854-0x407888). The function is exact (identical after normalisation, 50 B) but the part is NOT swapped: with it in the list the integration relink fails (BSS shift -376 B at 0x71d394, 2.6 MB of code operands differ; the other six parts pass together): the dynamic_cast brings the type-descriptor communals @$xt$12SimNetObject/@$xt$9SimObject/SimContainer into the object. Blocker: those descriptors (retail 0x40246c, 0x407888, 0x40770c) must come from the part that owns the descriptor blocks.
// The class, its members and the free functions are declared in simCameraOrbit.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraOrbit.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraOrbit.h"
#include <string.h>

// 0x407854 (name as esNavMarker_p.h / herc_p2.cpp use it; GUESS 0.2): a container of the manager by id (a SimContainer cast of the object)
SimContainer *sub_407854(SimManager *m, int id, SimContainer *)
{
   SimObject *o = m->findObject(id);
   return o ? dynamic_cast<SimContainer *>(o) : 0;
}

