// Reconstruction (partial file, twin integration). Retail 1.000 0x4be338-0x4be3f0 (2 functions, 184 B, no _DATA).
// Code from recon/twins/left1_left1_j04.cpp (twin left1 / job04: SoundSource_j04::inspectWrite, PaletteCtrl_j04::read,
// verified SAME-SHAPE by scripts/twin_verify.py). Class, member and file names are GUESSES (confidence 0.3).
// The base SimGui::BitmapCtrl members are declared with their real names (swapped file simGuiBitmapCtrl.cpp); the virtual
// overrides are written as non-virtual members of vptr-less structs so this object emits no vtable.
class Inspect
{
public:
   enum Type { Type0, Type1, Type2, Type3, Type4, Type5 };
   void _write(Type type, const long id, int size, const void *p);
   void writeRange(long id, int lo, int hi) { IntPair v; v.hi = hi; v.lo = lo; _write(Type3, id, 8, &v); }
   struct IntPair { int lo; int hi; };
};

struct StreamIO
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual void write(int size, const void *p);   // slot 6 (0x18)
   virtual void read(int size, void *p);          // slot 7 (0x1c)
   char _padS[0x8 - 4];
   int status;
   void read(int *p) { read(4, p); }
};

namespace SimGui {
struct BitmapCtrl
{
   char _pad0[0x1cc];
   void inspectWrite(Inspect *insp);
   int read(StreamIO &sio, int version, int user);
};
}

struct SoundSourceG : public SimGui::BitmapCtrl
{
   int soundId;    // +0x1cc
   int channel;    // +0x1d0
   void inspectWrite(Inspect *insp);
};

struct PaletteCtrlG : public SimGui::BitmapCtrl
{
   int palA;       // +0x1cc
   int palB;       // +0x1d0
   int read(StreamIO *sio, int version, int user);
};

// 0x4be338
void SoundSourceG::inspectWrite(Inspect *insp)
{
   SimGui::BitmapCtrl::inspectWrite(insp);
   insp->writeRange(0x62267, 0, soundId);
   insp->writeRange(0x62268, 0, channel);
}

// 0x4be3a0
int PaletteCtrlG::read(StreamIO *sio, int version, int user)
{
   sio->read(&palA);
   sio->read(&palB);
   return SimGui::BitmapCtrl::read(*sio, version, user);
}
