// Reconstruction (partial file, twin integration). Retail 1.000 0x4e99d8-0x4e9a48 (2 functions, 112 B, no _DATA).
// Code from recon/twins/job06.cpp (twin job06, verified SAME-SHAPE by scripts/twin_verify.py; GuiCompList::read is the
// twin of 0x4e9a10, see job06 line 223).
// Class, member and file names are GUESSES (confidence 0.3): the component list stream write/read of a GUI container.
// Minimal declarations only; no virtual functions, no vtable.

class StreamIO {
public:
   virtual void v0();
   virtual void v1();
   virtual void v2();
   virtual void v3();
   virtual void v4();
   virtual void v5();
   virtual void write(int size, const void* p);
   virtual void read(int size, void* p);
};

// The base is SimGui::GuiCellList (write/read are 0x4e7718 / 0x4e775c, guiCellList.cpp; the stand-in name GuiContainer made the
// relink fail with UNRESOLVED-AFTER-SWAP, blockers.csv 0x4e7718). Size 0x2f4 in retail; the stand-in keeps only what these two need.
namespace SimGui {
class GuiCellList {
public:
   int read(StreamIO& sio, int version, int user);
   int write(StreamIO& sio, int version, int user);
   char _pad[0x2e0];
};
}

class GuiCompList : public SimGui::GuiCellList {
public:
   int read(StreamIO& sio, int version, int user);
   int write(StreamIO& sio, int version, int user);
   int bmaTag[2];
};

// 0x4e99d8
int GuiCompList::write(StreamIO& sio, int version, int user)
{
   sio.write(sizeof(bmaTag), &bmaTag);
   return SimGui::GuiCellList::write(sio, version, user);
}

// 0x4e9a10
int GuiCompList::read(StreamIO& sio, int version, int user)
{
   sio.read(sizeof(bmaTag), &bmaTag);
   return SimGui::GuiCellList::read(sio, version, user);
}
