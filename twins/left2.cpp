class ResourceManager;
class Resource { public: char _pad[0x40]; ResourceManager* manager; };
class ResourceManager { public: void unlock(Resource* res, int flag); };
class SimCollisionImage { public: void reset(int); ~SimCollisionImage() {} char _p[8]; };
class ResHandle { public: Resource* r; ~ResHandle() { if (r) { r->manager->unlock(r, 0); r = 0; } } };

class WpBase { public: ~WpBase(); char _p[0xec]; };
class WpSub { public: ~WpSub() {} char c; };

class SimCameraWaypoint : public WpBase {
public:
   WpSub sub;
   char _pad2[0x138 - 0xec - 1];
   ResHandle resource;
   char _pad3[0x140 - 0x13c];
   SimCollisionImage collision;
   ~SimCameraWaypoint();
};

SimCameraWaypoint::~SimCameraWaypoint()
{
   collision.reset(0);
}

// ---- EditNet::removeNode 0x4ac80c
class EditNode;
void __cdecl detachEditNode(EditNode*);
void* __cdecl move_mem(void* dst, const void* src, int n);
template <class T> class Vec {
public:
   int size;
   char _p[8];
   T* data;
   T* begin() { return data; }
   T* end() { return data + size; }
   void erase(T* it) {
      char* d = (char*)data;
      int i = ((char*)it - d) / 4;
      int n = (size - i - 1) * sizeof(T);
      move_mem(d + i * 4, d + i * 4 + 4, n);
      if (size > 0) size--;
   }
};
class EditNet {
public:
   char _pad[0x754];
   Vec<EditNode*> nodeList;
   void removeNode(EditNode* en);
};
void EditNet::removeNode(EditNode* en)
{
   for (EditNode** itr = nodeList.begin(); itr != nodeList.end(); itr++)
      if (*itr == en) {
         detachEditNode(en);
         nodeList.erase(itr);
         break;
      }
}

// ---- SimCameraOrbit::~SimCameraOrbit 0x404988
class OrbColl { public: ~OrbColl(); char _p[12]; };
class OrbBase0 { public: virtual ~OrbBase0(); };
class OrbBase { public: virtual ~OrbBase(); char _p[0x1fc]; };
class SimCameraOrbit : public OrbBase, public OrbColl {
public:
   char _pad2[0x420 - 0x200 - 12];
   ResHandle resource;
   virtual ~SimCameraOrbit();
};
SimCameraOrbit::~SimCameraOrbit()
{
}

// ---- SimCollisionTS3Image ctor 0x4fc40c
class TS3A { public: virtual void a0(); char _p[0x68]; };
class TS3B { public: virtual void b0(); char _p[0x2140 - 4]; };
class TS3Base : public TS3A, public TS3B { public: TS3Base(); };
class TS3Handle { public: int v; TS3Handle() { v = 0; } };
class SimCollisionTS3Image : public TS3Base {
public:
   SimCollisionTS3Image();
   int f21ac;
   char _p1[0x21c4 - 0x21b0];
   int f21c4;
   char f21c8;
   char _p2[0x221c - 0x21c9];
   TS3Handle h;
   int f2220;
   virtual void a0();
   virtual void b0();
};
SimCollisionTS3Image::SimCollisionTS3Image()
{
   f21ac = 3;
   f21c4 = 0;
   f21c8 = 0;
   f2220 = -3;
}
void SimCollisionTS3Image::a0() {}
void SimCollisionTS3Image::b0() {}

// ---- SimTerrainSky callFirst/callSecond 0x4faedc 0x4faec8
class SimSky { public: void onFirst(); void onSecond(); };
struct SkyH { SimSky* p; SimSky* get() { return p; } };
class SimTerrainSky {
public:
   char _pad[0x1ac];
   SkyH sky;
   void callFirst();
   void callSecond();
};
void SimTerrainSky::callFirst() { if (sky.get()) sky.get()->onFirst(); }
void SimTerrainSky::callSecond() { if (sky.get()) sky.get()->onSecond(); }

