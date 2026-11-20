// Reconstruction (partial file p1: WORK_PACKAGES F1). Retail 1.000 0x50aab4-0x50abbc (4 functions, 264 B, no _DATA).
// First integration pilot of the twin matches (seventeenth session, 2026-11-20): copied from recon/twins/left1_left1_j01.cpp
// (twin jobs job01 + left1, verified SAME-SHAPE by scripts/twin_verify.py).
// File name "simGuiHudButton.cpp" is a GUESS (confidence 0.2): the functions sit in the class run SimGui::HudButton +
// SimGui::HudForceExitButton (0x50aab4-0x50ad04); no retail string names the file.
// Class and member names are GUESSES (confidence 0.5, from the class run name and the twin's Tribes source): in the 1999 file these
// are the virtual overrides HudButton::write/read/inspectRead/inspectWrite of SimpleText. They are written here as non-virtual
// members of minimal structs with the real base names, so this object emits no vtable (a partial file must not);
// the code is the same because the 1999 file calls the base explicitly (Parent::read etc.). Layout from retail: the bool at +0x2e0
// (read/write at 0x50aab4/0x50aaf8). Inspect tag 0x61a96 from retail.

// The base functions are declared here with their real names (they are in the swapped files simGuiSimpleText.cpp and
// inspect.cpp, which export them under those names; the relink resolves this file's calls by name there).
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
   enum Type { Type0, Type1, Type2, Type3, Type4, Type5 };   // 5 = bool (from the calls)
   void _write(Type type, const long id, int size, const void *p);
   void _read(Type type, const long id, int size, void *p);
   void read(long id, bool &v) { _read(Type5, id, 1, &v); }
};

namespace SimGui {
struct SimpleText
{
   char _pad0[0x2e0];
   int read(StreamIO &sio, int version, int user);     // real return type Persistent::Base::Error (not in the mangled name)
   int write(StreamIO &sio, int version, int user);
   void inspectRead(Inspect *insp);
   void inspectWrite(Inspect *insp);
};

struct HudButton : public SimpleText
{
   bool produce3DMouseEvents;   // +0x2e0 (name a guess)
   void write(StreamIO &sio, int version, int user);   // 0x50aab4
   int read(StreamIO &sio, int version, int user);     // 0x50aaf8
   void inspectRead(Inspect *insp);                    // 0x50ab58
   void inspectWrite(Inspect *insp);                   // 0x50ab84
};

// 0x50aab4
void HudButton::write(StreamIO &sio, int version, int user)
{
   unsigned char local_9 = produce3DMouseEvents;
   sio.write(1, &local_9);
   SimpleText::write(sio, version, user);
}

// 0x50aaf8
int HudButton::read(StreamIO &sio, int version, int user)
{
   bool *local_c = &produce3DMouseEvents;
   char local_d = 0;
   sio.read(1, &local_d);
   *local_c = local_d != 0;
   bool ok = sio.status == 0;
   return SimpleText::read(sio, version, user);
}

// 0x50ab58
void HudButton::inspectRead(Inspect *insp)
{
   SimpleText::inspectRead(insp);
   insp->read(0x61a96, produce3DMouseEvents);
}

// 0x50ab84
void HudButton::inspectWrite(Inspect *insp)
{
   SimpleText::inspectWrite(insp);
   unsigned char local_c = produce3DMouseEvents;
   insp->_write(Inspect::Type5, 0x61a96, 1, &local_c);
}
}  // namespace SimGui
