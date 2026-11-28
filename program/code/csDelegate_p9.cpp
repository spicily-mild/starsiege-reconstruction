// Reconstruction (retail 1.000), Starsiege-only. File B of the range 0x460bd0-0x4616dc (the queue label Net::CSDelegate is wrong: nothing
// here is CSDelegate): the SplineUpdateEvent file, retail 0x4614e8-0x461748 (the twin part recon/twins/int/code/SplineUpdateEvent_g_4616dc.cpp
// holds pack/unpack 0x4616dc/0x461714). Bounds (evidence): 0x4614e8 is the inline getClass() (mov eax, 0x6c4c48) that the vtable 0x6c4d24 holds
// at the 0x4614e8 slot; 0x4611b4-0x4614e8 is the type-descriptor block of the previous file; 0x461748 constructs SSTimerSet (ssTimerSet.cpp).
// Data: ".dtb .dtf .sae" (C38 literals, grdBlock.h grdFile.h simAction.h), then the dump format "%8d %s\n" (0x6c4cf7).
// File name and class name SplineUpdateEvent (retail RTTI, verified) ; the file name is a GUESS (0.3).
#include "grdBlock.h"
#include "grdFile.h"
#include "simAction.h"
#include "csDelegate_p.h"

IMPLEMENT_PERSISTENT_TAG(SplineUpdateEvent, 0x473);

