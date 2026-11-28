// Part 3 of snowfall.cpp: retail 0x54c2d8-0x54c618 (Snowfall::read, write, packUpdate, unpackUpdate; code only, no data). Lead 2026-11-27.
// Left out: IMPLEMENT_PERSISTENT_TAGS (getClass 0x54c2d0, the static initialiser 0x54c618, Snowfall::t at 0x6e6f3c): retail _DATA of that
// end part holds processArguments' literal "Snowfall: intensity wind-x wind-y rain" (0x6e6fdc) between the tag object and the template's
// "%8d %s\n", so it can only go in with processArguments (0x54b7c8, between p2a and p2b) in one file: the whole-file step.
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
//------------------------------------------------------------------------------
Persistent::Base::Error Snowfall::read(StreamIO &s,int a,int b)
{
	Persistent::Base::Error error = Parent::read(s, a, b);
	if (error != Persistent::Base::Ok)
	  return error;

	s.read( sizeof(intensity), (void*) &intensity);
	s.read( sizeof(wind), (void*) &wind);
	s.read( sizeof(suspendRendering), (void*) &suspendRendering);
	bool r = false;
	s.read( &r);
	if (Snow.rain = r)
		Snow.MaxFlakes = RAINAMOUNT;
	else
		Snow.MaxFlakes = 1024;
	setWind(wind);
	setIntensity(intensity);
	id = SnowfallId;

	return (s.getStatus() == STRM_OK) ? Ok : WriteError;
}

//------------------------------------------------------------------------------
Persistent::Base::Error Snowfall::write(StreamIO &s,int a,int b)
{
	Persistent::Base::Error error = Parent::write(s, a, b);
	if (error != Persistent::Base::Ok)
      return error;

	s.write( sizeof(intensity), (void*) &intensity);
	s.write( sizeof(Snow.Wind), (void*) &Snow.Wind);
	s.write( sizeof(suspendRendering), (void*) &suspendRendering);
	s.write (Snow.rain);

	return (s.getStatus() == STRM_OK) ? Ok : WriteError;
}

//------------------------------------------------------------------------------
DWORD Snowfall::packUpdate(Net::GhostManager *, DWORD mask, BitStream *stream)
{
	if (mask&updateIntensity)
	{
		stream->writeFlag(true);
		stream->write( sizeof(intensity), (void*) &intensity);
	}
	else
		stream->writeFlag(false);

	if (mask&updateWind)
	{
		stream->writeFlag(true);
		stream->write( sizeof(Snow.Wind), (void*) &Snow.Wind);
	}
	else
		stream->writeFlag(false);

	stream->writeFlag(suspendRendering);

	stream->writeFlag (Snow.rain);
   return 0;
}

//------------------------------------------------------------------------------
void Snowfall::unpackUpdate(Net::GhostManager *, BitStream *stream)
{
	if (stream->readFlag())
		stream->read( sizeof(intensity), (void*) &intensity);

	if (stream->readFlag())
		stream->read( sizeof(wind), (void*) &wind);

	suspendRendering = stream->readFlag();

	if (stream->readFlag())
		{
			Snow.rain = true;
			Snow.MaxFlakes = RAINAMOUNT;
		}
	else
		{
			Snow.rain = false;
			Snow.MaxFlakes = 1024;
		}
	setWind(wind);
	setIntensity(intensity);
}
