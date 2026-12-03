// Reconstruction (Starsiege-only guess): 0x4477f8 (40 B), the deleting destructor in vtable slot 0 of StaticShape::SSRenderImage (0x6ba4c0).
// It calls ~BaseShadowRenderImage and then the operator delete (0x448508). Which 1999 file it belongs to is unknown (it sits among type descriptors, not
// near the class's other functions); the constructor at 0x454200 is in staticShape_p2.cpp. Name and placement are a GUESS (0.4).
#include "staticShape_p.h"

SSRenderImage::~SSRenderImage()
{
}
