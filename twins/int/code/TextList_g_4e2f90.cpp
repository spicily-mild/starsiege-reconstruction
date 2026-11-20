// Reconstruction (partial file, twin integration). Retail 1.000 0x4e2f90-0x4e2fad (1 function, 30 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02: TextList::onKeyRepeat, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the list's key-repeat, which forwards the key to onKeyDown
// only when the list is the root's first responder. The virtual onKeyDown is slot 59 (0xec) of the vtable: the 59 slots
// before it are DECLARED only, never defined here, so no vtable is emitted and the call goes through the vtable as in retail.
// Responder at +0x6c and root at +0x80 of the control, as in retail. No out-of-line callees.
#define V10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); virtual void v##n##4(); \
               virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); virtual void v##n##8(); virtual void v##n##9();
struct Event_g;
struct Responder_g { int _r; };
struct Root_g { char _pad[0x268]; Responder_g *firstResponder; Responder_g *getFirstResponder() { return firstResponder; } };
struct Control_g
{
   V10(0) V10(1) V10(2) V10(3) V10(4)
   virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
   virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58();
   virtual void onKeyDown(const Event_g &event);
   char _pad[0x6c - 4];
   Responder_g responder;
   char _pad2[0x80 - 0x70];
   Root_g *root;
};
struct TextList_g : public Control_g
{
   void onKeyRepeat(const Event_g &event);
};

// 0x4e2f90
void TextList_g::onKeyRepeat(const Event_g &event)
{
   if (root->getFirstResponder() == &responder)
      onKeyDown(event);
}
