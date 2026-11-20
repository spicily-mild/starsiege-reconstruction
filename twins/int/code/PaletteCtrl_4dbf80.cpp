// Reconstruction (partial file, twin integration). Retail 1.000 0x4dbf80-0x4dbfd0 (1 function, 78 B, no _DATA).
// Code from recon/twins/left2.cpp (twin left2: PaletteCtrl::read, the left2 twin of 0x4dbf80, verified SAME-SHAPE by
// scripts/twin_verify.py; the job08 form differs).
// Class, member and file names are GUESSES (confidence 0.3). The parent call is real: SimGui::SimpleText::read(StreamIO&,int,int)
// (swapped simGuiSimpleText.cpp, 0x5c102c), declared minimally with its real name.
// The StreamIO virtuals are declared for the calls only (no definition, so no vtable is emitted here).

struct StreamIO
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual void slot6();
   virtual void read(int size, void *p);   // slot 7 (0x1c)
   void read(int *p) { read(4, p); }
};

namespace SimGui {
class SimpleText
{
public:
   int read(StreamIO &sio, int version, int user);   // real member, swapped simGuiSimpleText.cpp
};
}

struct PaletteCtrl_g
{
   char _pad[0x2e0];
   int palA;
   int palB;
   int read(StreamIO *sio, int version, int user);
};

// 0x4dbf80
int PaletteCtrl_g::read(StreamIO *sio, int version, int user)
{
   sio->read(&palA);
   sio->read(&palB);
   return reinterpret_cast<SimGui::SimpleText *>(this)->read(*sio, version, user);
}
