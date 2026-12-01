// Reconstruction (retail 1.000 0x50ba2c-0x50bdd0, Starsiege-only class SimGui::HudMeterCheckBox, RTTI 644 B; the file name hudMeterCheckBox.cpp
// is a GUESS 0.3). Names are GUESSES, see include/hudMeterCheckBox_p.h. simGuiHud.h calls this class HudPopItem (guess 0.2, ctor 0x50ba2c).
//
// FILE BOUNDS (evidence, metercheckbo 2026-12-01). The brief's range 0x50bab4-0x50be2c is not a file:
//  * start 0x50ba2c = the constructor, the first and only user of vtable 0x6dd02c (xref.py) and of the Responder vtable 0x6dd140. Before it:
//    0x50b9d0-0x50ba24 are the Responder thunks of the file before (HudCloseBox, vtable 0x6dcec8, its constructor 0x50b8a0); 0x50b9c8 is
//    HudSimpleText::getMouseCursorTag (slot 40 of both).
//  * contents: ctor 0x50ba2c, setMeterType 0x50ba94, onAction 0x50bab4 (slot 52), onRender 0x50bb84 (slot 30), the two inline virtuals
//    0x50bd74/0x50bd78 (becomeFirstResponder, hudSlot63), the ten Responder thunks 0x50bd80-0x50bdc8 (the GUI class end marker; the first returns
//    through 0x50bd74).
//  * end 0x50bdd0 = HudPalModCtrl's constructor (vtable 0x6dd358; its own file hudPalModCtrl.cpp, whose data 0x6dd184 follows this file's vtables
//    0x6dd02c-0x6dd180).
//  * the ctor 0x50ba2c and the thunks are outside the brief's hard limits (0x50ba94-0x50c118): this draft contains the ctor only so the class
//    compiles whole; the part hudMeterCheckBox_p1.cpp holds the functions inside the limits.
#include "hudMeterCheckBox_p.h"
#include "simTagDictionary.h"
#include <g_surfac.h>

namespace SimGui
{

// GUESS 0.2: a cast helper of the 1999 file (retail keeps the argument of each cast in a register, like an inline function's parameter)
template <class T, class S> inline T *castTo(S *p)
{
   return dynamic_cast<T *>(p);
}

// 0x50ba2c
HudMeterCheckBox::HudMeterCheckBox()
{
   active = true;
   meterType = 0;
   boxW = 0x28;
   boxH = 0x3c;
   sets[0].fontTag = 0x24a48;
   sets[0].bitmapTag = 0x24a46;
   sets[1].fontTag = 0x24a49;
   sets[1].bitmapTag = 0x24a47;
}

// 0x50ba94 (GUESS 0.3)
void HudMeterCheckBox::setMeterType(Int32 type)
{
   meterType = type;
   titleTag = hudMeterTable[meterType].resTag;
}

// 0x50bab4 (slot 52): gives the meter the next set id of its list (wraps)
void HudMeterCheckBox::onAction()
{
   HudManager *hud = castTo<HudManager>(manager->findObject(0x28b));
   if (hud)
   {
      HudMtrCtrl *m = castTo<HudMtrCtrl>(hud->findControlWithTag(hudMeterTable[meterType].tag));
      if (m)
      {
         Vector<HudSetId> *ids = m->hudSlot72();
         int cur = m->hudSlot73();
         int i = 0;
         while (i < ids->size() && cur != (*ids)[i])
            i++;
         i++;
         if (i >= ids->size())
            i = 0;
         m->hudSlot71((*ids)[i]);
      }
   }
}

// 0x50bb84 (slot 30): the title in the font of the state, then the meter's current set name beside it
void HudMeterCheckBox::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   HudManager *hud = castTo<HudManager>(manager->findObject(0x28b));
   if (hud)
   {
      HudMtrCtrl *m = castTo<HudMtrCtrl>(hud->findControlWithTag(hudMeterTable[meterType].tag));
      if (m)
      {
         Resource<GFXFont> *res;
         if (stateOver)
            res = (Resource<GFXFont> *) &sets[hudMode].bitmap;
         else
            res = &sets[hudMode].font;
         GFXFont *font = *res;
         if (font)
         {
            sfc->drawText_p(font, &offset, text);
            Point2I p((&boxW)[hudMode], 0);
            p += offset;
            const char *name = 0;
            switch (m->hudSlot73())
            {
            case 0: name = SimTagDictionary::getString(0x1fc10); break;
            case 1: name = SimTagDictionary::getString(0x1fc11); break;
            case 2: name = SimTagDictionary::getString(0x1fc12); break;
            case 3: name = SimTagDictionary::getString(0x1fc13); break;
            case 4: name = SimTagDictionary::getString(0x1fc14); break;
            case 5: name = SimTagDictionary::getString(0x1fc97); break;
            case 6: name = SimTagDictionary::getString(0x1fc98); break;
            case 7: name = SimTagDictionary::getString(0x1fc9e); break;
            case 8: name = SimTagDictionary::getString(0x1fc9f); break;
            case 9: name = SimTagDictionary::getString(0x1feda); break;
            }
            sfc->drawText_p(font, &p, name);
         }
      }
   }
}

}
