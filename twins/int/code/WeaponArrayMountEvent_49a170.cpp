// Reconstruction (partial file, twin integration). Retail 1.000 0x49a170-0x49a1af (1 function, 64 B, no _DATA).
// Code from recon/twins/job07.cpp (twin job07, verified SAME-SHAPE by scripts/twin_verify.py; 0x49a170 twin).
// Class, member and file names are GUESSES (confidence 0.3): WeaponArrayMountEvent::pack (a virtual in retail).
// The virtual pack is defined here as the non-virtual packG (no vptr, no base class), so no vtable is emitted.
// Layout: offset at +0x20 (the base SimEvent is 0x20 bytes here, as the twin has it).

struct SimManager_g;
struct PacketStream_g;

struct BitStream_g
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual int write(int size, const void *d);
   virtual int read(int size, void *d);
   int write(int v) { return write(sizeof(int), &v); }
   int write(float v) { return write(sizeof(float), &v); }
   int read(int *v) { return read(sizeof(int), v); }
   int read(float *v) { return read(sizeof(float), v); }
};

struct Point2F_g { float x; float y; };
struct WeaponArrayMountEvent_g
{
   char _pad0[0x20];
   Point2F_g offset;         // +0x20
   void packG(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
};

// 0x49a170
void WeaponArrayMountEvent_g::packG(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}
