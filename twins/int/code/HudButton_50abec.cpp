// Reconstruction (partial file, twin integration). Retail 1.000 0x50abec-0x50acf4 (4 functions, 264 B, no _DATA).
// Code from recon/twins/left1_left1_j01.cpp (twin job left1 / job01, HudForceExitButton_g, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). HudButton members are declared as in simGuiHudButton_p1.cpp
// (real names: that swapped file defines them); HudForceExitButton (+0x2e4 bool) calls them explicitly (Parent::x).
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
};

class Inspect
{
public:
   enum Type { Type0, Type1, Type2, Type3, Type4, Type5 };
   void _write(Type type, const long id, int size, const void *p);
   void _read(Type type, const long id, int size, void *p);
   void read(long id, bool &v) { _read(Type5, id, 1, &v); }
};

namespace SimGui {
struct HudButton
{
   char _pad0[0x2e0];
   bool produce3DMouseEvents;
   void write(StreamIO &sio, int version, int user);
   int read(StreamIO &sio, int version, int user);
   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);
};

struct HudForceExitButton
{
   char _pad0[0x2e4];
   bool produce3DMouseEvents;   // +0x2e4
   int read(StreamIO &sio, int version, int user);     // 0x50ac94
   void write(StreamIO &sio, int version, int user);   // 0x50ac50
   void inspectWrite(Inspect *insp);                   // 0x50ac18
   void inspectRead(Inspect *insp);                    // 0x50abec
};

// 0x50abec
void HudForceExitButton::inspectRead(Inspect *insp)
{
   ((HudButton *)this)->inspectRead(insp);
   insp->read(0x61a96, produce3DMouseEvents);
}

// 0x50ac18
void HudForceExitButton::inspectWrite(Inspect *insp)
{
   ((HudButton *)this)->inspectWrite(insp);
   unsigned char local_c = produce3DMouseEvents;
   insp->_write(Inspect::Type5, 0x61a96, 1, &local_c);
}

// 0x50ac50
void HudForceExitButton::write(StreamIO &sio, int version, int user)
{
   unsigned char local_9 = produce3DMouseEvents;
   sio.write(1, &local_9);
   ((HudButton *)this)->write(sio, version, user);
}

// 0x50ac94
int HudForceExitButton::read(StreamIO &sio, int version, int user)
{
   bool *local_c = &produce3DMouseEvents;
   char local_d = 0;
   sio.read(1, &local_d);
   *local_c = local_d != 0;
   bool ok = sio.status == 0;
   return ((HudButton *)this)->read(sio, version, user);
}
}  // namespace SimGui
