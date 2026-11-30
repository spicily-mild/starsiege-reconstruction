// Reconstruction (retail 1.000, Starsiege-only; class run `gsl1` 2026-11-30). Private header of simGuiServerList*.cpp: SimGui::GuiServerList
// (the server list of the join screen: a GuiFancyList of ESCSDelegate::GameInfo records) and the scroll container GuiServerScrollList.
// Layout evidence (retail RTTI 916 B = 0x394, base GuiFancyList 0x360; ctor 0x4e4e9c; vtable 0x6d8160, 73 slots, Responder vtable 0x6d828c at +0x6c):
//   0x360..0x37b  seven Resource<GFXBitmap> and 0x37c a Resource<GFXFont> the constructor zeroes and onAdd loads (names GUESS)
//   0x380 char *selectedAddress (strnew copy of the selected row's address, made by setSelectedRow 0x4e5734, searched by 0x4e57b8)
//   0x384 Vector<GameInfo*> servers (count 0x384, size 0x388, block size short 0x38c, flags 0x38e, array 0x390; block size 5 from the ctor)
// The constructor sets numColumns 10, fixedSize (1, 0), fontNameTagHL 0x251de, fontNameTagDisabled 0x251df, tag 0x230f3, numRows 0, sortIncreasing
// false and varPrefix "$client::GFLServerList" (the console variables GFLServerList0..8 are read by onAdd).
// recon/include/joinDelegate_p.h declares a thinner GuiServerList for the includers of joinDelegate*.cpp; this header is for this file only.
// Every member and non-override function name is a GUESS (confidence 0.3); sources.py showed no Tribes / fork / June 1999 name for them.
#ifndef _SIMGUISERVERLIST_H_
#define _SIMGUISERVERLIST_H_

#include "simGuiFancyList.h"
#include "esCSDelegate.h"
#include "tVector.h"
#include "simResource.h"
#include <g_bitmap.h>
#include <g_font.h>

namespace SimGui
{

class GuiServerList : public GuiFancyList
{
private:
   typedef GuiFancyList Parent;

public:
   typedef ESCSDelegate::GameInfo GameInfo;

   Resource<GFXBitmap> icon0, icon1, icon2, icon3, icon4, icon5, icon6;   // +0x360 (loaded by onAdd: tags 0x27110, 0x2711e, 0x27131, 0x27187, 0x27188, 0x27189, 0x2718a in the order 0 1 3 5 6 4 2)
   Resource<GFXFont> fontNoMatch;           // +0x37c (tag 0x251e2; the font of a row whose game version does not match)
   char *selectedAddress;                   // +0x380
   Vector<GameInfo *> servers;              // +0x384

   GuiServerList();                         // 0x4e4e9c
   ~GuiServerList();                        // declared only (out of line elsewhere)

   bool onAdd();                            // 0x4e4f70, slot 13

   void sort();                             // 0x4e5da0, slot 66
   void setSelectedRow(int row);            // 0x4e5734, slot 67
   void onCellSelect(int row, int col);     // 0x4e56f4, slot 69
   void onRenderCell(GFXSurface *sfc, int col, Point2I pos, int row);

   void findSelectedAddress();              // 0x4e57b8 (GUESS 0.3)
   void addAddress(const char *name, const char *address, bool favorite);   // 0x4e583c (GUESS 0.3)
   void addServer(GameInfo *info);          // 0x4e5974 (GUESS 0.3)
   void removeAddress(const char *address); // 0x4e5c68 (GUESS 0.3)
   void clear();                            // 0x4e5d3c (GUESS 0.3)
};

class GuiServerScrollList : public GuiFancyScrollList
{
private:
   typedef GuiFancyScrollList Parent;

public:
   GuiServerScrollList();
   ~GuiServerScrollList();
   bool onAdd();                            // declared only: retail's vtable (0x6d4eb4) is not in this file
   void onWake();                           // 0x4e650c, slot 44 (GUESS: the list is made when the dialog wakes)
};

};

#endif