// ---- ShapeGroupRep write/read 0x44fbb4 0x44fb90
class StreamIO { public: int _v; };
class SimShapeBase { public: virtual int write(StreamIO& sio, int a, int b); virtual int read(StreamIO& sio, int a, int b); };
class ShapeGroupRep : public SimShapeBase {
public:
   int write(StreamIO& sio, int a, int b);
   int read(StreamIO& sio, int a, int b);
};
int ShapeGroupRep::write(StreamIO& sio, int a, int b) { register StreamIO* s = &sio; register int x = a; register int y = b; return SimShapeBase::write(*s, x, y); }
int ShapeGroupRep::read(StreamIO& sio, int a, int b) { return SimShapeBase::read(sio, a, b); }

// ---- FileRStream ctor 0x50b8a0
class FRA { public: virtual void a0(); char _p[0x68]; };
class FRB { public: virtual void b0(); char _p[0x140]; };
class FRBase : public FRA, public FRB { public: FRBase(); };
class FileRStream : public FRBase {
public:
   FileRStream();
   int f1b0;
   char f1b4;
   char _p2[0x278 - 0x1b5];
   int f278;
   virtual void a0();
   virtual void b0();
};
FileRStream::FileRStream() { f1b0 = 0x224d6; f1b4 = 1; f278 = 0; }
void FileRStream::a0() {}
void FileRStream::b0() {}

// ---- HudMtr dtor 0x45b6c0 / 0x45b1bc
class HCtrl { public: virtual ~HCtrl(); char _p[0x68]; };
class HMember { public: ~HMember(); char _p[0x10]; };
class HElem { public: ~HElem() {} char _p[0x28]; };
class HudMtrCtrl : public HCtrl {
public:
   char _pad[0x238 - 0x6c];
   HMember m;
   HElem arr[2];
   ~HudMtrCtrl();
};
HudMtrCtrl::~HudMtrCtrl() {}

// ---- PaletteCtrl::read 0x4dbf80
class PStreamIO {
public:
   virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
   virtual void v4(); virtual void v5(); virtual void v6();
   virtual void read(int size, void* p);
   void read(int* p) { read(4, p); }
};
int PalParentRead(void* self, PStreamIO* sio, int version, int user);
class PaletteCtrl {
public:
   char _pad[0x2e0];
   int palA; int palB;
   int read(PStreamIO* sio, int version, int user);
};
int PaletteCtrl::read(PStreamIO* sio, int version, int user)
{
   sio->read(&palA);
   sio->read(&palB);
   return PalParentRead(this, sio, version, user);
}

// ---- ComboPopUp::onRender 0x4f52f4
class GFXSurface;
struct Point2I { int x; int y; Point2I() {} Point2I(const Point2I& p) { x = p.x; y = p.y; } };
struct Box2I { Point2I a; Point2I b; };
class ComboCtrlBase { public: void renderChildControls(GFXSurface* sfc, Point2I offset, const Box2I& updateRect); };
class ComboPopUp : public ComboCtrlBase {
public:
   void onRender(GFXSurface* sfc, Point2I offset, const Box2I& updateRect);
};
void ComboPopUp::onRender(GFXSurface* sfc, Point2I offset, const Box2I& updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}

// ---- DustManager processEvent/processQuery 0x45c3bc 0x45c3a8
struct DEvent { int _vp; int type; };
struct DQuery { int type; };
class DustManager {
public:
   bool onFrame(const DEvent* e);
   bool onInput(DQuery* q);
   bool processEvent(const DEvent* event);
   bool processQuery(DQuery* query);
};
bool DustManager::processEvent(const DEvent* event)
{
   switch (event->type) {
      case 0x40a: return onFrame(event);
   }
   return false;
}
bool DustManager::processQuery(DQuery* query)
{
   switch (query->type) {
      case 0x402: return onInput(query);
   }
   return false;
}

