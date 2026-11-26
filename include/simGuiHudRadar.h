//------------------------------------------------------------------------------
// Reconstruction (retail 1.000), Starsiege-only. Private header of simGuiHudRadar*.cpp (nothing else includes it): SimGui::HudMtrRadar and
// the constants it keeps for the two HUD size modes. Names are GUESSES (confidence 0.2-0.3); class names are retail RTTI (verified).
//
// Layout evidence (retail 1.000, RTTI SimGui::HudMtrRadar 772 B = 0x304, base HudMtrCtrl 664 B = 0x298; ctor 0x5148cc, vtable 0x6de170, 82
// slots; own members 0x298-0x304 = 108 B):
//   0x298 float  range           (the sensor's range; slot 66/76 store Sensor::getRange (0x54d688), onRender divides by it)
//   0x29c-0x2f0  0x54 B zeroed by the constructor (memset 0x6a6714): 0x29c int speedCount (onRender: ring counter), 0x2a0 int speedRing[4],
//                0x2b0 char speedText[0x40] (sprintf'ed "%s %0.0fm ; %0.0fKph" strings are drawn from it, 0x2b0 is passed as the text)
//   0x2f0 int    lastSide        (-1: the side/team colour the bitmaps were last re-coloured for, slot-30 helper 0x5176e4)
//   0x2f4 Resource<GFXBitmapArray> bmps[2]   (constructor 0x51910c; one bitmap array per HUD size mode, tags 0x29820 / 0x29821 loaded by onAdd)
//   0x2fc Vector<Sensor::Blip> *blips    (the vehicle's sensor contact list, Vehicle +0xa88 = sensor +0x24)
//   0x300 Vector<NavInfo> *markers       (Vehicle::sub_469174 (0x469174) result: the team's navigation markers)
// The constants of the two size modes are one global array of two RadarConsts (0x3db0 B each) at retail 0x722cdc: the static constructor 0x5190ec
// runs the RadarConsts constructor 0x519114 (arrays of Seg40 / Tri by __vector_new_), the HudMtrRadar constructor fills the defaults while
// the byte 0x6de128 is 0 (the editor read/write slots 11/12 save/load only the first float, tag 0x10c8f2).
// Names of the retail data: 0x6de128 bool (0: the tables must be re-made), 0x6de12c/0x6de130 floats and 0x6de134 int: cache key of 0x515d70.
//------------------------------------------------------------------------------
#ifndef _SIMGUIHUDRADAR_H_
#define _SIMGUIHUDRADAR_H_

#include "simGuiHud.h"
#include "vehicle_p.h"
#include "sensor.h"
#include <m_point.h>
#include <string.h>
#include <timer.h>

