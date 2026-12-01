// Reconstruction (retail 1.000), Starsiege-only: private header of recon/program/code/guiEnterTextEdit.cpp (the drawing helpers of the game
// GUI, validateSaveName and SimGui::GuiEnterTextEdit). Nothing else includes it. File name GUESS (0.2): the file's only class is
// GuiEnterTextEdit; its first functions are free drawing helpers.
// sources.py GuiEnterTextEdit / validateSaveName / drawFrame (2026-12-01): no Tribes, fork or June 1999 name for any of them; validateSaveName is
// the scripting project's name (code_analysis_names, confidence 55) and the extern of inputConfigDelegate_p.h / saveLoadDelegate_p.h /
// recordingController.h; drawFrame is the name guiCellList_p.h gave 0x4bf000 (GUESS 0.3). The other helper names are GUESSES (0.3) from what
// they draw.
// GuiEnterTextEdit: RTTI 1116 B (0x45c) = GuiTextEdit's size (no members of its own), vtable 0x6cd4a8 (69 slots: 7 the implicit destructor
// 0x4bf54c, 13 onAdd 0x4bf498, 59 onKeyDown 0x4bf4b8), Responder vtable 0x6cd5c4 at +0x6c. The TaggedClass static is in the GUI persist-tag
// file (0x4cfb74 calls the constructor): no IMPLEMENT_PERSISTENT here.
#ifndef _GUIENTERTEXTEDIT_P_H_
#define _GUIENTERTEXTEDIT_P_H_

#include <g_surfac.h>
#include <ctype.h>
#include <string.h>
#include "simBase.h"
#include "console.h"
#include "simTagDictionary.h"
#include "simGuiCanvas.h"
#include "guiTextEdit_p.h"

void drawRoundRect(GFXSurface *sfc, const RectI *rect, DWORD color);         // 0x4bee64 (no caller in retail; GUESS name)
void drawRoundRect_f(GFXSurface *sfc, DWORD color, RectI rect);               // 0x4bef88 (HUD callers 0x50aa23, 0x52018d; GUESS name)
void drawFrame(GFXSurface *sfc, const RectI *rect, DWORD color);              // 0x4bf000 (GuiBmpList::onRenderCell; name of guiCellList_p.h)
void drawDottedRect(GFXSurface *sfc, const RectI *rect, DWORD color);        // 0x4bf208 (no caller in retail; GUESS name)
void drawDottedLineH(GFXSurface *sfc, const Point2I *a, const Point2I *b, DWORD color);   // 0x4bf2a4 (GUESS name)
void drawDottedLineV(GFXSurface *sfc, const Point2I *a, const Point2I *b, DWORD color);   // 0x4bf320 (GUESS name)
bool validateSaveName(const char *name, SimGui::Canvas *canvas);              // 0x4bf3a0

namespace SimGui
{

class GuiEnterTextEdit : public GuiTextEdit
{
private:
   typedef GuiTextEdit Parent;

public:
   GuiEnterTextEdit();                                  // 0x4bf47c
   virtual bool onAdd();                                // slot 13, 0x4bf498
   virtual void onKeyDown(const Event &event);          // slot 59, 0x4bf4b8
   DECLARE_PERSISTENT(GuiEnterTextEdit);
};

};

#endif
