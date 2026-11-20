// Twin job job07: guessed reconstructions. All class names carry a _g suffix and all names are guesses.
// Minimal declarations only: members at the retail offsets, padding between them.

struct SimManager_g;
struct PacketStream_g;
struct SimEvent_g;
struct SimObject_g;

// StreamIO virtuals: write(int,const void*) at slot 6 (0x18), read(int,void*) at slot 7 (0x1c).
struct BitStream_g
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual int write(int size, const void *d);
   virtual int read(int size, void *d);
   int write(int v) { return write(sizeof(int), &v); }
   int write(float v) { return write(sizeof(float), &v); }
   int read(int *v) { return read(sizeof(int), v); }
   int read(float *v) { return read(sizeof(float), v); }
};

struct SimEvent_g
{
   virtual void pack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
   virtual void unpack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
   int type;                 // +4
   char _pad[0x18];
};

// 0x4616dc
struct SplineUpdateEvent_g : SimEvent_g
{
   int field20;              // +0x20
   void pack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
   void unpack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
};
void SplineUpdateEvent_g::pack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs)
{
   SimEvent_g::pack(manager, ps, bs);
   bs->write(field20);
}

// 0x461714
void SplineUpdateEvent_g::unpack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs)
{
   SimEvent_g::unpack(manager, ps, bs);
   bs->read(&field20);
}

// 0x49a170
struct Point2F_g { float x; float y; };
struct WeaponArrayMountEvent_g : SimEvent_g
{
   Point2F_g offset;         // +0x20
   void pack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs);
};
void WeaponArrayMountEvent_g::pack(SimManager_g *manager, PacketStream_g *ps, BitStream_g *bs)
{
   bs->write(offset.x);
   bs->write(offset.y);
}

// 0x49a5f0
struct CMDConsumer_g;
void vecGrow_g(int *size, int newSize);
struct CMDConsumerVec_g   // at this+4; count is 1-based: data[count-1] is the newest entry
{
   int count;               // +0
   int capacity;            // +4
   int _pad;                // +8
   CMDConsumer_g **data;    // +0xc
};
struct CMDConsole_g
{
   char _pad0[4];
   CMDConsumerVec_g consumerList;   // +4
   void addConsumer(CMDConsumer_g *consumer);
};
void CMDConsole_g::addConsumer(CMDConsumer_g *consumer)
{
   CMDConsumerVec_g *vec = &consumerList;
   int *count = &vec->count;
   *count = *count + 1;
   if (vec->capacity < *count)
      vecGrow_g(count, *count);
   vec->data[*count - 1] = consumer;
}

// 0x4add14 (DropPod dtor in Ghidra). Base object and member array at 0x58.
struct SimObject_g
{
   virtual ~SimObject_g();
   virtual void s1();
   virtual void s2();
   virtual void s3();
   virtual void s4();
   virtual void s5();
   virtual void s6();
   virtual void s7();
   virtual void s8();
   virtual void s9();
   virtual void s10();
   virtual void s11();
   virtual void s12();
   virtual void vfunc_13();
   char _pad[0x54];
   void onDeleteNotify(SimObject_g *obj);
   void processEvent(const SimEvent_g *event);
   void addToSet(int group);
   void onAdd();
};

struct DropElem_g
{
   int v[4];
   virtual ~DropElem_g();
};

struct DropPod_g : SimObject_g
{
   DropElem_g elems[2];      // +0x58
   char _pad2[0x90 - 0x58 - 2 * sizeof(DropElem_g)];
   SimObject_g *polledSet;   // +0x90
   virtual ~DropPod_g();
   void onTrigger_g();
   void processEvent(const SimEvent_g *event);
   void onDeleteNotify(SimObject_g *obj);
};
DropPod_g::~DropPod_g()
{
}

// 0x4ae19c
void DropPod_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x40a:
         onTrigger_g();
         return;
   }
   SimObject_g::processEvent(event);
}

// 0x4adfbc
void DropPod_g::onDeleteNotify(SimObject_g *obj)
{
   if (obj == polledSet)
      polledSet = 0;
   SimObject_g::onDeleteNotify(obj);
}

