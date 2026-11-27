// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiShapeView, the shape preview control of the vehicle lab (RTTI 0x4c8c28, 708 B = 0x2c4,
// base SimGui::ActiveCtrl@0, vtable 0x6d8b08 with 63 slots, Responder vtable 0x6d8c0c at +0x6c). Private header of recon/program/code/simGuiShapeView*.cpp
// (nothing else includes it; vehCustController_p.h holds a stand-in with the same size). All names but the class name are GUESSES (0.3-0.4).
// Sources read first (sources.py ShapeView/SkinView): the Tribes FearGui::SkinView (tribes/program/code/fearGuiSkinView.cpp) and the fork header
// fearGuiShapeView.h (AlexHuck: char szShape[256], camera, scene, light, rsShape, instance, rDist, rotation, timer, last, center, rMinDist, rDefDist, rMaxDist,
// context, points) are the relatives: same camera / scene / light setup in onAdd, same mouse-orbit handlers. The retail members differ in order and size.
// Layout from the constructor 0x4eac30 and the users (offsets):
//   +0x1b0 onSelectedCursorTag (ActiveCtrl) ctor 0x224dd; +0x1b4 active (ActiveCtrl) ctor 1
//   +0x1bc TS::PerspectiveCamera *camera   onAdd 0x4ead94 (the inlined TSControl-style camera: viewport 0,0,639,479, near 256, far 1e8)
//   +0x1c0 TS::RenderContext context       20 B, constructor 0x60f414
//   +0x1d4 TS::SceneLighting *scene        onAdd: ambient 0.7   +0x1d8 TS::Light *light  onAdd: directional (+0x44 = 1), intensity 1,1,1
//   +0x1dc float nearPlane 1.0   +0x1e0 float farPlane 1e7   +0x1e4 float fov 0.3   (the Tribes SV_DEFAULT_* constants, here members)
//   +0x1e8 Resource<TSShape> rsShape       +0x1ec char shapeName[0x51] (persisted)
//   +0x240 ESShapeInstance *instance  +0x244 bool ownsInstance   +0x248 Resource<TSShape> rsPad  +0x24c ESShapeInstance *padInstance  (herc_pad.dts)
//   +0x250 bool pad250 (ctor 1)   +0x254 float yaw (ctor pi; persisted)  +0x258 float camDist (0; onPreRender: projectionDistance + 2 * radius)  +0x25c float pitch (0; persisted)  +0x260 float dist (1.0; persisted)
//   +0x264 Point3F center (from the shape bounds)  +0x270 bool wantsFirstResponder (ctor 0)  +0x271 bool interactive (ctor 1)
//   +0x274 Point2I lastPt  +0x27c float savePitch  +0x280 float saveYaw  +0x284 float maxPitch 0.5  +0x288 float minPitch 0
//   +0x28c bool autoRotate (persisted, ctor 1)  +0x28d,+0x28e bool  +0x290 float rotateDelay 5.0  +0x294 float lastTime  +0x298 float rotatePeriod 0.7
//   +0x29c bool hasMarker  +0x2a0 Resource<GFXBitmapArray> markerBma (5 bitmaps, tag 0x29826)  +0x2a4 Point3F markerPos  +0x2b0 float markerTime
//   +0x2b4 int markerFrame  +0x2b8 int markerTicks  +0x2bc int markerTicksMax (1)  +0x2c0 float markerPeriod 0.1
// GuiVehicleView (RTTI 716 B, own file) adds +0x2c4 bool and +0x2c8 pointer; only declared by vehCustController_p.h.
#ifndef _GUISHAPEVIEW_P_H_
#define _GUISHAPEVIEW_P_H_

#include <g_surfac.h>
#include <g_font.h>
#include <g_bitmap.h>
#include <g_barray.h>
#include <ts_camera.h>
#include <ts_light.h>
#include <ts_pointArray.h>
#include "simResource.h"
#include "resManager.h"
#include "esShapeInstance.h"
#include "simGuiActiveCtrl.h"
#include "simGuiCanvas.h"
#include "console.h"
#include "inspect.h"

