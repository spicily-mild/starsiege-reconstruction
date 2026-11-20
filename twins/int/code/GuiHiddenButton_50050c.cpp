// Reconstruction (partial file, twin integration). Retail 1.000 0x50050c-0x50056d (2 functions, 97 B, no _DATA).
// Code from recon/twins/job07.cpp (twin job07, HiddenButtonG_g::inspectRead/inspectWrite, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3).
// Callees (in swapped files inspect.cpp and simGuiActiveCtrl.cpp) are declared with their real names; the virtuals are
// written as non-virtual members so that this object emits no vtable.
class Inspect
{
public:
   enum Type { Type0, Type1, Type2, Type3, Type4, Type5 };
   void _write(Type type, const long id, int size, const void *p);
   void _read(Type type, const long id, int size, void *p);
};

namespace SimGui {
struct ActiveCtrl
{
   char _pad0[0x1bc];
   void inspectWrite(Inspect *insp);
   void inspectRead(Inspect *insp);
};

struct HiddenButtonG : public ActiveCtrl
{
   bool produce3DMouseEvents;   // +0x1bc (name a guess)
   void inspectRead(Inspect *insp);    // 0x50050c
   void inspectWrite(Inspect *insp);   // 0x500538
};

// 0x50050c
void HiddenButtonG::inspectRead(Inspect *insp)
{
   ActiveCtrl::inspectRead(insp);
   void *val = &produce3DMouseEvents;
   insp->_read(Inspect::Type5, 0x62251, 1, val);
}

// 0x500538
void HiddenButtonG::inspectWrite(Inspect *insp)
{
   ActiveCtrl::inspectWrite(insp);
   bool tmp = produce3DMouseEvents;
   insp->_write(Inspect::Type5, 0x62251, 1, &tmp);
}
}
