// Reconstruction (retail 1.000): SimGui::BulletSimpleText, RTTI 0x4be7b4, 740 B, base SimpleText@0, vtable 0x6ccf98 (66 slots).
// Replaces Tribes' darkstar/SimGui/inc/simGuiBulletSimpleText.h (recon/include is searched first). Used by simGuiBulletSimpleText.cpp and
// debriefDelegate_p.h (which declared the class itself with a guessed `Int32 bulletSize` until 2026-12-01).
// retail 1.000 differs from Tribes' simGuiBulletSimpleText.h: one Resource<GFXBitmap> instead of three Int32s (see the .cpp header).
#ifndef _H_SIMGUIBULLETSIMPLETEXT
#define _H_SIMGUIBULLETSIMPLETEXT

#include <simguisimpletext.h>
#include <g_bitmap.h>

namespace SimGui
{
class BulletSimpleText : public SimpleText
{
   typedef SimpleText Parent;

   Resource<GFXBitmap> bullet;   // +0x2e0 (name GUESS 0.4)

public:
   BulletSimpleText();
   ~BulletSimpleText();

   bool onAdd();
   void onRender(GFXSurface *, Point2I, const Box2I &);
   void resize(const Point2I &newPosition, const Point2I &newExtent);

   DECLARE_PERSISTENT(BulletSimpleText);   // slot 5: getClass 0x4c5b84 (the 8-byte block of getClass functions, another file)
};
};

#endif
