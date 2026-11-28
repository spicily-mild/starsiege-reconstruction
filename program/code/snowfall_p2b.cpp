// Part 2b of snowfall.cpp: retail 0x54b8d0-0x54bf24 (Snowfall::Image::init, render, renderRain; renderSnow 0x54bf24 after it is at the stop rule). Lead 2026-11-27.
// no sound (Sfx), no precipitation switch, no setNearDist/onRemove, no rain member (only the global Snow.rain), no processQuery interior
// logic; the Tribes file is the later development. See recon/include/snowfall.h for the layout evidence. Every retail difference is marked
// "retail 1.000:".
#include <g_surfac.h>
#include <g_pal.h>
#include <g_bitmap.h>
#include <d_caps.h>
#include "snowfall.h"
#include <ts.h>
#include <console.h>

// GUESS names (ids from the code): inspector ids 400015/400016 (0x61a8f/0x61a90), the object id 0x274
enum SnowInspectIds { IDITG_SNOW_INTENSITY = 400015, IDITG_SNOW_WIND = 400016 };
enum SnowSimIds { SnowfallId = 0x274 };

//simple types
typedef signed long int s32;
typedef unsigned long int u32;
typedef unsigned char u8;
typedef float f32;


#define MAXFLAKES 4096
#define COLORRENDER 0 
	//choose 0 for white flakes, 1 for a mix
#define MINSIZE 0.3
#define MAXSIZE 0.75
#define LACEMASK 7

#define RAINSPEED -85
#define RAINAMOUNT 3072


//complex types

typedef struct
 {
  Point3F world;
  u8 active;
  u8 clipped;
  f32 distance;
  Point3F drift;
 }
snow;

typedef struct
 {
 	int MaxFlakes;
  u32 NumFlakes;
  u32 DesiredFlakes;
  snow Flake[MAXFLAKES];
  f32 SphereRadius;
  f32 SphereRadiusSquared;
  f32 snowNearDist;
  f32 maxRadius; // of an individual flake
  Point3F CameraForward,CameraUp,CameraRight;
  Point3F Camera,OldCamera;
  Point3F Wind;
  bool rain;
 }
snowGlobals;

extern snowGlobals Snow;       // retail 0x72b7b8 (BSS of the end part)
extern int FillColor;          // defined in snowfall_p1.cpp
extern u8 DesiredR,DesiredG,DesiredB;   // retail 0x74b824-6
void snowLogicFrame(snowGlobals *snow,f32 timediff,TSCamera * camera);   // snowfall_p1.cpp (static in the 1999 file)

//---------------------------------------------------------------------------
void Snowfall::Image::init()
{
	imageType = SimRenderImage::Normal;
}


//---------------------------------------------------------------------------
void Snowfall::Image::render(TSRenderContext& rc)
 {
  static f32 time,oldtime;
 
  if (rc.getCamera()->getCameraType() == TS::OrthographicCameraType   )
  	return;

  static Point2F fTextureVerts[] =
	{
		Point2F(0.0f,1.0f),
		Point2F(0.0f,0.0f),
		Point2F(1.0f,0.0f),
		Point2F(1.0f,1.0f),
	};

  GFXSurface* gfxSurface = rc.getSurface();
  TSPointArray* pa=rc.getPointArray();

	Bool textured = 0;
	if (textured)
	{
  		gfxSurface->setFillMode(GFX_FILL_TEXTURE);
  		gfxSurface->setTransparency(TRUE);
		gfxSurface->setTextureMap(bitmap);
		pa->useTextures(fTextureVerts);
	}
	else
	{
  		gfxSurface->setFillMode(GFX_FILL_CONSTANT);
  		gfxSurface->setTransparency(true);
  		pa->useTextures(false);
	}

  gfxSurface->setHazeSource(GFX_HAZE_NONE);
  gfxSurface->setShadeSource(GFX_SHADE_NONE);
  gfxSurface->setAlphaSource(GFX_ALPHA_NONE);
  gfxSurface->setTexturePerspective(FALSE);

  pa->useBackFaceTest(false);
  pa->useIntensities(false);
  pa->useHazes(false);
  pa->setVisibility(TS::ClipAllVis); // only draw if fully visible, clipping already done

  TMat3F camTrans=rc.getCamera()->getTCW();
  Snow.OldCamera=Snow.Camera;
  Snow.Camera=camTrans.p;
  
  camTrans.getRow(1,&Snow.CameraForward);
  camTrans.getRow(0,&Snow.CameraRight);
  camTrans.getRow(2,&Snow.CameraUp);

  oldtime=time;
  time=manager->getCurrentTime();
  
  snowLogicFrame(&Snow,time-oldtime,rc.getCamera());
  pa->reset(); 

	if (Snow.rain)
		renderRain (rc);
	else
		renderSnow (rc);
		
  gfxSurface->setTransparency(FALSE);
 }
 
