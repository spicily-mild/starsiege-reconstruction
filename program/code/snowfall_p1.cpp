// Part 1 of snowfall.cpp: retail 0x54ad2c-0x54b3b4 (fastRand .. snowLogicFrame). Reconstruction (Starsiege retail 1.000 form of the Tribes snowfall.cpp; retail 0x54ad2c-0x54c770). Retail shows the OLDER form of the file:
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


//variables
extern snowGlobals Snow;       // retail 0x72b7b8 (BSS of the end part, which holds the static initialiser 0x54c618 for it; not part of this object)
u32 fastRandSeed=0;
extern u32 interlace;          // retail BSS (static in the 1999 file)
int FillColor=0;
extern u8 DesiredR,DesiredG,DesiredB;   // retail 0x74b824-6


//functions
static u32 fastRand(void)
 {
  fastRandSeed*=5;
  fastRandSeed+=(fastRandSeed>>13)+1;
  return fastRandSeed;
 }


void SetSnowColor(u8 r,u8 g,u8 b)
 {
  DesiredR=r;
  DesiredG=g;
  DesiredB=b;
 }
 
 


//------------------------------------------------------------------------------
void initSnow(snowGlobals *snow)   // static in the 1999 file; public here: Snowfall::init (snowfall_p2a.cpp) calls it
 {
  u32 i;

  FillColor=-1;
  SetSnowColor(255,255,255);

  snow->NumFlakes=0;
  snow->CameraForward.x=0;
  snow->CameraForward.y=1;
  snow->CameraForward.z=0;
  snow->Camera.x=0;
  snow->Camera.y=0;
  snow->Camera.z=0;
  snow->SphereRadius=200;
  snow->SphereRadiusSquared=snow->SphereRadius*snow->SphereRadius;
  snow->maxRadius = MAXSIZE;
  snow->snowNearDist = 2;
  for (i=0;i<MAXFLAKES;i++)
   {
    snow->Flake[i].active=0;
    snow->Flake[i].drift.x=0;
    snow->Flake[i].drift.y=0;
    snow->Flake[i].drift.z=0;
   }
 }

//------------------------------------------------------------------------------
static void createAFlake(snowGlobals *snow)
{
  u32 i;
  f32 r;
  s32 r2;
  f32 sx,sy,sz;

  if (snow->NumFlakes<snow->DesiredFlakes)
   {
    r=snow->SphereRadius;
    r2=(s32)(r+r);
    sx=snow->Camera.x-r;
    sy=snow->Camera.y-r;
    sz=snow->Camera.z-r;
    for (i=0;i<MAXFLAKES;i++)
     {
      if (snow->Flake[i].active==0)
       {
        snow->Flake[i].active=1;
        snow->NumFlakes++;
        snow->Flake[i].world.x=sx+(f32)(fastRand()%r2);
        snow->Flake[i].world.y=sy+(f32)(fastRand()%r2);
        snow->Flake[i].world.z=sz+(f32)(fastRand()%r2);
        return;
       }
     }
   }
}

