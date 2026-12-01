// Reconstruction (private header of simCameraWaypoint2*.cpp; nothing else includes it). Starsiege-only; not a 1999 header.
// The PosCode helper at retail 0x49045c-0x490904 (position coder). Class layout comes from posCode_p.h (retail ctor 0x490884, see there).
// 0x4908ac (GUESS name terrainHeight 0.3) is not declared in posCode_p.h: a PosCode member, terrain +0x18, so it is declared here as a file-local helper.
#ifndef _SIMCAMERAWAYPOINT2_P_H_
#define _SIMCAMERAWAYPOINT2_P_H_
#include "simBase.h"
#include "simTerrain.h"
#include "bitstream.h"
#include "posCode_p.h"
#endif
