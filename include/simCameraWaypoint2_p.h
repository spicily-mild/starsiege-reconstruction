// Reconstruction (private header of simCameraWaypoint2*.cpp; nothing else includes it). Starsiege-only; not a 1999 header.
// The PosCode helper at retail 0x49045c-0x490904 (position coder). Class layout comes from posCode_p.h (retail ctor 0x490884, see there).
// 0x4908ac (GUESS name terrainHeight 0.3) is a PosCode member, declared in posCode_p.h since H-008 (2026-12-01).
#ifndef _SIMCAMERAWAYPOINT2_P_H_
#define _SIMCAMERAWAYPOINT2_P_H_
#include "simBase.h"
#include "simTerrain.h"
#include "bitstream.h"
#include "posCode_p.h"
#endif