// ---- ESBeam vfunc 23 0x493fe8
struct ESFlags {
   int bits;
   bool test(int m) const { int v = bits; return (v & m) != 0; }
};
struct ESObj {
   char _pad0[0x3c]; int field3c; char _pad1[0x48 - 0x40]; ESFlags flags;
   bool ownedBy(int id) const { return field3c == id; }
};
struct ESBeam {
   char _pad[0x9c];
   int field9c;
   float slot23(ESObj** pp, int a);
};
float ESBeam::slot23(ESObj** pp, int a)
{
   ESObj* o = *pp;
   float r = 0.5f;
   if (o->flags.test(0x200))
      if (o->ownedBy(field9c))
         r = 1.0f;
   return r;
}

// ---- forwarders via free parent function (ShapeGroupRep alt)
int SimShapeGroupRep_write_f(void* self, StreamIO& sio, int a, int b);
int SimShapeGroupRep_read_f(void* self, StreamIO& sio, int a, int b);
class ShapeGroupRep2 {
public:
   int write(StreamIO& sio, int a, int b);
   int read(StreamIO& sio, int a, int b);
};
inline int fwdw(void* self, StreamIO& sio, int a, int b) { return SimShapeGroupRep_write_f(self, sio, a, b); }
int ShapeGroupRep2::write(StreamIO& sio, int a, int b) { return fwdw(this, sio, a, b); }
int ShapeGroupRep2::read(StreamIO& sio, int a, int b) { return SimShapeGroupRep_read_f(this, sio, a, b); }

// ---- BlockStream ctor 0x4e250c
class BSA { public: virtual void a0(); char _p[0x68]; };
class BSB { public: virtual void b0(); char _p[0x13c]; };
class BSBase : public BSA, public BSB { public: BSBase(); };
class BlockStream : public BSBase {
public:
   BlockStream();
   int f1ac;
   char _p2[0x1b4 - 0x1b0];
   int f1b4;
   int f1b8;
   virtual void a0();
   virtual void b0();
};
BlockStream::BlockStream() { f1ac = 0; f1b8 = 0; f1b4 = 0; }
void BlockStream::a0() {}
void BlockStream::b0() {}

void fatalMsg(const char*);
// ---- CSDelegate 0x66c734 0x66da7c
class CMDConsole { public: static CMDConsole* getLocked(); void dbprintf(int level, const char* fmt, ...); };
struct GameInfo { char _pad[0x108]; int field108; };
class CSDelegate {
public:
   void onConnectionRejected(int a, int b, int c);
   int getGameInfo(GameInfo* info, int x);
};
void CSDelegate::onConnectionRejected(int a, int b, int c)
{
   CMDConsole* con = CMDConsole::getLocked();
   con->dbprintf(2, "Connection rejected: %d", b);
}
int CSDelegate::getGameInfo(GameInfo* info, int x)
{
   info->field108 = 0;
   x = 0;
   return 0;
}

// ---- ArrayCtrl::onKeyRepeat 0x5c9940
struct KEvent { int k; };
class KResp { public: virtual void r0(); char _p[0x10]; };
class KRoot { public: char _p[0x268]; KResp* first; KResp* getFirstResponder() const { return first; } };
class KCtrlA {
public:
   virtual void v0();
   virtual void v1();
   virtual void v2();
   virtual void v3();
   virtual void v4();
   virtual void v5();
   virtual void v6();
   virtual void v7();
   virtual void v8();
   virtual void v9();
   virtual void v10();
   virtual void v11();
   virtual void v12();
   virtual void v13();
   virtual void v14();
   virtual void v15();
   virtual void v16();
   virtual void v17();
   virtual void v18();
   virtual void v19();
   virtual void v20();
   virtual void v21();
   virtual void v22();
   virtual void v23();
   virtual void v24();
   virtual void v25();
   virtual void v26();
   virtual void v27();
   virtual void v28();
   virtual void v29();
   virtual void v30();
   virtual void v31();
   virtual void v32();
   virtual void v33();
   virtual void v34();
   virtual void v35();
   virtual void v36();
   virtual void v37();
   virtual void v38();
   virtual void v39();
   virtual void v40();
   virtual void v41();
   virtual void v42();
   virtual void v43();
   virtual void v44();
   virtual void v45();
   virtual void v46();
   virtual void v47();
   virtual void v48();
   virtual void v49();
   virtual void v50();
   virtual void v51();
   virtual void v52();
   virtual void v53();
   virtual void v54();
   virtual void onKeyDown(const KEvent& e);
   char _p0[0x68];
};
class ArrayCtrl : public KCtrlA, public KResp {
public:
   KRoot* root;
   void onKeyRepeat(const KEvent& e);
};
void ArrayCtrl::onKeyRepeat(const KEvent& e)
{
   if (root->getFirstResponder() == this)
      onKeyDown(e);
}

