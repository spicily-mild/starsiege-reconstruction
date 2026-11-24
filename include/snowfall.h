// Reconstruction (private header of snowfall.cpp; nothing else includes it). Not a 1999 header: the 1999 snowfall.h is lost (the fork header in
// data/tribes_forks is a later re-creation: names informed, layout and values guessed; see fork_names.py Snowfall). Layout from retail 1.000.
//
// Snowfall (retail RTTI 232 B = 0xe8, base SimNetObject (0x68 B), NOT SimContainer as the fork header says). Own members from the constructor
// 0x54b3b4, init 0x54b440, setIntensity 0x54b490, setWind 0x54b4c8, read/write 0x54c2d8/0x54c3ac:
//   0x68  Image image        104 B (RTTI Snowfall::Image, base SimRenderImage), vtable 0x6e7030
//   0xd0  float intensity    0..1; setIntensity() scales Snow.MaxFlakes by it
//   0xd4  Point3F wind       copy of Snow.Wind (init, setWind, inspectWrite)
//   0xe0  float intensityLimit  100.0 from the constructor, never read again (name from the fork header)
//   0xe4  bool  suspendRendering  set to 1 by the constructor, written by the inspector, read/write and unpackUpdate
// Retail has no member `rain`, no sound, no atenuation/atenGoal and no setNearDist: this is the older (1999) form of the Tribes class; the
// rain flag is the global Snow.rain (0x74b81c) only.
// Snowfall::Image (104 B = 0x68, base SimRenderImage 0x14 B (+0x0c itype 0x100, +0x10 sortValue -1.0 from its constructor)):
//   0x14 SimManager *manager   0x18 GFXBitmap *bitmap   0x1c ImageType imageType   0x20 Point3F point[6] (the Tribes class has 4; ctor 0x54b3b4
//   builds an array of 6 with the Point3F constructor 0x418c7c; snow draws 6 points)
// Net mask bits (retail setMaskBits calls): 1 intensity, 2 wind, 4 rendering.
#ifndef _SNOWFALL_H_
#define _SNOWFALL_H_
#include <simBase.h>
#include <simEvDcl.h>
#include <netPacketStream.h>
#include <netGhostManager.h>
#include <simRenderGrp.h>
#include <simContainer.h>
#include <g_bitmap.h>
#include <g_surfac.h>
#include <g_pal.h>
#include <d_caps.h>
#include <ts.h>
#include <console.h>
#include "bitstream.h"
#include "streamio.h"
#include "persist.h"
#include "inspect.h"

class Snowfall : public SimNetObject
{
public:
   typedef SimNetObject Parent;
   DECLARE_PERSISTENT(Snowfall);

   struct Image : public SimRenderImage
   {
      SimManager *manager;           // +0x14
      GFXBitmap *bitmap;             // +0x18
      ImageType imageType;           // +0x1c
      Point3F point[6];              // +0x20
      void init();
      void render(TSRenderContext &rc);
      void renderRain(TSRenderContext &rc);
      void renderSnow(TSRenderContext &rc);
   } image;                          // +0x68
   float intensity;                  // +0xd0
   Point3F wind;                     // +0xd4
   float intensityLimit;             // +0xe0
   bool suspendRendering;            // +0xe4

   enum { updateIntensity = 1 << 0, updateWind = 1 << 1, updateRendering = 1 << 2 };

   Snowfall();
   void init();
   void setIntensity(float value);
   void setWind(const Point3F &direction);
   void setRendering(bool v);
   void setImageType(SimRenderImage::ImageType type);
   void resetColor();
   bool onAdd();
   bool processQuery(SimQuery *query);
   void inspectWrite(Inspect *inspector);
   void inspectRead(Inspect *inspector);
   bool processArguments(int argc, const char **argv);
   Persistent::Base::Error read(StreamIO &s, int a, int b);
   Persistent::Base::Error write(StreamIO &s, int a, int b);
   DWORD packUpdate(Net::GhostManager *, DWORD mask, BitStream *stream);
   void unpackUpdate(Net::GhostManager *, BitStream *stream);
};
#endif
