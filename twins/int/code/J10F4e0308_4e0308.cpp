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
}

struct J10F4e0308
{
   char _pad0[0x2f0];
   int fontNameTag;     // +0x2f0
   char _p1[4];
   int fontNameTagHL;   // +0x2f8
   bool onAdd();
   void setFont(int);
   void setFontHL(int);
};

// 0x4e0308
bool J10F4e0308::onAdd()
{
   if (!reinterpret_cast<SimGui::SimpleText *>(this)->onAdd()) return false;
   setFont(fontNameTag);
   setFontHL(fontNameTagHL);
   return true;
}
