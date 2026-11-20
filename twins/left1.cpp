// left1: sonnet pass
struct CMDConsumer_g;
struct CMDVec_g
{
   int element_count;
   int array_size;
   short block_size;
   short flags;
   CMDConsumer_g **array;
   bool resize(int);
   void increment() { if (++element_count > array_size) resize(element_count); }
   void push_back(CMDConsumer_g *const &x) { increment(); array[element_count - 1] = x; }
};
struct CMDConsole_g
{
   char _pad0[4];
   CMDVec_g consumerList;
   void addConsumer(CMDConsumer_g *consumer);
};
void CMDConsole_g::addConsumer(CMDConsumer_g *consumer)
{
   consumerList.push_back(consumer);
}

// 0x4add14
struct SimObject_g
{
   virtual ~SimObject_g();
   virtual void s1();
   char _pad[0x54];
};
struct DPVB_g { int x; };
struct DropElem_g : virtual DPVB_g
{
   int v[4];
   ~DropElem_g();
};
struct DropPod_g : SimObject_g
{
   DropElem_g elems;      // +0x58
   virtual ~DropPod_g();
};
DropPod_g::~DropPod_g()
{
}

// 0x47a850
struct Resource_g
{
   char _pad[0x40];
   void *manager;
};
void ResourceManager_unlock_g(void *mgr, Resource_g *res, int flags);
struct CollImg_g
{
   virtual ~CollImg_g();
   int data;
};
struct SSVB_g { int x; };
struct SSBase_g : virtual SSVB_g
{
   virtual ~SSBase_g();
   char _pad[0xe0];
};
struct SimSoundSource_g : SSBase_g
{
   char _pad3[0x138 - 0xec - 4];
   Resource_g *res;          // +0x138
   CollImg_g image;   // +0x140
   virtual ~SimSoundSource_g();
};
SimSoundSource_g::~SimSoundSource_g()
{
   if (res)
   {
      ResourceManager_unlock_g(res->manager, res, 0);
      res = 0;
   }
}

// 0x628544
struct PalEntry_g { unsigned char r, g, b, f; };
struct PalData_g { int _p; PalEntry_g colors[256]; };
extern void (__stdcall *glideClear_g)(unsigned int color, int a, int b);
struct GlideDev_g
{
   char _pad[0x30];
   PalData_g *palette;
   void clearToIndex(int index);
};
void GlideDev_g::clearToIndex(int index)
{
   unsigned int c;
   if (palette)
   {
      PalEntry_g e = palette->colors[index];
      c = (e.r << 16) | (e.g << 8) | e.b;
   }
   else
      c = 0;
   glideClear_g(c, 0, 0);
}

// 0x4657bc
struct Cam24_g
{
   char _pad[0x24];
   float f24;
   int calc(int n);
};
int _ftolx_g(float);
int Cam24_g::calc(int n)
{
   float d = 1.0f - f24;
   return (int)((n - 1) * d + 0.05f);
}

// 0x465818
void func465738_g(float a, float b);
void __stdcall f465818_g(float a)
{
   float t = 1.0f - a;
   func465738_g(t, -1.0f);
}

// 0x484658
struct Pt2_g { int x, y; };
float pointDist_g(const Pt2_g *a, const Pt2_g *b)
{
   int dx = a->x - b->x;
   int adx = dx > 0 ? dx : -dx;
   int dy = a->y - b->y;
   int ady = dy > 0 ? dy : -dy;
   int mn, mx;
   if (adx < ady) mn = adx; else mn = ady;
   mx = ady < adx ? adx : ady;
   return mn * 362.0f + (mx - mn) * 256.0f;
}

// 0x58b0dc
struct SimEvent_g { int _p; int type; };
struct SAH_g
{
   bool handleFrameEnd_g(const SimEvent_g *e);
   bool processEvent(const SimEvent_g *event);
};
bool SAH_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x416:
         return handleFrameEnd_g(event);
      default:
         return false;
   }
}

// 0x443c74, 0x47e534
float __stdcall wrapAngle_g(float a)
{
   if (a > 3.141592653589793)
      a -= 6.2831855f;
   else if (a < -3.141592653589793)
      a = 6.2831855f + a;
   return a;
}

// 0x446370
float __stdcall curve_g(float x, float p1, float p2, float p3, float p4)
{
   if (x <= p2)
   {
      if (x <= p4)
         return 0.5f;
      x = (p2 - x) / (p2 - p4);
   }
   else
   {
      if (x >= p3)
         return 0.5f;
      x = (x - p2) / (p3 - p2);
   }
   if (x <= p1)
      return 0.18f * x / p1;
   return (x - p1) / (1.0f - p1) * 0.32f + 0.18f;
}

// 0x5afa68
#include <math.h>
float __stdcall logScale_g(float x)
{
   if (x < 0.01f)
      x = 0.01f;
   float r = log(x) / log(2.0);
   return -r * 0.069;
}

// 0x517170
struct P3f_g
{
   float x, y, z;
   P3f_g &operator-=(const P3f_g &o) { (void)(x -= o.x), (void)(y -= o.y), (void)(z -= o.z); return *this; }
   P3f_g(const P3f_g &o) : x(o.x), y(o.y), z(o.z) {}
};
float m_Point3F_lenf_g(const P3f_g *p);
struct Target_g { char _pad[0xbc]; P3f_g pos; };
struct DistOwner_g
{
   char _pad[0x1ec];
   Target_g *target;
   float distanceTo(const P3f_g *p);
};
float DistOwner_g::distanceTo(const P3f_g *p)
{
   P3f_g v = *p;
   v -= target->pos;
   return m_Point3F_lenf_g(&v);
}

// 0x40fe7c
struct ConsoleP_g { void printf(const char *fmt, ...); };
extern ConsoleP_g *Console_g;
struct Dispatch_g
{
   void echoCall(int argc, const char **argv);
};
void Dispatch_g::echoCall(int argc, const char **argv)
{
   switch (argc)
   {
      case 1:
         Console_g->printf("%s", argv[0]);
         break;
      case 2:
         Console_g->printf("%s(%s);", argv[0], argv[1]);
         break;
      case 3:
         Console_g->printf("%s(%s, %s);", argv[0], argv[1], argv[2]);
         break;
      case 4:
         Console_g->printf("%s(%s, %s, %s);", argv[0], argv[1], argv[2], argv[3]);
         break;
   }
}
