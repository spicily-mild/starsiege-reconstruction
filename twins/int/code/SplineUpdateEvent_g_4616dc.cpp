// Reconstruction (partial file, twin integration). Retail 1.000 0x4616dc-0x461748 (2 functions, 105 B, no _DATA).
// Code from recon/twins/job07.cpp (twin job07, verified SAME-SHAPE by scripts/twin_verify.py; unpack is the twin of 0x461714).
// Class, member and file names are GUESSES (confidence 0.3): a spline update sim event packed/unpacked through its base.
// The base is the real SimEvent (swapped file recon/sim/code/simBase.cpp: SimEvent::pack/unpack at 0x57eb9c/0x57ec20,
// called directly from retail 0x4616dc), so its names and the BitStream/Net::PacketStream argument types are the real ones.
// No virtual function is declared here (a virtual would make this object emit a vtable): the retail calls are direct,
// and the vptr is a 4-byte pad so that type sits at +4 as in the base.

struct SimManager;
namespace Net { struct PacketStream; }
struct BitStream;   // real name; only used by pointer here

struct BitStream_g   // the layout of BitStream as this code uses it (write slot 6 at 0x18)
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
   int read(int *v) { return read(sizeof(int), v); }
};

struct SimEvent
{
   char _vptr[4];
   int type;                 // +4
   char _pad[0x18];
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
};

struct SplineUpdateEvent_g : SimEvent
{
   int field20;              // +0x20
   void pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
   void unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs);
};

// 0x4616dc
void SplineUpdateEvent_g::pack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::pack(manager, ps, bs);
   reinterpret_cast<BitStream_g *>(bs)->write(field20);
}

// 0x461714
void SplineUpdateEvent_g::unpack(SimManager *manager, Net::PacketStream *ps, BitStream *bs)
{
   SimEvent::unpack(manager, ps, bs);
   reinterpret_cast<BitStream_g *>(bs)->read(&field20);
}