void Snowfall::Image::renderRain (TSRenderContext &rc)
{
  TS::VertexIndexPair vip1[7] = { { 0,0 }, {1,1}, {2,2}, {3,3}, {4,4}, {5,5} };
  int offset = 0;
  f32 mult,a,b,c,x,y,z;

  GFXSurface* gfxSurface = rc.getSurface();
  TSPointArray* pa=rc.getPointArray();

  for (int i=0;i<MAXFLAKES;i++)
   {
    if ((Snow.Flake[i].active==1)&&(Snow.Flake[i].clipped==0))
     {
      if (FillColor==-1)
       {
        GFXPalette *gfxPalette=gfxSurface->getPalette();
        FillColor=gfxPalette->GetNearestColor(DesiredR/1.5,DesiredG/1.5,DesiredB/1.5);
       }
      gfxSurface->setFillColor(FillColor);

      mult=(MINSIZE+(f32)i/MAXFLAKES*(MAXSIZE-MINSIZE));

      f32 len,w,t;
      bool farD = Snow.SphereRadius*.5<Snow.Flake[i].distance;
      bool nearD = Snow.SphereRadius/3>Snow.Flake[i].distance;
      if (!farD)
       {
        if (nearD)
          len=.05f;
        else
          len=.15f;
       }
      else
        len=.2f;

      if (len*2<Snow.CameraUp.z)
        w=Snow.CameraUp.z;
      else
        w=len*2;

      x=Snow.Flake[i].world.x;
      y=Snow.Flake[i].world.y;
      z=Snow.Flake[i].world.z;

      a=Snow.CameraUp.x*mult*w;
      b=Snow.CameraUp.y*mult*w;
      c=Snow.CameraUp.z*mult*w;

      point[0].x=x+a;
      point[0].y=y+b;
      point[0].z=z+c;

      t=(Snow.CameraForward.x*Snow.Wind.x+Snow.CameraForward.y*Snow.Wind.y)*.5f;
      x=Snow.CameraRight.x*t*w+x;
      y=Snow.CameraRight.y*t*w+y;

      point[2].x=x-a;
      point[2].y=y-b;
      point[2].z=z-c;

      x=x-Snow.CameraRight.x*t*.25f;
      y=y-Snow.CameraRight.y*t*.25f;

      a=(Snow.CameraUp.x*.5f-Snow.CameraRight.x*len)*mult;
      b=(Snow.CameraUp.y*.5f-Snow.CameraRight.y*len)*mult;
      c=(Snow.CameraUp.z*.5f-Snow.CameraRight.z*len)*mult;

      point[1].x=x-a;
      point[1].y=y-b;
      point[1].z=z-c;

      a=(Snow.CameraUp.x*.5f+Snow.CameraRight.x*len)*mult;
      b=(Snow.CameraUp.y*.5f+Snow.CameraRight.y*len)*mult;
      c=(Snow.CameraUp.z*.5f+Snow.CameraRight.z*len)*mult;

      point[3].x=x-a;
      point[3].y=y-b;
      point[3].z=z-c;

      pa->addPoints(4,point);
      pa->drawPoly(4,vip1,offset);
      offset+=4;
     }
   }
}

