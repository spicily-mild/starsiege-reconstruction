// Reconstruction (partial file p0 of simVolumetric2.cpp, retail 1.000): 0x65d5a0-0x65e204 octpts, drawSquare; data 0x712b34: octpts, vol_type_filter, the literal pool. See simVolumetric2.cpp for the file bounds and the evidence.
// (drawSquare 0x65d5a0 first, the static array initialiser 0x660fd0-0x661025 last: three vector-new calls, ret at 0x661024). Evidence:
// the vtable users (BoxRenderDmlImage ctor 0x65f5d4 / SimVolumetric ctor 0x65f6e4), data 0x712b34..0x712c68 (octpts etc.), neighbours
// tedwindow (ends 0x65d5a0) and baseShadowRenderImage (starts 0x661100: 0x66102c.. is its data, not code). This run owns 0x65e204+.
// RUN RESULT: drawCube/inspectWrite/packUpdate/write are identical to retail under funcdiff -S (functional); inspectRead differs only in
// trailing float-constant bytes; all five lack retail's dead 0x74-byte frame block (see below). Parts simVolumetric2_pN.cpp (mkparts.py in
// recon/program/tools_volumetric) keep every line number of this file (AssertFatal uses __LINE__).
// Open (2026-11-18): drawCube 0x65e618, inspectWrite 0x65fce0, inspectRead 0x6600a0, packUpdate 0x6609a8 and
// write 0x660cd0 have the same instructions as retail but retail keeps a dead 0x74-byte block at the top of the
// frame ([ebp-0x74..ebp), never referenced; drawCube 'faces' is at ebp-0x76, write 'toggles' at ebp-0x78).
/* --------------------------------------------------------------------------- 

   simVolumetric.cpp  

----------------------------------------------------------------------------- */ 

//       COMMON\SIM\INC:
// #include "simLog.h"
// #include "commonEditor.strings.h"
#include "esfObjectTypes.h"

// #include <darkstar.strings.h>
// #include <editor.strings.h>
#include <commonEditor.strings.h>

//    simObjects\INC:
#include <MissionEditor.h>
#include <SimTerrain.h>

//    sim\Inc:
#include <simPersistTags.h>
#include <simMovement.h>
#include <d_caps.h>
#include "g_surfac.h"

#include "simVolumetric_p.h"
#include "simDamageEv.h"
#include "simResource.h"

// These will tell us when the container has been resized
   
/*-----------------------------------------------------------------------**
**                                                                       **
**               SimVolumetric::BoxRenderDmlImage                         **
**                                                                       **
**-----------------------------------------------------------------------*/

inline void SimVolumetric::BoxRenderDmlImage::
clipHaze(TS::TransformedVertex &tv, Point3F point)
{
   float rFactor; 

   tv.fDist = m_distf(point, cameraPos);

   if (tv.fDist > rVisibleDistance)
   {
      tv.fStatus |= TS::ClipFarSphere;
   }

   rFactor = (tv.fDist - rHazeDistance) * rHazeScale - 1.0;

   if (tv.fDist > rHazeDistance)
   {
      tv.fColor.haze = 1.0 - (rFactor * rFactor);
   }
   else
   {
      tv.fColor.haze = 0.0001f;
   }
}

float octpts[8][2] =
{
   { 0, 1 },
   { .707f, .707f },
   { 1, 0 },
   { .707f, -.707f },
   { 0, -1 },
   { -.707f, -.707f },
   { -1, 0 },
   { -.707f, .707f }
};

extern Point2F octoPoints[16];   // defined in p8 (its static initialiser 0x660fd0 ends the file)
extern Point2F clipPoints[16];   // defined in p8 (its static initialiser 0x660fd0 ends the file)

