// Reconstruction (partial file p6 of esBeamRenderImage.cpp, retail 1.000 0x493a98: ESBeam::getClass, 8 B). Pass 2 (beam2, 2026-11-27).
// File bounds: see esBeamRenderImage.cpp. getClass comes from IMPLEMENT_PERSISTENT in the 1999 file; the static `t` (0x6c7588, built by the
// static initialiser 0x494040) lies outside this part, so only the accessor is written (as PlayerManager_e1.cpp does).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x493a98 (slot 5 of Persistent::Base; retail: mov eax, 0x6c7588)
Persistent::AbstractTaggedClass *ESBeam::getClass() { return &ESBeam::t; }
