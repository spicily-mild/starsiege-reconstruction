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
#include <g_surfac.h>
#include <g_pal.h>
#include <ts.h>
#include <simResource.h>
#include <simRenderGrp.h>
#include <m_dot.h>
#include <string.h>
#include "esBeamRenderImage_p.h"


bool ESBeam::sub_4933c8(SimRenderQueryImage *q)
{
   if (f545)
      return false;
   if (fec < 0.0f)
      setupNode();
   TSRenderContext *rc = q->renderContext;
   GFXSurface *srf = rc->getSurface();
   f528 = (srf->getCaps() & 1) != 0;
   if (!f546 || nodes[curNode].bc4 != nodes[curNode].bc5)
   {
      if (f528)
         f52c = 1;
      else
         f52c = 0;
      if (!f51c)
      {
         GFXPalette *pal = srf->getPalette();
         f518 = pal->GetNearestColor((int)data->fe8, (int)data->fec, (int)data->ff0);
      }
      for (int i = 0; i < nodeCount; i++)
      {
         if (f51c)
         {
            if (f528)
            {
               nodes[i].mat.fParams.fFlags = f520 | 0x2000;
               strcpy(nodes[i].mat.fParams.fMapFile, data->map2);
            }
            else
            {
               nodes[i].mat.fParams.fFlags = f520 | 0x1000;
               strcpy(nodes[i].mat.fParams.fMapFile, data->map1);
            }
            nodes[i].mat.load(*SimResource::get(manager), true);
         }
         nodes[i].bc4 = f528;
         nodes[i].itype = (SimRenderImage::ImageType)f52c;
         nodes[i].fill6c = f518;
      }
   }
   int prev = -1;
   q->count = (curNode + nodeCount - nextNode) % nodeCount + 1;
   for (int k = 0; k < q->count; k++)
   {
      int n = (nextNode + k) % nodeCount;
      ((BeamSwitch *)&nodes[n])->update(rc->getCamera());
      if (!nodes[n].b31 || SimGame::isPlayback)
      {
         nodes[n].b31 = true;
         if (data->f7b)
         {
            Point3F t = rc->getCamera()->getTCW().p;
            t -= nodes[n].prev;
            m_cross(t, nodes[n].vel, &nodes[n].v40);
         }
         else
            m_cross(pac, nodes[n].vel, &nodes[n].v40);
         nodes[n].v40.normalizef();
         float s = (nodes[n].i2c + data->duration) * f500 + f504;
         nodes[n].v40 *= s;
      }
      if (!nodes[n].b30 || SimGame::isPlayback)
      {
         nodes[n].b30 = true;
         if (prev != -1 && nodes[prev].b31)
            nodes[n].v34 = nodes[prev].v40;
         else
         {
            if (data->f7b)
            {
               Point3F t = rc->getCamera()->getTCW().p;
               t -= nodes[n].prev;
               m_cross(t, nodes[n].vel, &nodes[n].v34);
            }
            else
               m_cross(pac, nodes[n].vel, &nodes[n].v34);
            nodes[n].v34.normalizef();
            float s = nodes[n].i2c * f500 + f504;
            nodes[n].v34 *= s;
         }
      }
      q->image[k] = &nodes[n];
      prev = n;
   }
   f546 = true;
   return true;
}
