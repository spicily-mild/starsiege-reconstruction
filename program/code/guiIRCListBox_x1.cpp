// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiTextList::~GuiTextList, retail 0x4c5768 (slot 7 of the GuiTextList
// vtable 0x6d7ae8; 304 B incl. 96 B of RTTI data). Evidence: guiIRCListBox.h says the member destructors run inline in 0x4c4a80;
// this is the out-of-line one. Class stand-in (guiTextEdit_p.h declares no destructor and is shared): members as in that header.
#include "simResource.h"
#include "simGuiSimpleText.h"
#include "tVector.h"
#include <g_bitmap.h>

namespace SimGui
{
class GuiTextList : public SimpleText
{
public:
   struct Entry { Int32 stdTag; char *text; void *data; };
   Vector<Entry> textList;       // +0x2e0
   bool enumerate;               // +0x2f0
   bool noDuplicates;            // +0x2f1
   Resource<GFXBitmap> hBmpSelected;   // +0x2f4
   Int32 selectedRow;            // +0x2f8
   Int32 cellHeight;             // +0x2fc
   ~GuiTextList();
};

// 0x4c5768 (slot 7)
GuiTextList::~GuiTextList()
{
}
}
