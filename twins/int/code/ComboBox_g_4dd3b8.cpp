// Reconstruction (partial file, twin integration). Retail 1.000 0x4dd3b8-0x4dd3da (1 function, 34 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03: ComboBox::updateFromArrayCtrl, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the combo box's update from its array control.
// The setText call is virtual (slot 65, 0x104 of the vtable): the 65 slots before it are DECLARED only, never defined here,
// so no vtable is emitted (the twin's inline bodies are left out on purpose). The call goes through the vtable as in retail.
// getSelectedText is delinked (any name).
#define VD10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
namespace SimGui { struct GuiTextList { const char *getSelectedText(); }; }   // was TextList_g (stand-in, 2026-11-26): the real class is SimGui::GuiTextList
struct ComboPopUp_g { char _pad0[0x1c4]; void *ac; };   // ac at +0x1c4
namespace SimGui
{
class GuiComboBox                            // was ComboBox_g (stand-in, 2026-11-26): the real class is SimGui::GuiComboBox (guiCombo_p.h)
{
public:
   VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f)
   virtual void g0(); virtual void g1(); virtual void g2(); virtual void g3(); virtual void g4();
   virtual void setText(const char *text);   // slot 65 (0x104)
   char _pad0[0x40];                          // vptr (4) + 0x40 = 0x44
   void *manager;                             // +0x44
   char _pad1[0x2b8];                         // 0x48..0x2ff
   void *popUpCtrl;                           // +0x300
   void updateFromArrayCtrl();                // 0x4dd3b8
};


// 0x4dd3b8
void GuiComboBox::updateFromArrayCtrl()
{
   setText(((GuiTextList *)((ComboPopUp_g *)popUpCtrl)->ac)->getSelectedText());
}

} // namespace SimGui