// ---- Herc vfunc 68 0x49c490
struct P3F { float x, y, z; };
inline P3F copyP(const P3F& r) { return r; }
struct PosHolder { P3F v; };
class HercV {
public:
   char _pad[0x444];
   PosHolder pos;
   P3F getPos() const { return copyP(pos.v); }
   float getZ();
};
float HercV::getZ() { return getPos().z; }

// ---- SimMovingInterior::onSimTimerEvent 0x49be10 / 0x430318
struct STimerEvent { char _p[0x20]; int timerId; };
class SimIntBase { public: bool onSimTimerEvent(const STimerEvent* e); };
class SimMovingInterior : public SimIntBase {
public:
   void updateMoveState(const STimerEvent* e);
   bool onSimTimerEvent(const STimerEvent* e);
};
bool SimMovingInterior::onSimTimerEvent(const STimerEvent* e)
{
   switch (e->timerId) {
      case 1:
         updateMoveState(e);
         break;
      default:
         return SimIntBase::onSimTimerEvent(e);
   }
   return true;
}

// ---- ProgressCtrl ctor 0x507f20
class PGA { public: virtual void a0(); char _p[0x68]; };
class PGB { public: virtual void b0(); char _p[0x150 - 4]; };
class PGBase : public PGA, public PGB { public: PGBase(); };
struct PGInt { int v; PGInt() { v = 0; } };
class ProgressCtrl : public PGBase {
public:
   ProgressCtrl();
   PGInt m1bc;
   PGInt m1c0;
   int f1c4;
   int f1c8;
   virtual void a0();
   virtual void b0();
};
ProgressCtrl::ProgressCtrl() { f1c4 = 0; f1c8 = 0; }
void ProgressCtrl::a0() {}
void ProgressCtrl::b0() {}

// ---- ToolPlugin ListBox::addItem 0x5a3df0, EditBox::setTexts 0x5a3a94
template <class T> class Vec2 {
public:
   int size;
   int maxSize;
   int _p;
   T* data;
   void grow(int n);
   void push_back(const T& t) {
      size = size + 1;
      if (maxSize < size)
         grow(size);
      data[size - 1] = t;
   }
};
class ListBox {
public:
   char _pad[0x13c];
   Vec2<void*> items;
   void addItem(void* item);
};
void ListBox::addItem(void* item) { items.push_back(item); }

class BaseBox { public: void setTexts(); };
class EditBox : public BaseBox {
public:
   char _pad[0x138];
   int value;
   void setValue(int v) { value = v; }
   void setTexts(int a, int b, int c);
};
void EditBox::setTexts(int a, int b, int c) { setValue(c); BaseBox::setTexts(); }

// ---- SimCameraEasy::processQuery 0x4095a8
struct CQuery { int type; };
class SimCameraEasy {
public:
   bool onA(CQuery* q);
   bool onB(CQuery* q);
   bool processQuery(CQuery* q);
};
bool SimCameraEasy::processQuery(CQuery* q)
{
   switch (q->type) {
      case 0x400: return onA(q);
      case 0x401: return onB(q);
      default: return false;
   }
}

