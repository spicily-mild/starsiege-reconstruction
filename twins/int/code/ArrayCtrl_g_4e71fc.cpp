// Reconstruction (partial file, twin integration). Retail 1.000 0x4e71fc-0x4e7219 (1 function, 30 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03: ArrayCtrl::onKeyRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the array control's key-repeat, forwarded to onKeyDown when
// the control is the root's first responder. The virtual onKeyDown is slot 59 (0xec): the 59 slots before it are DECLARED
// only, never defined here, so no vtable is emitted. Responder at this+0x6c and root at +0x80, as in retail.
#define V10(p) virtual void p##0(); virtual void p##1(); virtual void p##2(); virtual void p##3(); virtual void p##4(); \
   virtual void p##5(); virtual void p##6(); virtual void p##7(); virtual void p##8(); virtual void p##9();
struct Event_g;
struct Root_g { char _pad[0x268]; void *firstResponder; };
struct ArrayCtrl_g
{
   V10(a) V10(b) V10(c) V10(d) V10(e)
   virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); virtual void f4();
   virtual void f5(); virtual void f6(); virtual void f7(); virtual void f8();
   virtual void onKeyDown(const Event_g &event);   // slot 59 (0xec)
   char _pad[0x7c];    // vptr (4) + 0x7c = 0x80
   Root_g *root;       // +0x80
   void onKeyRepeat(const Event_g &event);
};

// 0x4e71fc
void ArrayCtrl_g::onKeyRepeat(const Event_g &event)
{
   if (root->firstResponder == (char *)this + 0x6c)
      onKeyDown(event);
}
