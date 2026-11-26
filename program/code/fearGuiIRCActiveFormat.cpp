// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiIRCActiveTextFormat (a clickable text line of the IRC chat view) and the
// out-of-line destructor of SimGui::GuiTextFormat. Back-port of Tribes FearGui::FGIRCActiveTextFormat
// (tribes/program/code/fearGuiIRCActiveTextFormat.cpp). Layout: guiIRCView.h (the declaration the swapped guiIRCView.cpp uses: RTTI 1020 B, base
// GuiTextFormat 764 B, +0x2fc char szAction[256]); the Tribes onRender is the same code but for the retail 1.000 constants (frame colour 0xed,
// fonts from the table the base keeps at +0x1bc).
// Bounds (evidence): 0x4c28e0 is the constructor (TextFormat::TextFormat, then the GuiTextFormat vtable stores, then its own): the file
// start; the Responder thunk 0x4c28d8 before it ends the previous file (GuiIRCJoinControl). It ends with the type descriptors 0x4c2b8c /
// 0x4c2c48, the nine Responder thunks 0x4c2c00-0x4c2c40, GuiTextFormat's destructor 0x4c2ca8 and the nine thunks 0x4c2cd0-0x4c2d10; 0x4c2d18
// is the comparison function of the server list (reads $client::IRCServerListSortInc's static): the next file (fearGuiIRCServerList).
#include "simBase.h"
#include "console.h"
#include "simGuiCtrl.h"
#include "simGuiActiveCtrl.h"
#include "simGuiTextFormat.h"
#include <g_surfac.h>
#include <g_font.h>
#include <string.h>

namespace SimGui
{

class GuiTextFormat : public TextFormat
{
public:
   // ~GuiTextFormat: not declared (implicit virtual destructor 0x4c2ca8, slot 7, a communal after the thunks: retail stores no vptr, as
   // Borland's compiler-generated destructors; an explicit `virtual ~GuiTextFormat() {}` stores two)
   Persistent::Base::Error read(StreamIO &sio, int a, int b);    // slot 0, 0x50023c (another file; signature as Tribes SimGuiTextFormat.h)
   Persistent::Base::Error write(StreamIO &sio, int a, int b);   // slot 1, 0x5000e4 (another file)
   virtual int getHeight(void) { return mHeight + 2; }        // slot 62, 0x4c2bf4: GuiTextFormat's (retail vtables 0x6ce364 and 0x6ce210 both hold it), inline: a
                                                              // communal after the type descriptor 0x4c2b8c (retail order); the Tribes FGIRCActiveTextFormat .cpp has no getHeight
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4fff3c (another file; without it the delinker names 0x4fff3c TextFormat::onRender)
   void inspectRead(Inspect *insp);                           // slot 11, 0x50001c (another file; signature as Tribes ActiveCtrl). GuiTextFormat's own slots
                                                              // (retail vtable 0x6ce364 vs TextFormat's 0x6f6160): 0 1, 5 (DECLARE_PERSISTENT), 7, 11, 12, 30, 62
   void inspectWrite(Inspect *insp);                          // slot 12, 0x500084 (another file)
   DECLARE_PERSISTENT(GuiTextFormat);                         // getClass / TaggedClass: another file's tail
};

class GuiIRCActiveTextFormat : public GuiTextFormat
{
private:
   typedef GuiTextFormat Parent;
public:
   char szAction[256];                                        // +0x2fc
   GuiIRCActiveTextFormat();                                  // 0x4c28e0
   virtual ~GuiIRCActiveTextFormat();                         // 0x4c2918 (slot 7)
   void setClickAction(const char *lpszAction);               // 0x4c294c
   bool isClickable();                                        // 0x4c2980
   void setStateOver(bool fStateOver);                        // 0x4c2994
   virtual void onMouseDown(const Event &event);              // 0x4c299c (slot 54)
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // 0x4c29c8 (slot 30)
   DECLARE_PERSISTENT(GuiIRCActiveTextFormat);                // getClass / TaggedClass: another file's tail
};

// 0x4c28e0
GuiIRCActiveTextFormat::GuiIRCActiveTextFormat()
{
   szAction[0] = '\0';
   active = true;
}

// 0x4c2918 (slot 7)
GuiIRCActiveTextFormat::~GuiIRCActiveTextFormat()
{
}

// 0x4c294c
void GuiIRCActiveTextFormat::setClickAction(const char *lpszAction)
{
   strcpy(szAction, lpszAction);
}

// 0x4c2980
bool GuiIRCActiveTextFormat::isClickable()
{
   return (szAction[0] != '\0');
}

// 0x4c2994
void GuiIRCActiveTextFormat::setStateOver(bool fStateOver)
{
   stateOver = fStateOver;
}

// 0x4c299c (slot 54)
void GuiIRCActiveTextFormat::onMouseDown(const Event &)
{
   if (stateOver && szAction[0] != '\0')
   {
      Console->evaluatef(szAction);
   }
}

// 0x4c29c8 (slot 30)
void GuiIRCActiveTextFormat::onRender(GFXSurface *sfc, Point2I offset, const Box2I &)
{
   GFXFont *font;

   if (mOrgTextPtr)
   {
      if (stateOver && szAction[0] != '\0')
      {
         sfc->drawRect2d(&RectI(offset.x, offset.y + 1, offset.x + extent.x - 10, offset.y + extent.y - 1), 0xed);
      }

      offset.x += 4;
      offset.y -= 2;

      char *localBuffer = strnew(mOrgTextPtr);

      Vector<msgFormat>::iterator i;
      for (i = msgLines.begin(); i != msgLines.end(); i++)
      {
         font = fontArray[i->fontType].font;

         Point2I textOffset = offset + i->offset;

         char *textPtr = localBuffer + i->startChar;
         if (i->length > 0)
         {
            char temp = textPtr[i->length];
            textPtr[i->length] = '\0';

            sfc->drawText_p(font, &textOffset, textPtr);

            textPtr[i->length] = temp;
         }
      }

      delete [] localBuffer;

      for (int j = 0; j < mBitmapCount; j++)
      {
         Point2I bmpOffset = offset + mBitmaps[j].offset;
         bmpOffset.y += 0;      // retail 1.000 shows `add [y], 0` here (a leftover of a removed adjustment; GUESS)
         sfc->drawBitmap2d(mBitmaps[j].bmp, &bmpOffset);
      }
   }
}

};
