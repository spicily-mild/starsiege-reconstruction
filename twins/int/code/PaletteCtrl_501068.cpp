// Reconstruction (partial file, twin integration). Retail 1.000 0x501068-0x5010b8 (1 function, 78 B, no _DATA).
// Code from recon/twins/left1_left1_j05.cpp (twin left1 / job05: PaletteCtrlTag_g::read, the left1 twin of 0x501068,
// verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The parent call is real: SimGui::ActiveCtrl::read(StreamIO&,int,int)
// (swapped simGuiActiveCtrl.cpp, 0x5bd024), called directly from the retail code and declared minimally with its real name.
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
class ActiveCtrl
{
public:
   int read(StreamIO &sio, int version, int user);   // real member, swapped simGuiActiveCtrl.cpp
};
}

struct PaletteCtrlTag_g
{
   char _vptr[4];
   char _pad0[0x1bc - 4];
   int palTag;
   char _pad2[0x1d8 - 0x1c0];
   int palTagB;
   int read(StreamIO *sio, int version, int user);
};

// 0x501068
int PaletteCtrlTag_g::read(StreamIO *sio, int version, int user)
{
   sio->read(&palTag);
   sio->read(&palTagB);
   return reinterpret_cast<SimGui::ActiveCtrl *>(this)->read(*sio, version, user);
}
