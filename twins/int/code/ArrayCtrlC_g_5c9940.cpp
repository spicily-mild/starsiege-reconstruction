// RETIRED 2026-11-25 (52nd session): not in tools/swaps.txt. This function is SimGui::ScrollCtrl::onKeyRepeat (Tribes simGuiScrollCtrl.cpp
// body, between the ScrollCtrl parts p2 and p3); it is now the last function of recon/simgui/code/simGuiScrollCtrl_p2.cpp.
// was ArrayCtrlC_g::onKeyRepeat (stand-in class; tables/placeholder_names.csv). Kept as the twin-integration record.
// Reconstruction (partial file, twin integration). Retail 1.000 0x5c9940-0x5c995d (1 function, 30 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: ArrayCtrl::onKeyRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): an array control's key-repeat (class SimGui::GuiFancyList family).
// Renamed ArrayCtrlC_g: other partial files define ArrayCtrl_g and ArrayCtrlB_g with other members.
// The virtual onKeyDown is slot 55 (0xdc): the 55 slots before it are DECLARED only, so no vtable is emitted.
// Layout as in the twin: Control base 0x6c bytes, responder secondary base at +0x6c, root at +0x80.
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
struct KEvent { int k; };
class KResp { public: virtual void r0(); char _p[0x10]; };
class KRoot { public: char _p[0x268]; KResp* first; KResp* getFirstResponder() const { return first; } };
class KCtrlA {
public:
   V10(a) V10(b) V10(c) V10(d) V10(e)
   virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
   virtual void onKeyDown(const KEvent& e);   // slot 55 (0xdc)
   char _p0[0x68];
};
class ArrayCtrlC_g : public KCtrlA, public KResp {
public:
   KRoot* root;
   void onKeyRepeat(const KEvent& e);
};

// 0x5c9940
void ArrayCtrlC_g::onKeyRepeat(const KEvent& e)
{
   if (root->getFirstResponder() == this)
      onKeyDown(e);
}
