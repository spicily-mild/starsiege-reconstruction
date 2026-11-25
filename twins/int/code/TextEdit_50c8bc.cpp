// Reconstruction (partial file, twin integration). Retail 1.000 0x50c8bc-0x50c920 (1 function, 97 B, no _DATA).
// Code from recon/twins/left1_left1_j04.cpp (twin left1 / job04: TextEdit_j04::inspectWrite, the left1 twin of 0x50c8bc,
// verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The callees are real: SimGui::ActiveCtrl::inspectWrite
// (swapped simGuiActiveCtrl.cpp, 0x5bce98) and Inspect::_write (swapped inspect.cpp, 0x591e98), declared minimally.
// Minimal declarations only; no virtual functions, no vtable.

class Inspect
{
public:
   enum Type { Type0, Type1, Type2, Type3, Type4, Type5 };   // 3 = range, 5 = bool (from the calls)
   void _write(Type type, const long id, int size, const void *p);
   void writeRange(long id, int lo, int hi);
   void writeBool(long id, unsigned char b);
};

struct IntPair_g { int lo; int hi; };

inline void Inspect::writeRange(long id, int lo, int hi)
{
   IntPair_g v;
   v.hi = hi;
   v.lo = lo;
   _write(Type3, id, 8, &v);
}

inline void Inspect::writeBool(long id, unsigned char b)
{
   unsigned char c = b;
   _write(Type5, id, 1, &c);
}

namespace SimGui {
class ActiveCtrl
{
public:
   void inspectWrite(Inspect *insp);   // real member, swapped simGuiActiveCtrl.cpp
};
}

namespace SimGui {
// was TextEdit_g (twin stand-in): retail 0x50c8bc is HudBaseCtrl's inspectWrite, slot 12 of vtable 0x6dd4bc; HudMtrCtrl::inspectWrite
// (0x514480) calls it as HudBaseCtrl::inspectWrite (W-019, 2026-11-25). Member names as the twin had them (guesses 0.2).
struct HudBaseCtrl
{
   char _pad0[0x1c8];
   unsigned char mbNumbersOnly;
   char _pad1[0x1e4 - 0x1c9];
   int maxStrLen;
   void inspectWrite(Inspect *insp);
};
}

// 0x50c8bc
void SimGui::HudBaseCtrl::inspectWrite(Inspect *insp)
{
   reinterpret_cast<SimGui::ActiveCtrl *>(this)->inspectWrite(insp);
   insp->writeRange(0x61aae, 0, maxStrLen);
   insp->writeBool(0x61aaf, mbNumbersOnly);
}
