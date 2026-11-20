class CMDConsole {
public:
   void printf(const char* fmt, ...);
   void addCommand(int id, const char* name, void* obj, int flag);
};

class InputConfigPlugin {
public:
   char _pad[8];
   CMDConsole* console;
   void init();
};

void InputConfigPlugin::init()
{
   console->printf("icPlugin");
   console->addCommand(0, "icDefaultButtonAction", this, 0);
   console->addCommand(1, "icDefaultAxialAction", this, 0);
   console->addCommand(2, "icEchoDefaultActionTable", this, 0);
   console->addCommand(3, "icNewActionMapType", this, 0);
   console->addCommand(4, "icActionAllowed", this, 0);
}

class ResourceManager;

class Resource {
public:
   char _pad[0x40];
   ResourceManager* manager;
};

class ResourceManager {
public:
   void unlock(Resource* res, int flag);
};

class SimCollisionImage {
public:
   void reset(int flag);
};

class SimCameraBase {
public:
   ~SimCameraBase();
};

class SimCameraSub {
public:
   ~SimCameraSub() {}
};

class SimCameraWaypoint : public SimCameraBase {
public:
   char _pad[0xec - 4];
   SimCameraSub sub;
   char _pad2[0x138 - 0xec - 1];
   Resource* resource;
   char _pad3[0x140 - 0x13c];
   SimCollisionImage collision;
   virtual ~SimCameraWaypoint();
};

SimCameraWaypoint::~SimCameraWaypoint()
{
   collision.reset(0);
   if (resource) {
      resource->manager->unlock(resource, 0);
      resource = 0;
   }
   SimCameraBase::~SimCameraBase();
}

class SimEvent {
public:
   char _pad[4];
   int type;
};

class SimObjectBase {
public:
   void processEvent(const SimEvent* event);
};

class SimCameraPathRep : public SimObjectBase {
public:
   void fire_cameraWaypoint();
   void processEvent(const SimEvent* event);
};

void SimCameraPathRep::processEvent(const SimEvent* event)
{
   switch (event->type) {
   case 0x473:
      fire_cameraWaypoint();
      return;
   }
   SimObjectBase::processEvent(event);
}

class ScopeObj {
public:
   char _pad[0xb4];
   float radius;
};

class ScopeOwner {
public:
   ScopeObj* sky;
   char _pad[0x18 - 4];
   float visibleDist;
   float getScope(ScopeObj** ref);
};

float ScopeOwner::getScope(ScopeObj** ref)
{
   float k = 1.1f;
   float t = *ref ? (*ref)->radius : 0.0f;
   float dist = k * t;
   if (visibleDist > sky->radius) {
      float x = (visibleDist / sky->radius - 1.0f) * 2.0f;
      dist = (x * x + 1.0f) * dist;
   }
   return dist;
}

class GuiBase {
public:
   GuiBase();
   char _pad[0x6c];
};

class GFXCDSSurface : public GuiBase {
public:
   GFXCDSSurface();
   char _p0[0x84 - 0x6c];
   int f84;
   char _p1[0x1c0 - 0x88];
   int f1c0;
   int f1c4;
   char _p2[0x2e4 - 0x1c8];
   int f2e4;
   char _p3[0x2f0 - 0x2e8];
   int f2f0[2];
   char _p4[0x2fc - 0x2f8];
   int f2fc;
   char _p5[0x328 - 0x300];
   char f328;
   char _p6[0x33c - 0x329];
   const char* f33c;
   char _p7[0x360 - 0x340];
   int f360;
};

GFXCDSSurface::GFXCDSSurface()
{
   *(int*)this = 0x6d7e80;
   *(int*)((char*)this + 0x6c) = 0x6d7fac;
   f2e4 = 3;
   int* pair = f2f0;
   pair[0] = 1;
   pair[1] = 0;
   f1c0 = 0x251de;
   f1c4 = 0x251df;
   f2fc = 0;
   f33c = "GFLPlayerList";
   f84 = 0x230ff;
   f328 = 0;
   f360 = 0;
}

#include <tVector.h>

class EditNode {
public:
   void detach();
};

void __cdecl detachEditNode(EditNode* en);

class EditNet {
public:
   char _pad[0x754];
   Vector<EditNode*> nodeList;
   void removeNode(EditNode* en);
};

void EditNet::removeNode(EditNode* en)
{
   for (Vector<EditNode*>::iterator itr = nodeList.begin(); itr != nodeList.end(); itr++)
      if (*itr == en) {
         detachEditNode(en);
         nodeList.erase(itr);
         break;
      }
}

class StreamIO {
public:
   virtual void v0();
   virtual void v1();
   virtual void v2();
   virtual void v3();
   virtual void v4();
   virtual void v5();
   virtual void write(int size, const void* p);
   virtual void read(int size, void* p);
};

class GuiContainer {
public:
   int read(StreamIO& sio, int version, int user);
   int write(StreamIO& sio, int version, int user);
   char _pad[0x2e0];
};

