// Reconstruction (UNSWAPPED draft p13 of esBeamRenderImage.cpp, retail 1.000 0x4913a8-0x491504: ESBeam constructors and destructor). Pass 4 (beam4, 2026-11-28).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#define ESBEAM_CTOR_PART
#include "esBeamRenderImage_p.h"

// 0x4913a8 (GUESS 0.2 for the roles: stack arguments are pushed left to right, so the last one is at [ebp+8]: tgt -> +0xdc, pac [ebp+0xc] -> +0xac, pb8 -> +0xb8, origin [ebp+0x14] -> +0xa0)
ESBeam::ESBeam(int id, int owner, Point3F *vOrigin, Point3F *vPb8, Point3F *vPac, SimObject *tgt) : rng(0x8377), vec(5)
{
   resetState();
   dataId = id;
   f9c = owner;
   origin = *vOrigin;
   pb8 = *vPb8;
   pac = *vPac;
   notifyObj = (SimNetObject *)tgt;
   if (notifyObj)
      deleteNotify(notifyObj);
   added = true;
}

// 0x491470
ESBeam::ESBeam() : rng(0x8377), vec(5)
{
   resetState();
}

// 0x4914ac
ESBeam::~ESBeam()
{
   delete [] nodes;
}