namespace SimGui
{

class GuiShapeView : public ActiveCtrl
{
private:
   typedef ActiveCtrl Parent;

public:
   TS::PerspectiveCamera *camera;        // +0x1bc
   TS::RenderContext context;            // +0x1c0
   TS::SceneLighting *scene;             // +0x1d4
   TS::Light *light;                     // +0x1d8
   float nearPlane;                      // +0x1dc
   float farPlane;                       // +0x1e0
   float fov;                            // +0x1e4
   Resource<TSShape> rsShape;            // +0x1e8
   char shapeName[0x51];                 // +0x1ec
   char pad23d[3];
   ESShapeInstance *instance;            // +0x240
   bool ownsInstance;                    // +0x244
   Resource<TSShape> rsPad;              // +0x248
   ESShapeInstance *padInstance;         // +0x24c
   bool pad250;                          // +0x250
   float yaw;                            // +0x254
   float camDist;                        // +0x258
   float pitch;                          // +0x25c
   float dist;                           // +0x260
   Point3F center;                       // +0x264
   bool wantsFirstResponder;             // +0x270
   bool interactive;                     // +0x271
   Point2I lastPt;                       // +0x274
   float savePitch;                      // +0x27c
   float saveYaw;                        // +0x280
   float maxPitch;                       // +0x284
   float minPitch;                       // +0x288
   bool autoRotate;                      // +0x28c
   bool autoRun;                         // +0x28d
   bool autoWait;                        // +0x28e
   float rotateDelay;                    // +0x290
   float lastTime;                       // +0x294
   float rotatePeriod;                   // +0x298
   bool hasMarker;                       // +0x29c
   Resource<GFXBitmapArray> markerBma;   // +0x2a0
   Point3F markerPos;                    // +0x2a4
   float markerTime;                     // +0x2b0
   int markerFrame;                      // +0x2b4
   int markerTicks;                      // +0x2b8
   int markerTicksMax;                   // +0x2bc
   float markerPeriod;                   // +0x2c0

   GuiShapeView();                       // 0x4eac30
   virtual bool onAdd();                 // slot 13, 0x4ead94
   virtual void onRemove();              // slot 14, 0x4eb4ac
   void loadMarkerBitmaps(Int32 tag);    // 0x4eb570
   void loadShape(const char *name);     // 0x4eb630
   virtual void setVisible(bool v);      // slot 39, 0x4eb7b0
   virtual void onPreRender();           // slot 43, 0x4eb7e0
   void setMarker(Point3F *pos);         // 0x4ebc54
   virtual void onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect);   // slot 30, 0x4ebd6c
   void drawBox(Box3F *box, int color);   // 0x4ed094 (GUESS 0.3: the bounding box as 12 lines; the first argument of the retail call is this)
   virtual void onMouseDown(const Event &event);     // slot 54, 0x4ed344
   virtual void onMouseUp(const Event &event);       // slot 55, 0x4ed38c
   virtual void onMouseDragged(const Event &event);  // slot 56, 0x4ed3b4
   virtual void onKeyDown(const Event &event);       // slot 59, 0x4ed494
   virtual void onKeyRepeat(const Event &event);     // slot 62, 0x4ed474
   void setAngles(float yaw, float pitch);           // 0x4ed540
   virtual void inspectRead(Inspect *insp);          // slot 11, 0x4ed5d8
   virtual void inspectWrite(Inspect *insp);         // slot 12, 0x4ed67c
   virtual bool becomeFirstResponder();              // slot 61, 0x4edbb8
   DECLARE_PERSISTENT(GuiShapeView);
   Persistent::Base::Error write( StreamIO &sio, int, int );   // slot 1, 0x4ed76c
   Persistent::Base::Error read( StreamIO &sio, int, int );    // slot 0, 0x4ed814
};

};

#endif //_GUISHAPEVIEW_P_H_
