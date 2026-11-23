// Reconstruction (partial file, twin integration). Retail 1.000 0x4f7ffc-0x4f8019 (1 function, 30 B, no _DATA).
// Code from recon/twins/left1_left1_j05.cpp (twin left1: ArrayCtrl::onKeyRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): an array control's key-repeat (class SimGui::GuiFancyList family).
// Named SimGui::GuiFancyList::onKeyRepeat since 2026-11-23 (the retail vtable slot 72 of GuiFancyList, function_names_retail.csv;
// guiActionList_p1 calls it by that name). It was ArrayCtrlB_g because ArrayCtrl_g::onKeyRepeat is defined in the 4e71fc partial file (a second definition would collide).
// The virtual onKeyDown is slot 59 (0xec): the 59 slots before it are DECLARED only, so no vtable is emitted.
// Layout as in the twin: Control base 0x6c bytes, Responder secondary base at +0x6c, root at +0x80.
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
namespace SimGui {
struct Event;
}
using SimGui::Event;
struct Control_g
{
   V10(a) V10(b) V10(c) V10(d) V10(e)
   virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
   virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8();
   virtual void onKeyDown(const Event &e);   // slot 59 (0xec)
   char _pad[0x68];
};
struct Responder14_g
{
   virtual void onMouseDown();
   char _pad[0x14 - 4];
};
struct RootCanvas_g
{
   char _pad[0x268];
   Responder14_g *firstResponder;
   Responder14_g *getFirstResponder() const { return firstResponder; }
};
namespace SimGui {
struct GuiFancyList : Control_g, Responder14_g
{
   RootCanvas_g *root;
   void onKeyRepeat(const Event &e);
};

}

// 0x4f7ffc
void SimGui::GuiFancyList::onKeyRepeat(const Event &e)
{
   if (root->getFirstResponder() == this)
      onKeyDown(e);
}