// ---- GFXPalette 0x40a1ac
void* __cdecl memset_(void* p, int v, int n);
class GFXPal2 {
public:
   char _p0[0x4c];
   int f4c;
   char _p1[0xdc - 0x50];
   char block[0x28];
   void clearInfo();
};
void GFXPal2::clearInfo()
{
   memset_(block, 0, 0x28);
   f4c = 0;
}

// ---- ESBeam processEvent/processQuery 0x493170 0x4933b0
struct EEvent { int _vp; int type; };
class ESBase { public: bool processEvent(const EEvent* e); bool processQuery(CQuery* q); };
class ESBeam2 : public ESBase {
public:
   bool onA(const EEvent* e);
   bool onB(const EEvent* e);
   bool onQ(CQuery* q);
   bool processEvent(const EEvent* e);
   bool processQuery(CQuery* q);
};
bool ESBeam2::processEvent(const EEvent* e)
{
   switch (e->type) {
      case 0x40a: return onB(e);
      case 0x401: return onA(e);
   }
   return ESBase::processEvent(e);
}
bool ESBeam2::processQuery(CQuery* q)
{
   switch (q->type) {
      case 0x402: return onQ(q);
   }
   return ESBase::processQuery(q);
}

// ---- SimSoundCockpit::processEvent 0x54ee30
struct SEvent { int _vp; int type; };
class SimSoundCockpit {
public:
   bool onFrameEnd(const SEvent* e);
   bool processEvent(const SEvent* e);
};
bool SimSoundCockpit::processEvent(const SEvent* e)
{
   switch (e->type) {
      case 0x420: return onFrameEnd(e);
   }
   return false;
}

// ---- 0x4c4fb0 ctor
void HBaseInit(void* p);
class HBase { public: char _p[0x304]; };
class HostChanged : public HBase {
public:
   void init();
   char _p1[0x314 - 0x304]; int f314; char _p2[0x324 - 0x318]; int f324;
};
void HostChanged::init() { HBaseInit(this); *(int*)((char*)this + 0x304) = 0; f314 = 0; f324 = 0; }

// ---- SimExplosionTable ctor 0x557d4c
class SimObjectB { public: SimObjectB(); virtual void v0(); char _p[0x38]; };
class SubTab { public: SubTab(short n); ~SubTab(); char _p[0x20]; };
class SimExplosionTable : public SimObjectB {
public:
   SimExplosionTable();
   int f3c;
   char _p1[0x4c - 0x40];
   SubTab tab;
   virtual void v0();
};
SimExplosionTable::SimExplosionTable() : tab(5) { f3c = 0x286; }
void SimExplosionTable::v0() {}

// ---- GuiCanvas::onActivate 0x4bec80
void __cdecl canvasActivate(int a);
class GuiCanvas { public: void onActivate(int a); };
void GuiCanvas::onActivate(int a) { canvasActivate(a); }

// ---- 0x407854 dynamic_cast
class DCBase { public: virtual void v0(); };
class DCTarget : public DCBase { public: virtual void t0(); };
class DCHolder {
public:
   virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
   virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
   virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
   virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
   virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
   virtual void s25();
   virtual DCBase* getObj();
   DCTarget* castObj();
};
DCTarget* DCHolder::castObj() { DCBase* o = getObj(); DCTarget* r; if (o) r = dynamic_cast<DCTarget*>(o); else r = 0; return r; }

// ---- IRCClient::_sendf 0x48cf30
struct VLocal { int a, b, c; };
void __cdecl fmtHelper(void* p1, void* p2, VLocal* out);
class IRCClient2 {
public:
   void sendv(VLocal* v, VLocal* w, int c);
   void sendf(void* p1, void* p2, int c);
};
void IRCClient2::sendf(void* p1, void* p2, int c)
{
   VLocal local;
   fmtHelper(p1, p2, &local);
   sendv(&local, &local, c);
}
