// Reconstruction (Starsiege-only; partial file z1 of the SimCameraEasy source, retail 1.000 0x4088ec-0x40898c: the inline heading helper of the first matrix row, as in vehicle_p1e.cpp tmatHeading 0x4793e0).
// Name GUESS (0.3): easyHeading; atan2 of the transformed (1,0,0), 0 when x or y is 0; the 40-byte RMat3F (flags + 9 floats) is copied to the stack, callee 0x64d7c0 = m_Point3F_RMat3F_mul.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"
#include <m_trig.h>
#include <m_mul.h>

float easyHeading(RMat3F *p)
{
   Point3F fwd(1.0f, 0.0f, 0.0f);
   Point3F v;
   RMat3F tm = *p;
   m_Point3F_RMat3F_mul(&fwd, &tm, &v);
   if (v.x != 0 && v.y != 0)
      return m_atan(v.x, v.y);
   return 0.0f;
}