void SimVolumetric::BoxRenderDmlImage::
drawSquare(Point3F a, Point3F b, Point3F /*c*/, Point3F d, TS::PointArray *pa, WhichAxis /*PLANE*/)
{
   // build a coordinate system for the poly water surface:

   Point3F fupv, ffdv, frtv;
   ffdv = b - a;
   frtv = d - a;

   float fdvlen = ffdv.len();
   float rtvlen = frtv.len();
   
   ffdv *= 1 / fdvlen;
   frtv *= 1 / rtvlen;

   m_cross(frtv, ffdv, &fupv);
   float dist = m_dot(cameraPos - a, fupv);

   // can't draw it - outside vis distance.
   if(dist >= rVisibleDistance)
      return;

   Point3F rCenter = cameraPos - a;
   Point2F center(m_dot(frtv, rCenter) / rtvlen, m_dot(ffdv, rCenter) / fdvlen);

   float radius = m_sqrt(rVisibleDistance * rVisibleDistance - dist * dist);
   if(radius < 1)
      return;

   Point2F scales(radius / rtvlen, radius / fdvlen);

   int i;
   for(i = 0; i < 8; i++)
   {
      octoPoints[i].set(octpts[i][0] * scales.x + center.x,
                        octpts[i][1] * scales.y + center.y);
   }   

   // now clip the octogon to the square (0,0) (1,1)

   int srcPoints = 8, destPoints = 0;
   int last;
   Point2F *src = octoPoints;
   Point2F *dest = clipPoints;
   for(last = srcPoints - 1, i = 0 ;i < srcPoints; last = i++)
   {
      if(src[last].x < 0)
      {
         if(src[i].x >= 0)
            dest[destPoints++].set(0, (src[i].y - src[last].y) *
               (-src[last].x / (src[i].x - src[last].x)) + src[last].y);
      }
      else
      {
         if(src[i].x >= 0)
            dest[destPoints++] = src[last];
         else
         {
            dest[destPoints++] = src[last];
            dest[destPoints++].set(0, (src[i].y - src[last].y) *
               (-src[last].x / (src[i].x - src[last].x)) + src[last].y);
         }
      }
   }
   if(destPoints == 0)
      return;

   srcPoints = destPoints;
   destPoints = 0;
   src = clipPoints;
   dest = octoPoints;

   for(last = srcPoints - 1, i = 0 ;i < srcPoints; last = i++)
   {
      if(src[last].x > 1)
      {
         if(src[i].x <= 1)
            dest[destPoints++].set(1, (src[i].y - src[last].y) *
               (1 - src[last].x / (src[i].x - src[last].x)) + src[last].y);
      }
      else
      {
         if(src[i].x <= 1)
            dest[destPoints++] = src[last];
         else
         {
            dest[destPoints++] = src[last];
            dest[destPoints++].set(1, (src[i].y - src[last].y) *
               (1 - src[last].x / (src[i].x - src[last].x)) + src[last].y);
         }
      }
   }
   if(destPoints == 0)
      return;

   srcPoints = destPoints;
   destPoints = 0;
   src = octoPoints;
   dest = clipPoints;

   for(last = srcPoints - 1, i = 0 ;i < srcPoints; last = i++)
   {
      if(src[last].y < 0)
      {
         if(src[i].y >= 0)
            dest[destPoints++].set((src[i].x - src[last].x) *
               (-src[last].y / (src[i].y - src[last].y)) + src[last].x, 0);
      }
      else
      {
         if(src[i].y >= 0)
            dest[destPoints++] = src[last];
         else
         {
            dest[destPoints++] = src[last];
            dest[destPoints++].set((src[i].x - src[last].x) *
               (-src[last].y / (src[i].y - src[last].y)) + src[last].x, 0);
         }
      }
   }
   if(destPoints == 0)
      return;

   srcPoints = destPoints;
   destPoints = 0;
   src = clipPoints;
   dest = octoPoints;

   for(last = srcPoints - 1, i = 0 ;i < srcPoints; last = i++)
   {
      if(src[last].y > 1)
      {
         if(src[i].y <= 1)
            dest[destPoints++].set((src[i].x - src[last].x) *
               (1 - src[last].y / (src[i].y - src[last].y)) + src[last].x, 1);
      }
      else
      {
         if(src[i].y <= 1)
            dest[destPoints++] = src[last];
         else
         {
            dest[destPoints++] = src[last];
            dest[destPoints++].set((src[i].x - src[last].x) *
               (1 - src[last].y / (src[i].y - src[last].y)) + src[last].x, 1);
         }
      }
   }
   // destPoints, all in octoPoints.

   if(destPoints == 0)
      return;
   TS::VertexIndexPair v[16];
   
   ffdv *= fdvlen;
   frtv *= rtvlen;

   for(i = 0; i < destPoints; i++)
      v[i].fVertexIndex = pa->addPoint((frtv * octoPoints[i].x) + (
            ffdv * octoPoints[i].y) + a);
   pa->drawPoly ( destPoints, v, 0 );

   return;
/*
   I1 = pa->addPoint(P1);
   I2 = pa->addPoint(P2);
   I3 = pa->addPoint(P3);
   I4 = pa->addPoint(P4);

   set_text_coords(P1, P2, P3, P4, PLANE);

   clipHaze(pa->getTransformedVertex(I1), P1); 
   clipHaze(pa->getTransformedVertex(I2), P2); 
   clipHaze(pa->getTransformedVertex(I3), P3); 
   clipHaze(pa->getTransformedVertex(I4), P4);

   // structure defined in ts3\inc\ts_vertex.h:
   TS::VertexIndexPair v[3];

   v[0].fVertexIndex = I1;             // doc: only can texture three point
   v[1].fVertexIndex = I2;             //      polygons.  
   v[2].fVertexIndex = I4;
   v[0].fTextureIndex = 0;
   v[1].fTextureIndex = 1;
   v[2].fTextureIndex = 3;
   pa->drawPoly ( 3, v, 0 );
   
   v[0].fVertexIndex = I2;
   v[1].fVertexIndex = I3;
   v[2].fVertexIndex = I4;
   v[0].fTextureIndex = 1;
   v[1].fTextureIndex = 2;
   v[2].fTextureIndex = 3;
   pa->drawPoly ( 3, v, 0 );*/
}














































































































































































































































































































































































































































































































static  const  Inspect::IString   vol_type_filter = "IDITG_SV_TYPE*";
































































































































































































































































































































































































































































































































































































































































































