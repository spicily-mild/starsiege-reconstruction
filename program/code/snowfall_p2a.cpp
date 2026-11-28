// Part 2a of snowfall.cpp: retail 0x54b440-0x54b7c8 (Snowfall::init .. inspectRead; the ctor 0x54b3b4 before it emits the vtable, C30, and stays out). Lead 2026-11-27.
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
void initSnow(snowGlobals *snow);   // snowfall_p1.cpp (static in the 1999 file)

//---------------------------------------------------------------------------
void Snowfall::init()
 {
	image.manager = manager;
	image.bitmap = 0;
	Snow.Wind = wind;
	initSnow(&Snow);
	setIntensity(intensity);
 }

//---------------------------------------------------------------------------
void Snowfall::setIntensity(float value)
{
	intensity = value;
   Snow.DesiredFlakes = intensity * (Snow.MaxFlakes);
	setMaskBits(updateIntensity);
}

//---------------------------------------------------------------------------
void Snowfall::setWind(const Point3F & direction)
{
	Snow.Wind.x    = direction.x;
	Snow.Wind.y    = direction.y;
	if (Snow.rain)
		Snow.Wind.z    = RAINSPEED;
	else
		Snow.Wind.z    = -35;
	wind = Snow.Wind;
	setMaskBits(updateWind);
}

//---------------------------------------------------------------------------
void Snowfall::setRendering(bool v)
{
	suspendRendering = !v;
	setMaskBits(updateRendering);
}

//---------------------------------------------------------------------------
void Snowfall::setImageType(SimRenderImage::ImageType type)
{
	image.imageType = type;
}

//---------------------------------------------------------------------------
void Snowfall::resetColor()
{
	FillColor = - 1;
}


//------------------------------------------------------------------------------
bool Snowfall::onAdd()
{
   if (!Parent::onAdd()) return (false);
	if (!manager->isServer())
		addToSet(SimRenderSetId);

	init();

	if (Snow.rain)
		{
			Snow.snowNearDist = 2;
			Snow.SphereRadius = 110;
			Snow.SphereRadiusSquared = Snow.SphereRadius * Snow.SphereRadius;
			Snow.MaxFlakes = RAINAMOUNT;
		}
	else
		Snow.MaxFlakes = 1024;

   return (true);
}

//---------------------------------------------------------------------------
bool Snowfall::processQuery(SimQuery* query)
{
	switch (query->type)
	{
		case SimRenderQueryImageType:
		{
			SimRenderQueryImage *qp = static_cast<SimRenderQueryImage*>(query);
			qp->count = suspendRendering ?	0 : 1;
			qp->image[0] = &image;
   		image.itype = image.imageType;

			return true;
		}
		default:
			return Parent::processQuery(query);
	}
}

//---------------------------------------------------------------------------
void Snowfall::inspectWrite(Inspect *inspector)
{
	Point2F w=wind=Snow.Wind;
   inspector->write(IDITG_SNOW_INTENSITY, (float)intensity);
   inspector->write(IDITG_SNOW_WIND, w);
}

//---------------------------------------------------------------------------
void Snowfall::inspectRead(Inspect *inspector)
{
	Point2F w;
   inspector->read(IDITG_SNOW_INTENSITY, (float)intensity);
	if (intensity > 1.0)
		intensity = 1.0;
	if (intensity < 0)
		intensity = 0;
   inspector->read(IDITG_SNOW_WIND, w);
	Snow.Wind.x = w.x;
	Snow.Wind.y = w.y;
	if (Snow.rain)
		Snow.Wind.z = RAINSPEED;
	else
		Snow.Wind.z = -35;
	wind=Snow.Wind;
	suspendRendering = IsEqual(intensity,0.0f);

   if (manager->isServer())
		setMaskBits(updateIntensity|updateWind|updateRendering);
}

//---------------------------------------------------------------------------
