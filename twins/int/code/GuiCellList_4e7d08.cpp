// Reconstruction (partial file, twin integration). Retail 1.000 0x4e7d08-0x4e7d9e (2 functions, 152 B, no _DATA).
// Code from recon/twins/job03.cpp (twin job03: PaletteCtrl_g::write/read, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3). The parent calls (0x4e7718, 0x4e775c) are not in swapped files;
// their names here are guesses. Reduced layout, no vptr (no vtable is emitted).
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
// 2026-12-04 (placeholder names): the parent calls were the stand-ins BitmapBoxParent__write (0x4e7718) and PaletteCtrlParent__read (0x4e775c); they are
// SimGui::GuiCellList::write / read (guiCellList_w.cpp, swapped). A reduced declaration of the class (only these two members, no layout: called through a cast of this).
namespace SimGui { class GuiCellList { public: int write(StreamIO &sio, int version, int user); int read(StreamIO &sio, int version, int user); }; }

struct PaletteCtrlC_g
{
   char _pad0[0x2e0];
   char palTag[8];      // +0x2e0
   char _pad1[0x0c];    // +0x2e8
   char palName[0x51];  // +0x2f4
   int read(StreamIO &sio, int version, int user);
   int write(StreamIO &sio, int version, int user);
};

// 0x4e7d08
int PaletteCtrlC_g::write(StreamIO &sio, int version, int user)
{
   sio.write(8, palTag);
   sio.write(0x51, palName);
   return ((SimGui::GuiCellList *) this)->write(sio, version, user);
}

// 0x4e7d54
int PaletteCtrlC_g::read(StreamIO &sio, int version, int user)
{
   sio.read(8, palTag);
   sio.read(0x51, palName);
   return ((SimGui::GuiCellList *) this)->read(sio, version, user);
}
