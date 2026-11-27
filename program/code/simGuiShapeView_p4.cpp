// Reconstruction (partial file p4 of simGuiShapeView.cpp, retail 1.000 0x4edbb8-0x4edbbf: becomeFirstResponder (slot 61); no data). The constructor 0x4eac30 (it emits the vtables, C30)
// is not in any part. Bounds of the whole 1999 file and the layout evidence: see simGuiShapeView.cpp and guiShapeView_p.h. Names are GUESSES (0.3-0.4).
#include <string.h>
#include <math.h>
#include <dinput.h>
#include "simTagDictionary.h"
#include "guiShapeView_p.h"

namespace SimGui
{

// 0x4edbb8 (slot 61)
bool GuiShapeView::becomeFirstResponder()
{
   return wantsFirstResponder;
}

};