namespace SimGui
{

// One triangle of the radar sweep / ring tables: three screen points as floats (0x18 B; the constructor is empty: retail 0x519210).
struct RadarTri
{
   Point2F p[3];
};

// 0x40 B: two triangles and one line (from, to) as the 0x5157ac table builder stores them (+0x30 line start, +0x38 line end).
struct RadarSeg
{
   RadarTri tri[2];
   Point2I lineA;
   Point2I lineB;
};

// The constants of one HUD size mode (0x3db0 B). Members up to +0x5c are the editable defaults the constructor fills; the arrays are tables
// built from them (functions 0x5157ac-0x515c80). Names GUESSES 0.2.
struct RadarConsts
{
   float  v00;               // +0x00 150.0 (the one value the inspector reads/writes, tag 0x10c8f2)
   Int32  radius;            // +0x04 0x1c  (radius of the sweep circle)
   Int32  width;             // +0x08 0x5a  (half of it is the centre offset)
   Int32  yAdjust;           // +0x0c -15
   Point2I titlePos;         // +0x10 (0x2f, -7)
   Point2I speedPos;         // +0x18 (2, 0x1e)
   Int32  originX;           // +0x20 0xc
   Int32  originY;           // +0x24 7
   float  f28;               // +0x28 8.0
   Point2I corner[3];        // +0x2c (set by 0x515d70: the three corner points of the sweep wedge)
   Int32  segA;              // +0x44 0xf
   Int32  segB;              // +0x48 6
   Int32  segC;              // +0x4c 7
   Int32  segD;              // +0x50 3
   Int32  segE;              // +0x54 6
   float  segF;              // +0x58 sqrt(segA^2 - (segB/2)^2)  (made by the constructor)
   float  segG;              // +0x5c sqrt(segC^2 - (segD/2)^2)
   RadarSeg sweep[120];      // +0x60
   Int32  ringA[7];          // +0x1e60: 0xf, 4, 0x2b, 0x4a, 0x2a, 0x67, 0x32
   float  ringF[2];          // +0x1e7c: 3.009, 0.84 (angle range of the ring)
   RadarTri ringTri[60];     // +0x1e84
   Int32  arcA[3];           // +0x2424: 6, 2, 0x26
   RadarTri arcTri[120];     // +0x2430
   Int32  barA[3];           // +0x2f70: 3, 3, 0x1f
   RadarTri barTri[120];     // +0x2f7c
   Int32  gaugeA[3];         // +0x3abc: 0xb, 4, 0x2b
   float  gaugeF[2];         // +0x3ac8: 4.3, 5.4
   RadarTri gaugeTri[30];    // +0x3ad0
   Int32  tail[4];           // +0x3da0 (the last four defaults: 10, 0x2a, 10, 0x32 / 0xf, 0x69, 0xf, 0x74)
};


// STAND-INS (GUESS 0.2) for the members of retail's Vehicle (vehicle_p.h, 2864 B) that the radar reads: Vehicle has them as padding or under other
// names and does not declare its virtuals 9 and 68. Offsets from the retail code of 0x514d70-0x518650. Request to the lead: merge into Vehicle.
// The vehicle's methods that exist in vehicle_p.h (sub_469174, sub_4690b8, sub_471734, sensor.contacts) are called through Vehicle itself.
struct RadarQuery : SimQuery { unsigned bits; unsigned char team; char pad9[3]; int pad0c; int pad10; int pad14; };   // 0x18 B on the stack of onRender (type 0x494: Vehicle::sub_46cd0c fills it; the team byte is +8)
struct RadarSensorLink { char pad[0x20]; char busy; };
struct RadarSensorView                       // Vehicle +0xa64 (the Sensor of sensor.h; its members here are the ones sensor.h leaves as padding)
{
   int *def;                                 // +0
   int on;                                   // +4
   float range;                              // +8
   float f0c;                                // +0xc (the needle's sweep rate)
   DeltaTimer timer;                         // +0x10 (0x55dd74/0x55dd84 build it; getElapsed 0x55ddf8)
   char pad1c[0x3c - 0x10 - sizeof(DeltaTimer)];
   RadarSensorLink *link;                    // +0x3c
   float getRange();                         // 0x54d688 (GUESS 0.2: the range of the sensor type times the range setting; Sensor member in retail)
};
struct RadarObj9c8 { char pad0[0x20]; struct { char pad[0x1c]; float level; } *ref; float scale; };   // Vehicle +0x9c8 (see Obj9c8 of vehicle_p.h)
struct RadarShapeRef { char pad[0x44]; float f44; };
#define RADAR_VS(n) virtual void vs##n();
struct RadarVeh
{
   RADAR_VS(0) RADAR_VS(1) RADAR_VS(2) RADAR_VS(3) RADAR_VS(4) RADAR_VS(5) RADAR_VS(6) RADAR_VS(7) RADAR_VS(8)
   virtual void vs9();                                     // slot 9 (+0x24: processQuery)
   RADAR_VS(10) RADAR_VS(11) RADAR_VS(12) RADAR_VS(13) RADAR_VS(14) RADAR_VS(15) RADAR_VS(16) RADAR_VS(17) RADAR_VS(18) RADAR_VS(19)
   RADAR_VS(20) RADAR_VS(21) RADAR_VS(22) RADAR_VS(23) RADAR_VS(24) RADAR_VS(25) RADAR_VS(26) RADAR_VS(27) RADAR_VS(28) RADAR_VS(29)
   RADAR_VS(30) RADAR_VS(31) RADAR_VS(32) RADAR_VS(33) RADAR_VS(34) RADAR_VS(35) RADAR_VS(36) RADAR_VS(37) RADAR_VS(38) RADAR_VS(39)
   RADAR_VS(40) RADAR_VS(41) RADAR_VS(42) RADAR_VS(43) RADAR_VS(44) RADAR_VS(45) RADAR_VS(46) RADAR_VS(47) RADAR_VS(48) RADAR_VS(49)
   RADAR_VS(50) RADAR_VS(51) RADAR_VS(52) RADAR_VS(53) RADAR_VS(54) RADAR_VS(55) RADAR_VS(56) RADAR_VS(57) RADAR_VS(58) RADAR_VS(59)
   RADAR_VS(60) RADAR_VS(61) RADAR_VS(62) RADAR_VS(63) RADAR_VS(64) RADAR_VS(65) RADAR_VS(66) RADAR_VS(67)
   virtual float heading();                                // slot 68 (+0x110; GUESS 0.2: an angle the wedge is turned by)
   char pad4[0x94 - 4];
   TMat3F transform;                                       // +0x94 (the vehicle's transform; +0xbc = its position)
   char padC4[0x170 - 0x94 - sizeof(TMat3F)];
   float speed;                                            // +0x170
   char pad174[0x428 - 0x174];
   int kind;                                               // +0x428 (a side/team mask: 1, 2, 4 or 8)
   char pad42c[0x4fc - 0x42c];
   float f4fc;                                             // +0x4fc
   char pad500[4];
   float f504;                                             // +0x504
   float f508;                                             // +0x508 (cached; made when f50c is 0)
   bool f50c;                                              // +0x50c
   char pad50d[0x5b4 - 0x50d];
   RadarShapeRef *shapeRef;                                // +0x5b4
   char pad5b8[0x604 - 0x5b8];
   struct RadarTarget *target604;                          // +0x604 (the target object)
   char pad608[0x9c8 - 0x608];
   RadarObj9c8 obj9c8;                                     // +0x9c8
   char pad9f0[0xa64 - 0x9c8 - sizeof(RadarObj9c8)];
   RadarSensorView sensor;                                 // +0xa64
};

// The element of both contact lists as the radar reads it (0x20 B): Sensor::Blip (sensor.h) has the type bits, id and team at +0x10/+0x14/+0x18, and
// NavInfo (vehicle_p.h) the position at +0; the radar's functions take either list's element, so this view has both. GUESS 0.2.
struct RadarBlip { Point3F pos; float dist; BitSet32 type; int id; unsigned char team; char pad19[7]; };

// A target object as the radar reads it: Obj604 of vehicle_p.h (a SimMovement with the team bytes at +0x360/+0x428) plus the byte +0x4a1 of the
// static interior (staticInterior_p.h names it `team`).
struct RadarTarget : public Obj604
{
   char pad42c[0x4a1 - 0x42c];
   unsigned char interiorTeam;                 // +0x4a1
};

struct RadarMarker { char pad00[0x3c]; int id; };          // what Vehicle::sub_4690b8 returns, as the radar reads it (NavMarker of vehicle_m5.h: f3c)

class HudMtrRadar : public HudMtrCtrl
{
private:
   typedef HudMtrCtrl Parent;
public:
   DECLARE_PERSISTENT(HudMtrRadar);   // getClass 0x4c5cd4 (retail vtable slot 5: a TaggedClass stub in the block 0x4c5c04-0x4c5d44; 61st session)
   float range;                         // 0x298
   struct Speed                         // 0x29c, 0x54 B (its inline constructor clears it: the constructor memsets before it builds bmps)
   {
      Int32 count;                      // 0x29c
      float ring[4];                    // 0x2a0
      char  text[0x40];                 // 0x2b0
      Speed() { memset(this, 0, sizeof(*this)); }
   };
   Speed speed;                         // 0x29c
   Int32 lastSide;                      // 0x2f0
   Resource<GFXBitmapArray> bmps[2];    // 0x2f4
   Vector<RadarBlip> *blips;            // 0x2fc (it is Vehicle::sensor.contacts, Vector<Sensor::Blip>; read through the RadarBlip view)
   Vector<RadarBlip> *markers;          // 0x300 (it is Vector<NavInfo>; the same 0x20-byte element, see RadarBlip)

