// Reconstruction (partial file p7 of esBeamRenderImage.cpp, retail 1.000 0x493fe8: ESBeam::getUpdatePriority, 88 B). Pass 2 (beam2, 2026-11-27).
// File bounds: see esBeamRenderImage.cpp. Ghidra shows `void f(void)`; the disassembly returns a float in st0 and takes (CameraInfo*, DWORD, int)
// (ret 4, edx = camInfo): SimNetObject slot 23 (Tribes GameBase::getUpdatePriority form).
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

// 0x493fe8 (slot 23, GUESS 0.3 for the meaning): 1.0 when the scoping camera object is of type 0x200 and its id equals f9c (the owner id the beam was
// created with, +0x9c; pickMode's getObject(f9c) finds the target by it), else 0.
float ESBeam::getUpdatePriority(CameraInfo *camInfo, DWORD updateMask, int updateSkips)
{
   SimNetObject *cam = camInfo->camera;
   BitSet32 t = cam->getType();
   if (!(t & 0x200))
      return 0.0f;
   bool same = cam->getId() == f9c;
   if (same)
      return 1.0f;
   return 0.0f;
}
