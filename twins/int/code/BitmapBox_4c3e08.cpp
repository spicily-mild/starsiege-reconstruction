// Reconstruction (partial file, twin integration). Retail 1.000 0x4c3e08-0x4c3e3e (1 function, 55 B, no _DATA).
// Code from recon/twins/job08.cpp (twin job08, BitmapBox::write, verified SAME-SHAPE by scripts/twin_verify.py; 0x4c3e08 twin).
// Class, member and file names are GUESSES (confidence 0.3). The parent call is the real SimGui::TextEdit::write(StreamIO&,int,int)
// (swapped simGuiTextEdit.cpp, 0x5bfe8c), declared minimally with its real name. StreamIO is the real global class.
// The write through the sio pointer is virtual slot 6 (0x18): slots 0-5 are declared first so the slot number is right.
// Field offset: bmaTag +0x45c.

typedef int Int32;
typedef int Bool;

class StreamIO
{
public:
   virtual void v0();
   virtual void v1();
   virtual void v2();
   virtual void v3();
   virtual void v4();
   virtual void v5();
   virtual Bool write(int size, const void *d);   // slot 6 (0x18)
   virtual Bool read(int size, void *d);          // slot 7 (0x1c)
};

namespace SimGui {
class TextEdit
{
public:
   int write(StreamIO &sio, int version, int user);   // real member, swapped simGuiTextEdit.cpp
};
}

struct BitmapBox_g
{
   char _pad0[0x45c];
   char bmaTag;             // +0x45c
   int write(StreamIO &sio, int version, int user);
};

// 0x4c3e08
int BitmapBox_g::write(StreamIO &sio, int version, int user)
{
   sio.write(1, &bmaTag);
   return reinterpret_cast<SimGui::TextEdit *>(this)->write(sio, version, user);
}
