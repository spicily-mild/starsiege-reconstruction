// Reconstruction (partial file, twin integration). Retail 1.000 0x501ca0-0x501cf0 (1 function, 78 B, no _DATA).
// Code from recon/twins/left1_left1_j04.cpp (twin left1 / job04: GuiScanxEntry_j04::read, the left1 twin of 0x501ca0,
// verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The parent call is real: SimGui::ActiveCtrl::read(StreamIO&,int,int)
// (swapped simGuiActiveCtrl.cpp, 0x5bd024), declared minimally with its real name.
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

struct GuiScanxEntry_g
{
   char _vptr[4];
   char _pad0[0x1bc - 4];
   int fieldA;
   char _pad1[0x1dc - 0x1c0];
   int fieldB;
   int read(StreamIO &sio, int version, int user);
};

// 0x501ca0
int GuiScanxEntry_g::read(StreamIO &sio, int version, int user)
{
   sio.read(&fieldA);
   sio.read(&fieldB);
   return reinterpret_cast<SimGui::ActiveCtrl *>(this)->read(sio, version, user);
}
