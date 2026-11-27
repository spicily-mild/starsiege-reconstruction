// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x481fc0-0x483408 vriDrawBox, clearSkinned: 0x4828c8-0x482b68). All names are GUESSES, see vehicleRenderImage_p.h.
// Bounds (evidence): the file starts at the VehicleRenderImage constructor 0x481f34 (140 B, BaseShadowRenderImage + Material constructors; 0x481e40 before it is the previous file's Timer helper, the
// swapped vehicle_p3b ends at 0x481e40), its first function after it is 0x481fc0; it ends with the TaggedClass<ESRegenEvent>/<ESDestroyEvent> create/dump block 0x48383c-0x48398c
// (0x48398c starts a Timer-using function of the next file: another class). The ES events' pack/unpack (0x483410-0x483724) sit inside it, the registration objects' static initialiser 0x483724.
#include "vehicleRenderImage_p.h"
#include <string.h>
#include <g_surfac.h>
#include "simContainer.h"

// 0x4828c8 (GUESS 0.2; a free function in retail, name vriDrawBox is a guess): the box as twelve lines in a colour (the same code as the bounding box of SSRenderImage::render)
void vriDrawBox(Box3F *b, TS::RenderContext *rc, int color)
{
   rc->getSurface()->setFillColor(color, (DWORD)-1);
   TS::PointArray *pArray = rc->getPointArray();
   Point3F pts[8];
   pts[0].set(b->fMin.x, b->fMin.y, b->fMin.z);
   pts[1].set(b->fMin.x, b->fMax.y, b->fMin.z);
   pts[2].set(b->fMin.x, b->fMax.y, b->fMax.z);
   pts[3].set(b->fMin.x, b->fMin.y, b->fMax.z);
   pts[4].set(b->fMax.x, b->fMin.y, b->fMin.z);
   pts[5].set(b->fMax.x, b->fMax.y, b->fMin.z);
   pts[6].set(b->fMax.x, b->fMax.y, b->fMax.z);
   pts[7].set(b->fMax.x, b->fMin.y, b->fMax.z);
   pArray->reset();
   int start = pArray->addPoints(8, pts);
   pArray->drawLine(start + 0, start + 1, color);
   pArray->drawLine(start + 1, start + 2, color);
   pArray->drawLine(start + 2, start + 3, color);
   pArray->drawLine(start + 3, start + 0, color);
   pArray->drawLine(start + 4, start + 5, color);
   pArray->drawLine(start + 5, start + 6, color);
   pArray->drawLine(start + 6, start + 7, color);
   pArray->drawLine(start + 7, start + 4, color);
   pArray->drawLine(start + 0, start + 4, color);
   pArray->drawLine(start + 1, start + 5, color);
   pArray->drawLine(start + 2, start + 6, color);
   pArray->drawLine(start + 3, start + 7, color);
}

// 0x482b60 (GUESS 0.2)
void VehicleRenderImage::clearSkinned()
{
   skinned = false;
}

