// Reconstruction (partial file, twin integration). Retail 1.000 0x4f2838-0x4f285a (1 function, 35 B, no _DATA).
// Code from recon/twins/job11.cpp (twin job11: BitmapBox::onAdd, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): a text control whose onAdd loads its bitmap array.
// The base call is real: SimGui::SimpleText::onAdd (swapped simGuiSimpleText.cpp, 0x5c0bdc), declared minimally with its
// real mangled name. The base is padded to 0x2f0 so that bmaTag sits at +0x2f0. No virtual specifiers (no vtable here);
// setBitmapArray is delinked (any name).
namespace SimGui {
class SimpleText { public: bool onAdd(); char _pad[0x2f0]; };
}
struct J11B4f2838 : SimGui::SimpleText {
   bool onAdd(); void setBitmapArray(int a);
   int bmaTag;                                                      // +0x2f0
};

// 0x4f2838
bool J11B4f2838::onAdd()
{
   if (!SimGui::SimpleText::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}
