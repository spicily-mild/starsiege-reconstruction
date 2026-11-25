// Reconstruction (partial file, twin integration). Retail 1.000 0x50c780-0x50c7d9 (1 function, 89 B, no _DATA).
// Code from recon/twins/left1_left1_j04.cpp (twin left1 / job04: ActiveCtrl_j04::write, the left1 twin of 0x50c780,
// verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The callee is real: SimGui::ActiveCtrl::write(StreamIO&,int,int)
// (swapped simGuiActiveCtrl.cpp, 0x5bcfc8), declared minimally with its real name.
// The StreamIO virtuals are declared for the calls only (no definition, so no vtable is emitted here).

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
};

namespace SimGui {
class ActiveCtrl
{
public:
   int write(StreamIO &sio, int version, int user);   // real member, swapped simGuiActiveCtrl.cpp
};
}

namespace SimGui {
// was ActiveCtrl_g (twin stand-in): retail 0x50c780 is HudBaseCtrl's write, slot 1 of vtable 0x6dd4bc; HudMtrCtrl::write
// (0x5145a4) calls it as HudBaseCtrl::write (W-019, 2026-11-25). Members as the twin had them (+0x1c8 bool, +0x1e4 int).
struct HudBaseCtrl
{
   char _pad0[0x1c8];
   unsigned char active;
   char _pad1[0x1e4 - 0x1c9];
   int message;
   int write(StreamIO &sio, int version, int user);
};
}

// 0x50c780
int SimGui::HudBaseCtrl::write(StreamIO &sio, int version, int user)
{
   int v = message;
   sio.write(4, &v);
   unsigned char b = active;
   sio.write(1, &b);
   return reinterpret_cast<SimGui::ActiveCtrl *>(this)->write(sio, version, user);
}
