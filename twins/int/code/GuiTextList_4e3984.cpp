// Reconstruction (partial file, twin integration). Retail 1.000 0x4e3984-0x4e39a6 (1 function, 34 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02: TextList_g::becomeFirstResponder, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). Reduced layout (no vptr, so no vtable is emitted).
namespace SimGui {
struct GuiTextList   // was TextListBFR_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList
{
   char _pad[0x1b4];
   bool active;     // +0x1b4
   int getNumEntries();
   bool becomeFirstResponder();
};

// 0x4e3984
bool GuiTextList::becomeFirstResponder()
{
   return (active && getNumEntries());
}

} // namespace SimGui