   RadarVeh *veh() { return reinterpret_cast<RadarVeh *>(target); }
   Vehicle *vehicle() { return reinterpret_cast<Vehicle *>(target); }
   HudMtrRadar();
   virtual void inspectRead(Inspect *insp);       // slot 11, 0x51826c
   virtual void inspectWrite(Inspect *insp);      // slot 12, 0x5182c0
   virtual bool onAdd();                          // slot 13, 0x518310
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x517874
   virtual void hudSlot66();                      // 0x516030
   virtual void hudSlot69();                      // 0x518598
   virtual void hudSlot71(int);                   // 0x5185c0
   virtual int hudSlot73();                       // 0x518614
   virtual void hudSlot76();                      // 0x515fec

   Point2I toScreen(int mode, Point2F pt);                                  // 0x514d70 (GUESS 0.2)
   void drawCentre(GFXSurface *sfc, Point2I at);                                  // 0x514ebc (GUESS 0.2)
   void drawEdge(GFXSurface *sfc, Point2I at);                                    // 0x514fe4 (GUESS 0.2)
   void makeTables();                                                             // 0x515114 (GUESS 0.2)
   void makeTri(RadarTri *out, const Point2F *p1, const Point2F *pb, const Point2F *pc, float ang, int mode);   // 0x51514c (GUESS 0.2)
   void makeSegTri(int seg, int tri, float c, float s, Point2F p3, Point2F p2, Point2F p1, int mode);   // 0x51534c (GUESS 0.2)
   void makeSegLine(int seg, int mode, float c, float s, Point2F pB, Point2F pA);   // 0x515578 (GUESS 0.2)
   void makeSweep();                                                              // 0x5157ac
   void makeRing();                                                               // 0x515694
   void makeArc();                                                                // 0x515a6c
   void makeBars();                                                               // 0x515b84
   void makeGauge();                                                              // 0x515c80
   void makeWedge(float a, float b);                                              // 0x515d70
   void drawWedge(GFXSurface *sfc, Point2I off);                                  // 0x51607c
   void drawNeedle(GFXSurface *sfc, Point2I off);                                 // 0x516150
   void drawSweep(GFXSurface *sfc, Point2I off, float ang);                       // 0x5162ac
   void drawRing(GFXSurface *sfc, Point2I off, float v);                          // 0x5166b0
   void drawArc(GFXSurface *sfc, Point2I off, float v);                           // 0x5169a8
   void drawBars(GFXSurface *sfc, int col, Point2I off, float ang);               // 0x516b84
   void drawGauge(GFXSurface *sfc, int col, Point2I off, float ang);              // 0x516d10
   void drawTri(GFXSurface *sfc, const Point2F *p1, Point2I off, const Point2F *pb, const Point2F *pc, float ang);   // 0x516e9c (new start)
   float distance(const RadarBlip *b);                                            // 0x517170 (GUESS 0.2)
   RectI drawBlip(GFXSurface *sfc, const RadarBlip *b, Point2I off, float c, float s);   // 0x5171d0
   void drawBlips(GFXSurface *sfc, Point2I off, float c, float s);                // 0x5173ec
   void recolour(GFXSurface *sfc);                                                // 0x5176e4
};

extern RadarConsts radarConsts[2];      // retail 0x722cdc (the static constructor 0x5190ec)

}; // namespace SimGui

#endif