//---------------------------------------------------------------------------
static void updateFlakes(snowGlobals *snow,f32 timediff,TSCamera * camera)
{
  u32 i;
  Point3F diff;
  f32 distSquared;
  f32 dot;
  Point3F fpoint;
  f32 dx,dy,dz,d,dotX,dotY,x,y,z;
//  u8 tooFar = false;

  interlace++;
  interlace&=LACEMASK;

  //has the camera moved too far?
  dx=snow->OldCamera.x-snow->Camera.x;
  dy=snow->OldCamera.y-snow->Camera.y;
  dz=snow->OldCamera.z-snow->Camera.z;
  if (dx*dx+dy*dy+dz*dz>snow->SphereRadiusSquared/4)
  	{
//	 tooFar = true;
    for (i=0;i<MAXFLAKES;i++)
      if (snow->Flake[i].active!=0)
       {
        snow->Flake[i].world.x-=dx;
        snow->Flake[i].world.y-=dy;
        snow->Flake[i].world.z-=dz;
       }
	 }

/*
  //Let this check run if you want to see just what conditions
  // are resetting the snow camera. Only camera cuts should reset it.

  if (tooFar==1)
    MessageBox(0,"Camera Moved Far: Resetting.",0,0);
*/

  // get viewport info to determine left/right and up/down clipping
  const RectF & viewport = camera->getWorldViewport();
  float camNearInv = 1.0f/camera->getNearDist();
  float yRatio = 0.5f * (viewport.upperL.y-viewport.lowerR.y) * camNearInv;
  float xRatio = 0.5f * (viewport.lowerR.x-viewport.upperL.x) * camNearInv;

  for (i=0;i<MAXFLAKES;i++)
   {
    if (snow->Flake[i].active==0)
      continue;
    snow->Flake[i].clipped=0;

    //update position
	 if (!snow->rain)
	 	{
		    snow->Flake[i].world.x+=(snow->Wind.x+snow->Flake[i].drift.x)*timediff;
		    snow->Flake[i].world.y+=(snow->Wind.y+snow->Flake[i].drift.y)*timediff;
		    snow->Flake[i].world.z+=(snow->Wind.z+snow->Flake[i].drift.z)*timediff;
		    if ((fastRand()&15)==0)
		     {
		      snow->Flake[i].drift.x=((f32)(fastRand()%11)-5);
		      snow->Flake[i].drift.y=((f32)(fastRand()%11)-5);
		      snow->Flake[i].drift.z=((f32)(fastRand()%11)-5);
		     }
	  }
	 else
	 	{
			snow->Flake[i].world.x+=snow->Wind.x*timediff;
			snow->Flake[i].world.y+=snow->Wind.y*timediff;
			snow->Flake[i].world.z+=snow->Wind.z*timediff;
		}

    //kill flakes that fall out of sphere
    if (interlace==(i&LACEMASK)) //only check 1/8 of them at a time
     {
      diff.x=snow->Camera.x-snow->Flake[i].world.x;
      diff.y=snow->Camera.y-snow->Flake[i].world.y;
      diff.z=snow->Camera.z-snow->Flake[i].world.z;
      distSquared=diff.x*diff.x+diff.y*diff.y+diff.z*diff.z;
      if (distSquared>snow->SphereRadiusSquared)
       {
//        if ((snow->NumFlakes>snow->DesiredFlakes)||((fastRand()&31)==0))
        if ((snow->NumFlakes>snow->DesiredFlakes)||((fastRand()&7)==0))
         {
          snow->Flake[i].active=0;
          snow->Flake[i].world.x=0;
          snow->Flake[i].world.y=0;
          snow->Flake[i].world.z=0;
          snow->NumFlakes--;
         }
        else
         {
          snow->Flake[i].world.x=snow->Camera.x+diff.x*.95f;
          snow->Flake[i].world.y=snow->Camera.y+diff.y*.95f;
          snow->Flake[i].world.z=snow->Camera.z+diff.z*.95f;
         }
       }
     }

    x=snow->Flake[i].world.x-snow->Camera.x;
    y=snow->Flake[i].world.y-snow->Camera.y;
    z=snow->Flake[i].world.z-snow->Camera.z;

    snow->Flake[i].distance=dot=x*snow->CameraForward.x+y*snow->CameraForward.y+
        z*snow->CameraForward.z;

    //clipping code
    if (dot<snow->snowNearDist)
     {
      snow->Flake[i].clipped=1;
      continue;
     }

	 float invDot = 1.0f/dot;
    dotY = fabs( x*snow->CameraUp.x + y*snow->CameraUp.y + z*snow->CameraUp.z);
    if ((dotY + snow->maxRadius) * invDot > yRatio)
     {
      snow->Flake[i].clipped=1;
      continue;
     }

    dotX = fabs( x*snow->CameraRight.x + y*snow->CameraRight.y + z*snow->CameraRight.z);
    if ((dotX + snow->maxRadius) * invDot > xRatio)
     {
      snow->Flake[i].clipped=1;
      continue;
     }
   }
}


//---------------------------------------------------------------------------
void snowLogicFrame(snowGlobals *snow,f32 timediff,TSCamera * camera)   // static in the 1999 file; public here: Image::render (snowfall_p2b.cpp) calls it
{
  u32 i;
  
	if (!snow->rain)
		{
			if (snow->NumFlakes<snow->DesiredFlakes)
				createAFlake(snow);
			if (snow->NumFlakes<snow->DesiredFlakes*.8)
				for (i=0;i<5;i++)
					createAFlake(snow);
			if (snow->NumFlakes<snow->DesiredFlakes*.5)
				for (i=0;i<25;i++)
					createAFlake(snow);
		}
	else
		while (snow->NumFlakes < snow->DesiredFlakes)
			createAFlake (snow);
			
  updateFlakes(snow,timediff,camera);
}


