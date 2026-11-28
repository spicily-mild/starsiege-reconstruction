/* Shim (not a reconstruction): BC5.02's math.h has no powf, which the Tribes Ml/Inc/m_base.h uses (m_pow2).
   Found first on the include path (scripts/calibrate.py); includes the real header, then adds powf. */
#ifndef SHIM_MATH_H
#define SHIM_MATH_H
#include <C:\BC5\INCLUDE\math.h>
inline float powf(float a, float b) { return (float)pow(a, b); }
#endif
