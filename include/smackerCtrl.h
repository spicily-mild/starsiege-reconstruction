// Reconstruction (retail 1.000), Starsiege-only: SimGui::SmackerCtrl, a control that plays a Smacker video (RAD Game Tools smackW32.dll,
// loaded at run time) in a GUI. Private header of recon/program/code/fearGuiSmacker*.cpp (nothing else includes it yet; SimGui::GuiHeadAnimate,
// RTTI 824 B, derives from it and comes in a later run). Class name from the retail RTTI (verified). Tribes HAS this class (tribes/program/code/fearGuiSmacker.cpp,
// FearGui::SmackerCtrl; its header fearGuiSmacker.h is not in the tree): member and function names are the Tribes ones (they agree with the
// retail code shapes), the layout is from retail evidence. The tags IDITG_SMACK_TAG ... IDITG_MOVIE_DONE_TAG of Itag.Strings.cs name the persistent fields.
//
// RTTI (verified): SimGui::SmackerCtrl 780 B (0x30c), base SimGui::ActiveCtrl@0 (size 0x1bc), vtable 0x6d76fc (62 slots), Responder vtable
// 0x6d77fc at +0x6c (ten 8-byte "add eax,-0x6c" thunks 0x4e24bc..0x4e2504 follow the code). Layout (constructor 0x4e1624, onRender 0x4e1f14,
// inspectRead/Write 0x4e2024/0x4e2154, read/write 0x4e2390/0x4e22bc, the update function 0x4e18e0):
//   +0x1bc GFXBitmap *bmp         the 8 bit frame buffer the video is decoded into (created per file with the Smack width x height)
//   +0x1c0 ChunkedBitmap cBmp     (0x28 B; ChunkedBitmap::ChunkedBitmap 0x5cde38 in the ctor) the frame split in 256 pixel chunks for drawing
//   +0x1e8 BYTE remap[256]        the colour translation table handed to SmackColorTrans (palStart .. palStart+palColors-1 = identity + palStart)
//   +0x2e8 Smack *smk             the open video (0 = none)
//   +0x2ec Int32 smkTag           persistent: IDITG_SMACK_TAG "Smacker Tag" (a string tag IDSMK_*, the file name)
//   +0x2f0 bool loop              persistent: IDITG_LOOP "Loop"
//   +0x2f4 Int32 movieDoneTag     persistent (version >= 1): IDITG_MOVIE_DONE_TAG "Movie Done Tag" (a tag; the message sent when the video ended)
//   +0x2f8 bool preload           persistent: IDITG_PRELOAD "Preload"
//   +0x2f9 bool stretch           persistent: IDITG_STRETCH "Stretch to Fit" (draw at the control's extent, else at the video size)
//   +0x2fc Int32 palStart         persistent: IDITG_PALSTART "Place at pal index"
//   +0x300 Int32 palColors        persistent: IDITG_PALCOLORS "Colors used" (ctor 0x100; palStart + palColors is limited to 0x100)
//   +0x304 bool paused            ctor 0; onPreRender asks for repaints only while not paused and not finished (GUESS 0.3: nothing in this file sets it)
//   +0x305 bool finished          the video ended / is closed (0 after a successful open)
//   +0x308 float volume           ctor 0 (the update function scales it by 0.6, or by 0.9 and adds 0.1 when the global 0x75796c is set, then
//                                 passes 32768 * volume to SmackVolumePan; GUESS 0.3)
// = 0x30c.
//
// The Smack structure below is the public smack.h one (SmackerCtrl only reads Width +4, Height +8, Frames +0xc, SmackerType +0x14, NewPalette
// +0x68, Palette +0x6c, FrameNum +0x374).
// Checked 2026-11-23 field for field against RAD's own SMACK.H version 3.2f (the game loads smackW32.dll 3.2g): pick of the archive for R-049,
// from the Jagged Alliance 2 source release, sha256 8a66d7ed...1c73f4 (data/inbox_picks/from_archive/r049/ja2source/SMACK.H). Names and order
// are RAD's; the fields after FrameNum are added from it (the game does not read them; the struct is only reached through a pointer).
#ifndef _SMACKERCTRL_H_
#define _SMACKERCTRL_H_

#include <windows.h>
#include <g_surfac.h>
#include <g_bitmap.h>
#include "simGuiActiveCtrl.h"
#include "chunkedBitmap.h"

struct Smack
{
   DWORD Version;           // +0x00
   DWORD Width;             // +0x04
   DWORD Height;            // +0x08
   DWORD Frames;            // +0x0c
   DWORD MSPerFrame;        // +0x10
   DWORD SmackerType;       // +0x14 (SMACK.H: "bit 0 set=ring frame")
   DWORD LargestInTrack[7]; // +0x18
   DWORD tablesize;         // +0x34
   DWORD codesize;          // +0x38
   DWORD absize;            // +0x3c
   DWORD detailsize;        // +0x40
   DWORD typesize;          // +0x44
   DWORD TrackType[7];      // +0x48
   DWORD extra;             // +0x64
   DWORD NewPalette;        // +0x68
   BYTE  Palette[772];      // +0x6c
   DWORD PalType;           // +0x370
   DWORD FrameNum;          // +0x374
   DWORD FrameSize;         // +0x378  from here on: SMACK.H 3.2f, not read by the game
   DWORD SndSize;           // +0x37c
   long  LastRectx;         // +0x380
   long  LastRecty;         // +0x384
   long  LastRectw;         // +0x388
   long  LastRecth;         // +0x38c
   DWORD OpenFlags;         // +0x390
   DWORD LeftOfs;           // +0x394
   DWORD TopOfs;            // +0x398
   DWORD LargestFrameSize;  // +0x39c
   DWORD Highest1SecRate;   // +0x3a0
   DWORD Highest1SecFrame;  // +0x3a4
   DWORD ReadError;         // +0x3a8
   DWORD addr32;            // +0x3ac
};

