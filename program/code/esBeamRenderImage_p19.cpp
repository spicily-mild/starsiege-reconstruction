// Reconstruction (UNSWAPPED first draft p19 of esBeamRenderImage.cpp, retail 1.000 0x4933c8-0x493a98: ESBeam::sub_4933c8, 1744 B; beam7, 2026-11-28; NOT iterated).
// File bounds: see esBeamRenderImage.cpp. Names GUESSES (0.2). Query 0x402 (ESBeam::processQuery slot): the render image query. What the Ghidra output shows:
// 1. refuses when f545 is set; calls setupNode when fec < 0.0 literal (0x493a94); the query's +0x40c holds a pointer to a record whose first word is an
//    object with vtable slot 0x30 (flags; bit 0 -> f528) and field +0x30 a palette (GFXPalette::GetNearestColor of the colour from three calls 0x6adc90 gives f518).
// 2. when the colour mode (f528) changed since the last call or f546 is clear: every node gets its flag/mode (+0xc4, +4 = f52c, +0x6c = f518); when f51c is set the node's
//    material (+0x74) is loaded (TS::Material::load 0x60b048) from the data's map-file name at +0xa5 (opaque) or +0xc5 (translucent), copied into the node +0x90 with the
//    string copy, texture flags 0x1000/0x2000 or-ed into node +0x80 with f520.
// 3. the reply count (+8) = (curNode + nodeCount - nextNode) % nodeCount + 1, the images (+0xc..) are the nodes from nextNode on; each is updated (BeamSwitch::update 0x491394),
//    and when not yet set (or the global debug flag 0x6ed60c) gets its two vectors: +0x40..+0x48 and +0x34..+0x3c = a cross product (m_asm_cross3 0x64d4e7) normalised
//    and scaled by (+0x2c + data->duration) * f500 + f504, or the previous node's vector copied.
// The draft below stops at 2 (the material/palette calls need the TS::Material::load and GFXPalette API; unknown record types are left as raw offsets of a LOCAL struct).
#define ESBEAM_CTOR_PART
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "esBeamRenderImage_p.h"

struct BeamImageQuery : public SimQuery     // the query 0x402 (GUESS 0.3: like SimImageQuery, a count at +8 and the image pointers from +0xc)
{
   int count;                          // +8
   ESBeamRenderImage *image[0x3f];     // +0xc..
   char pad[0x40c - 0x108];
   void *ctx;                          // +0x40c
};

bool ESBeam::sub_4933c8(SimQuery *qq)
{
   BeamImageQuery *q = (BeamImageQuery *)qq;
   if (f545)
      return false;
   if (fec < 0.0f)
      setupNode();
   int cn = nodeCount;
   q->count = (curNode + cn - nextNode) % cn + 1;
   ESBeamRenderImage **out = q->image;
   int prev = -1;
   for (int i = 0; i < q->count; i++)
   {
      int n = (nextNode + i) % nodeCount;
      ((BeamSwitch *)&nodes[n])->update();
      if (!nodes[n].b31)
      {
         nodes[n].b31 = true;
         Point3F c;
         c = nodes[n].vel;
         c.normalize();
         float s = (nodes[n].i2c + data->duration) * f500 + f504;
         nodes[n].v40 *= s;
      }
      if (!nodes[n].b30)
      {
         nodes[n].b30 = true;
         if (prev == -1 || !nodes[prev].b31)
         {
            Point3F c;
            c = nodes[n].vel;
            c.normalize();
            float s = nodes[n].i2c * f500 + f504;
            nodes[n].v34 *= s;
         }
         else
            nodes[n].v34 = nodes[prev].v40;
      }
      *out++ = &nodes[n];
      prev = n;
   }
   f546 = true;
   return true;
}
