// Reconstruction (partial file, twin integration). Retail 1.000 0x4e0308-0x4e0337 (1 function, 48 B, no _DATA).
// Code from recon/twins/job10.cpp (twin job10, J10F4e0308::onAdd, verified SAME-SHAPE by scripts/twin_verify.py; 0x4e0308 twin).
// Class, member and file names are GUESSES (confidence 0.3). The base onAdd is the real SimGui::SimpleText::onAdd (swapped
// simGuiSimpleText.cpp, 0x5c0bdc), declared minimally with its real name. setFont and setFontHL are retail members (not swapped).
// Field offsets: fontNameTag +0x2f0, fontNameTagHL +0x2f8. No virtual function is defined here.

namespace SimGui {
class SimpleText
{
public:
   bool onAdd();        // real member, swapped simGuiSimpleText.cpp
};
class GuiTitleWin       // real names (tickerCtrl_p.h, ticker run 2026-11-26); minimal declaration for the two callees
{
public:
   void loadBitmaps(long tag);   // 0x4e0248 (was setFont)
   void setStyle(long s);        // 0x4e01d8 (was setFontHL)
};
}

struct J10F4e0308
{
   char _pad0[0x2f0];
   int fontNameTag;     // +0x2f0
   char _p1[4];
   int fontNameTagHL;   // +0x2f8
   bool onAdd();
};

// 0x4e0308
bool J10F4e0308::onAdd()
{
   if (!reinterpret_cast<SimGui::SimpleText *>(this)->onAdd()) return false;
   reinterpret_cast<SimGui::GuiTitleWin *>(this)->loadBitmaps(fontNameTag);    // was setFont
   reinterpret_cast<SimGui::GuiTitleWin *>(this)->setStyle(fontNameTagHL);     // was setFontHL
   return true;
}