namespace SimGui
{

class SmackerCtrl : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   // the smackW32.dll entry points (retail: stdcall, 0x6d75b0..0x6d75e0; the Tribes header has them as static members)
   typedef Smack *(__stdcall *FN_SmackOpen)(const char *name, DWORD flags, DWORD extrabuf);
   typedef void (__stdcall *FN_SmackClose)(Smack *smk);
   typedef void (__stdcall *FN_SmackDoFrame)(Smack *smk);
   typedef void (__stdcall *FN_SmackNextFrame)(Smack *smk);
   typedef void (__stdcall *FN_SmackToBuffer)(Smack *smk, DWORD left, DWORD top, DWORD pitch, DWORD destheight, void *buf, DWORD flags);
   typedef DWORD (__stdcall *FN_SmackSoundOnOff)(Smack *smk, DWORD on);
   typedef DWORD (__stdcall *FN_SmackWait)(Smack *smk);
   typedef DWORD (__stdcall *FN_SmackUseMMX)(DWORD flag);
   typedef void (__stdcall *FN_SmackColorTrans)(Smack *smk, void *trans);
   typedef BOOL (__stdcall *FN_SmackSoundUseDirectSound)(void *dds);
   typedef void (__stdcall *FN_SmackVolumePan)(Smack *smk, DWORD trackflags, DWORD volume, DWORD pan);
   typedef void (__stdcall *FN_SmackGoto)(Smack *smk, DWORD frame);
   typedef DWORD (__stdcall *FN_SmackSimulate)(DWORD sim);

   static HMODULE hSmacker;                 // 0x6d75a8
   static int smackerInstanceCount;         // 0x6d75ac
   static FN_SmackOpen SmackOpen;           // 0x6d75b0
   static FN_SmackClose SmackClose;         // 0x6d75b4
   static FN_SmackDoFrame SmackDoFrame;     // 0x6d75b8
   static FN_SmackNextFrame SmackNextFrame; // 0x6d75bc
   static FN_SmackToBuffer SmackToBuffer;   // 0x6d75c0
   static FN_SmackSoundOnOff SmackSoundOnOff;   // 0x6d75c4
   static FN_SmackWait SmackWait;           // 0x6d75c8
   static FN_SmackUseMMX SmackUseMMX;       // 0x6d75cc
   static FN_SmackColorTrans SmackColorTrans;   // 0x6d75d0
   static FN_SmackSoundUseDirectSound SmackSoundUseDirectSound;   // 0x6d75d4
   static FN_SmackVolumePan SmackVolumePan; // 0x6d75d8
   static FN_SmackGoto SmackGoto;           // 0x6d75dc
   static FN_SmackSimulate SmackSimulate;   // 0x6d75e0
   static int smackerCtrlVersion;           // 0x6d75e4 (1)

   GFXBitmap *bmp;                  // +0x1bc
   ChunkedBitmap cBmp;              // +0x1c0
   BYTE remap[256];                 // +0x1e8
   Smack *smk;                      // +0x2e8
   Int32 smkTag;                    // +0x2ec
   bool loop;                       // +0x2f0
   Int32 movieDoneTag;              // +0x2f4
   bool preload;                    // +0x2f8
   bool stretch;                    // +0x2f9
   Int32 palStart;                  // +0x2fc
   Int32 palColors;                 // +0x300
   bool paused;                     // +0x304
   bool finished;                   // +0x305
   float volume;                    // +0x308

   SmackerCtrl();                   // 0x4e1624
   virtual ~SmackerCtrl();          // slot 7 (0x4cd9dc, another file)
   void openSmacker();              // 0x4e16a0
   void closeSmacker();             // 0x4e18b0
   void update(GFXSurface *sfc);    // 0x4e18e0
   void open(int tag);              // 0x4e1b58
   void open(const char *name);     // 0x4e1b70
   void close();                    // 0x4e1d70
   void translate();                // 0x4e1da4
   virtual bool onAdd();            // slot 13, 0x4e1e08
   virtual void onRemove();         // slot 14, 0x4e1e34
   virtual void onPreRender();      // slot 43, 0x4e1ed8
   virtual void onClose();          // slot 45, 0x4e1f0c
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4e1f14
   virtual bool processEvent(const SimEvent *event);   // slot 8, 0x4e1fe4
   bool onSimMessageEvent(const SimMessageEvent *event);   // 0x4e1ffc
   void inspectRead(Inspect *insp);    // slot 11, 0x4e2024
   void inspectWrite(Inspect *insp);   // slot 12, 0x4e2154
   DECLARE_PERSISTENT(SmackerCtrl);    // getClass slot 5 (0x4c59dc, another file)
   Persistent::Base::Error write(StreamIO &sio, int, int);   // slot 1, 0x4e22bc
   Persistent::Base::Error read(StreamIO &sio, int, int);    // slot 0, 0x4e2390
   int version() { return smackerCtrlVersion; }   // slot 2, 0x4e24bc (inline virtual, emitted after read)
};

};

#endif //_SMACKERCTRL_H_
