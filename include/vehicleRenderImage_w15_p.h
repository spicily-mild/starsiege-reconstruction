// Reconstruction (private header of vehicleRenderImage_w15*.cpp: the holes 0x4820a8-0x4828c8 and 0x482b68-0x483148 of the VehicleRenderImage file; nothing else includes it).
// All names are GUESSES. Layout evidence is in vehicleRenderImage_p.h (included here, never edited).
#ifndef _VEHICLERENDERIMAGE_W15_P_H_
#define _VEHICLERENDERIMAGE_W15_P_H_
#include "vehicleRenderImage_p.h"
class SimObject;
class ESShapeInstance;
class TMat3F;
// 0x482b68 (vehicle_m.h declares it with this signature; the debris lighting coefficient): the lighting under a shape (a ground probe)
char sub_482b68(float *out, TMat3F *xf, ESShapeInstance *shape, SimObject *root);
// 0x482e10 (GUESS 0.2): re-probes the ground under the image's shape; sets skinned/skin colour/scale
// (declared as a member in the .cpp through a free function: the class header is not edited)
void vriGroundProbe(VehicleRenderImage *img);
// retail's min/max templates (the Borland form: min(a,b) = a < b ? a : b, max(a,b) = a < b ? b : a, results by reference); GUESS names
template <class T> inline const T &vriMin(const T &a, const T &b) { return (a < b) ? a : b; }
template <class T> inline const T &vriMax(const T &a, const T &b) { return (a < b) ? b : a; }
extern bool ssAimMode;     // 0x6c7d70 (the aim/debug flag of staticShape_p.h, GUESS 0.2: draws the boxes, routes the shape through the AimObj helpers)
extern float vriShadowScale; // 0x6c67a0 (GUESS 0.2: float 1.0f, the first datum of the VehicleRenderImage file's data; the shadow detail scale handed to drawShadow)
// 0x482804 (GUESS 0.2): a line from the first to the second point of the box in a colour (twin of vriDrawBox for two points)
void vriDrawLine(Box3F *b, TS::RenderContext *rc, int color);
#endif
