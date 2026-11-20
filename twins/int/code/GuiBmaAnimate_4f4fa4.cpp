// Reconstruction (partial file, twin integration). Retail 1.000 0x4f4fa4-0x4f50a4 (1 function, 256 B, no _DATA).
// Code from recon/twins/left1_left1_j01.cpp (twin job left1 / job01, AnimateBMA_g::read, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The base read is SimGui::SimpleText::read (real name, swapped file
// simGuiSimpleText.cpp); the object layout is reduced to padding plus the members read touches (no vptr, so no vtable is emitted).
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
   void read(float *p) { read(4, p); }
};

namespace SimGui {
struct SimpleText
{
   char _pad0[0x2e0];
   int read(StreamIO &sio, int version, int user);
};

struct AnimateBMAG : public SimpleText
{
   char _padA[0x2ec - 0x2e0];
   int bmaTag;              // +0x2ec
   float timePerFrame;      // +0x2f0
   int sleepBetweenLoop;    // +0x2f4
   unsigned char animating; // +0x2f8
   bool looping;            // +0x2f9
   int read(StreamIO &sio, int version, int user);
};

// 0x4f4fa4
int AnimateBMAG::read(StreamIO &sio, int version, int user)
{
   int dummy;
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   sio.read(4, &dummy);
   looping = !dummy;
   sio.read(&sleepBetweenLoop);
   sio.read(&timePerFrame);
   sio.read(&bmaTag);
   return SimpleText::read(sio, version, user);
}
}  // namespace SimGui