// 0x47a850 (SimSoundSource dtor). Resource at 0x138, collision image member at 0x140.
struct Resource_g
{
   char _pad[0x40];
   void *manager;
};
void ResourceManager_unlock_g(void *mgr, Resource_g *res, int flags);
struct CollisionImage_g
{
   virtual ~CollisionImage_g();
   int data;
};
struct SimSoundSource_g : SimObject_g
{
   char _pad3[0x138 - 0x58];
   Resource_g *res;          // +0x138
   CollisionImage_g image;   // +0x140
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
struct GLVariable_g
{
   void (__stdcall *glAccum)(unsigned int op, float value);
};
extern GLVariable_g GLV_g;
void __stdcall glAccum_g(unsigned int op, float value)
{
   GLV_g.glAccum(op, value);
}

// 0x626e3c
struct ColorF_g { float red; float green; float blue; };
struct Surface_g
{
   char _pad[0x7c];
   ColorF_g alphaColor;      // +0x7c
   float alphaBlend;         // +0x88
   void setSurfaceAlphaBlend(ColorF_g *color, float alpha);
};
void Surface_g::setSurfaceAlphaBlend(ColorF_g *color, float alpha)
{
   alphaColor = *color;
   alphaBlend = alpha;
}

// 0x500538 and 0x50050c (TSControl inspect). Bool at +0x1bc.
struct Inspect_g
{
   void _write(int type, int des, int size, const void *val);
   void _read(int type, int des, int size, void *val);
};
struct ActiveCtrl_g
{
   virtual void inspectWrite(Inspect_g *insp);
   virtual void inspectRead(Inspect_g *insp);
   char _pad[0x1bc - 4];
};
struct TSControl_g : ActiveCtrl_g
{
   bool produce3DMouseEvents; // +0x1bc
   void inspectWrite(Inspect_g *insp);
   void inspectRead(Inspect_g *insp);
};
void TSControl_g::inspectWrite(Inspect_g *insp)
{
   ActiveCtrl_g::inspectWrite(insp);
   bool tmp = produce3DMouseEvents;
   insp->_write(5, 0x62251, 1, &tmp);
}
void TSControl_g::inspectRead(Inspect_g *insp)
{
   ActiveCtrl_g::inspectRead(insp);
   void *val = &produce3DMouseEvents;
   insp->_read(5, 0x62251, 1, val);
}

// 0x4657bc, 0x465818, 0x484658 (BayWatch handlers)
void __stdcall DebugBreak(void);
void unk_465738_g(void);
struct BayWatch_g
{
   void onIDM_BW_DEBUG(void *hwnd, unsigned int msg);
   void onIDM_BW_UNK(void *hwnd, unsigned int msg);
   void onIDM_BW_COPY(void *hwnd, unsigned int msg);
};
void BayWatch_g::onIDM_BW_DEBUG(void *hwnd, unsigned int msg)
{
   DebugBreak();
}
void BayWatch_g::onIDM_BW_UNK(void *hwnd, unsigned int msg)
{
   unk_465738_g();
}
void BayWatch_g::onIDM_BW_COPY(void *hwnd, unsigned int msg)
{
}

// 0x466fd4 (HiresLightMap ctor)
struct HiresLightMap_g
{
   char _pad[0x18];
   unsigned char compression; // +0x18
   HiresLightMap_g();
   void init();
};
HiresLightMap_g::HiresLightMap_g()
{
   init();
   compression = 0;
}

// 0x58b0c0, 0x58b0f0, 0x58b0a8, 0x58b0dc (SimActionHandler)
struct SimQuery_g { int type; };
struct SimInputPriorityQuery_g : SimQuery_g { int priority; };
struct SimActionHandler_g : SimObject_g
{
   void clearNotifies_g(SimObject_g *obj);
   void onDeleteNotify(SimObject_g *obj);
   bool processQuery(SimQuery_g *query);
   void onAdd();
   bool processEvent(const SimEvent_g *event);
   bool handleFrameEnd_g();
};
void SimActionHandler_g::onDeleteNotify(SimObject_g *obj)
{
   clearNotifies_g(obj);
   SimObject_g::onDeleteNotify(obj);
}
bool SimActionHandler_g::processQuery(SimQuery_g *query)
{
   if (query->type == 0x409)
   {
      SimInputPriorityQuery_g *q = (SimInputPriorityQuery_g *)query;
      q->priority = 2000;
      return true;
   }
   return false;
}
void SimActionHandler_g::onAdd()
{
   addToSet(0x19);
   SimObject_g::onAdd();
}
bool SimActionHandler_g::processEvent(const SimEvent_g *event)
{
   int type = event->type;
   if (type == 0x416)
      return handleFrameEnd_g();
   return false;
}
