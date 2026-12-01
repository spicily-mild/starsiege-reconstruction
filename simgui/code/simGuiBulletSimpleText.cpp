// Reconstruction (retail 1.000 0x4be558-0x4be7b4, 5 functions; type descriptor 0x4be7b4; Tribes file darkstar/SimGui/code/simGuiBulletSimpleText.cpp).
// retail 1.000 differs from Tribes throughout: the 1999 class draws a BITMAP bullet, not a drawn circle or square.
//   RTTI 0x4be7b4: 740 B = SimpleText (736) + one dword at +0x2e0, a Resource<GFXBitmap> (the destructor 0x4be580 unlocks it first; onAdd 0x4be62c
//   loads tag 0x2718d = IDBMP_PING_GREEN by tables/tag_refs_retail.csv and sets attribute bit 1 = BMA_TRANSPARENT). Tribes' iBulletSize /
//   iBulletSpacing / iBulletType, getExtent, the inspect and persist read/write functions are absent in 1.000 (vtable 0x6ccf98, class_vtable.py:
//   slots 0/1/11/12 are SimpleText's; the only overrides are the dtor 7, onAdd 13, onRender 30, resize 32).
//   The member name `bullet` is a GUESS (0.4). The 5-pixel gap and the +3 vertical offset are retail constants (0x4be733, 0x4be6f8).
// sources.py BulletSimpleText: recon/include/debriefDelegate_p.h declares this class with `Int32 bulletSize` at +0x2e0 (GUESS 0.3); this file
// shows that dword is the bitmap resource: the class is now declared in recon/include/simGuiBulletSimpleText.h, which debriefDelegate_p.h includes.
#include <simguisimpletext.h>
#include <g_surfac.h>
#include <g_bitmap.h>
#include <g_font.h>
#include <simResource.h>
#include "simGuiBulletSimpleText.h"

namespace SimGui
{

// 0x4be558
BulletSimpleText::BulletSimpleText()
{
}

// 0x4be580 (slot 7)
BulletSimpleText::~BulletSimpleText()
{
}

// 0x4be62c (slot 13)
bool BulletSimpleText::onAdd()
{
   if (Parent::onAdd())
   {
      bullet = SimResource::loadByTag(manager, 0x2718d, true);   // IDBMP_PING_GREEN
      bullet->attribute |= BMA_TRANSPARENT;
      extent.x += bullet->getWidth() + 5;
      return true;
   }
   return false;
}

// 0x4be694 (slot 30)
void BulletSimpleText::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if ((bool)hFont)
   {
      Point2I at(offset.x, offset.y);
      at.y += (hFont->fi.fontHeight - bullet->getHeight()) / 2;   // the unscaled height (+0x24), not getHeight()
      at.y += 3;
      sfc->drawBitmap2d(bullet, &at);
      offset.x += bullet->getWidth() + 5;
      sfc->drawText_p(hFont, &offset, text);
   }
   renderChildControls(sfc, offset, updateRect);
}

// 0x4be784 (slot 32)
void BulletSimpleText::resize(const Point2I &newPosition, const Point2I &newExtent)
{
   Parent::resize(newPosition, Point2I(bullet->getWidth() + newExtent.x + 5, newExtent.y));
}

};