class GuiCompList : public GuiContainer {
public:
   int read(StreamIO& sio, int version, int user);
   int write(StreamIO& sio, int version, int user);
   int bmaTag[2];
};

int GuiCompList::read(StreamIO& sio, int version, int user)
{
   sio.read(sizeof(bmaTag), &bmaTag);
   return GuiContainer::read(sio, version, user);
}

int GuiCompList::write(StreamIO& sio, int version, int user)
{
   sio.write(sizeof(bmaTag), &bmaTag);
   return GuiContainer::write(sio, version, user);
}

class SimNetObject {
public:
   ~SimNetObject();
};

class SimCameraOrbit : public SimNetObject {
public:
   char _pad[0x200 - 4];
   SimCollisionImage collision;
   char _pad2[0x420 - 0x204];
   Resource* resource;
   ~SimCameraOrbit();
};

SimCameraOrbit::~SimCameraOrbit()
{
   Resource** slot = &resource;
   if (*slot) {
      (*slot)->manager->unlock(*slot, 0);
      *slot = 0;
   }
   collision.reset(0);
   SimNetObject::~SimNetObject();
}

struct SimXform {
   int m[13];
};

class SimImageTransformQuery {
public:
   int _head;
   SimXform transform;
};

class SimMarker {
public:
   char _pad[0x94];
   SimXform xform;
   const SimXform& getTransform() const { return xform; }
   bool onSimImageTransformQuery(SimImageTransformQuery* query);
};

bool SimMarker::onSimImageTransformQuery(SimImageTransformQuery* query)
{
   query->transform = getTransform();
   return true;
}

class TS3Base {
public:
   TS3Base();
   char _pad[0x6c];
};

class SimCollisionTS3Image : public TS3Base {
public:
   SimCollisionTS3Image();
   char _p0[0x21ac - 0x6c];
   int f21ac;
   char _p1[0x21c4 - 0x21b0];
   int f21c4;
   char f21c8;
   char _p2[0x221c - 0x21c9];
   int f221c;
   int f2220;
};

SimCollisionTS3Image::SimCollisionTS3Image()
{
   *(int*)this = 0x6da6b0;
   *(int*)((char*)this + 0x6c) = 0x6da788;
   *(int*)((char*)this + 0x221c) = 0;
   f21ac = 3;
   f21c4 = 0;
   f21c8 = 0;
   f2220 = 0xfffffffd;
}

class SimSky {
public:
   void onFirst();
   void onSecond();
};

class SimTerrainSky {
public:
   char _pad[0x1ac];
   SimSky* sky;
   void callFirst();
   void callSecond();
};

void SimTerrainSky::callFirst()
{
   if (sky != 0)
      sky->onFirst();
}

void SimTerrainSky::callSecond()
{
   if (sky != 0)
      sky->onSecond();
}

float __stdcall clampedScale(float a, float b)
{
   if (b < -1.0f)
      return -a;
   if (b > 1.0f)
      return a;
   return b * a;
}

class SimObject;

class ObjectList {
public:
   void removeStable(SimObject* obj);
};

class VehicleBase {
public:
   void onDeleteNotify(SimObject* obj);
};

class SelectionSet : public VehicleBase {
public:
   char _pad[0xce4 - 1 - 4];
   ObjectList objectList;
   void onDeleteNotify(SimObject* obj);
};

void SelectionSet::onDeleteNotify(SimObject* obj)
{
   objectList.removeStable(obj);
   VehicleBase::onDeleteNotify(obj);
}

class SimTimerEvent {
public:
   char _pad[0x20];
   int timerId;
};

class SimMovingBase {
public:
   bool onSimTimerEvent(const SimTimerEvent* event);
};

class SimMovingInterior : public SimMovingBase {
public:
   void updateMoveState(const SimTimerEvent* event);
   bool onSimTimerEvent(const SimTimerEvent* event);
};

bool SimMovingInterior::onSimTimerEvent(const SimTimerEvent* event)
{
   switch (event->timerId) {
   case 1:
      updateMoveState(event);
      break;
   default:
      return SimMovingBase::onSimTimerEvent(event);
   }
   return true;
}

class SimShapeBase {
public:
   int write(StreamIO& sio, int a, int b);
   int read(StreamIO& sio, int a, int b);
   void _addObject();
};

class ShapeGroupRep : public SimShapeBase {
public:
   int write(StreamIO& sio, int a, int b);
   int read(StreamIO& sio, int a, int b);
   void _addObject();
   void _removeObject();
   void resetUpdateRegions();
};

int ShapeGroupRep::write(StreamIO& sio, int a, int b)
{
   int r = SimShapeBase::write(sio, a, b);
   return r;
}

int ShapeGroupRep::read(StreamIO& sio, int a, int b)
{
   int r = SimShapeBase::read(sio, a, b);
   return r;
}

void ShapeGroupRep::_addObject()
{
   SimShapeBase::_addObject();
   resetUpdateRegions();
}

void ShapeGroupRep::_removeObject()
{
   SimShapeBase::_addObject();
   resetUpdateRegions();
}
