// Twin job job08: guessed reconstructions. All class and function names are guesses.
// Minimal declarations only: members at the retail offsets, padding between them.

struct StreamIO_g
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual int write(int size, const void *d);   // slot 6 (0x18)
   virtual int read(int size, void *d);          // slot 7 (0x1c)
};

struct SimEvent_g { virtual void dummy(); int type; };   // type at +4
struct SimQuery_g { int type; };                          // type at +0
struct SimObject_g;
struct Event_g { int _opaque; };
struct GFXSurface_g;
struct Point2I_g { int x; int y; };
struct Box2I_g { int x; int y; int w; int h; };

// 0x50b8a0 (52 B): twin FileRStream ctor. Base at +0 (0x6c bytes), second base vptr at +0x6c.
struct Stream_g { Stream_g(); virtual ~Stream_g(); char _pad[0x68]; };
struct Sub1_g { virtual void sub(); char _pad[0x140]; };     // 0x6c..0x1b0
struct FileRStream_g : Stream_g, Sub1_g
{
   FileRStream_g();
   int field1b0;      // +0x1b0
   char flag1b4;      // +0x1b4
   char _pad2[0x278 - 0x1b5];
   int field278;      // +0x278
};
FileRStream_g::FileRStream_g() : Stream_g()
{
   field1b0 = 0x224d6;
   flag1b4 = 1;
   field278 = 0;
}

// 0x50b36c (29 B): twin BitmapCtrl::onAdd
struct GuiCtrl_g { virtual bool onAdd(); };
struct BitmapCtrl_g : GuiCtrl_g
{
   void setBitmap();
   bool onAdd();
};
bool BitmapCtrl_g::onAdd()
{
   if(!GuiCtrl_g::onAdd())
      return false;
   setBitmap();
   return true;
}

// 0x45b6c0 (79 B): deleting destructor, twin SimStarField::~SimStarField
struct Control_g { virtual ~Control_g(); char _pad[0x68]; };   // size 0x6c
struct StarVec_g { ~StarVec_g(); };
void clearStars_g();
struct StarField_g : Control_g
{
   char _pad[0x238 - 0x6c];
   StarVec_g stars;           // +0x238
   virtual ~StarField_g();
};
StarField_g::~StarField_g()
{
   clearStars_g();
}

// 0x45b1bc (79 B): same shape as 0x45b6c0 in another class
struct HudMtrChat_g : Control_g
{
   char _pad[0x238 - 0x6c];
   StarVec_g stars;           // +0x238
   virtual ~HudMtrChat_g();
};
HudMtrChat_g::~HudMtrChat_g()
{
   clearStars_g();
}

// 0x4c3e08 (56 B): twin BitmapBox::read, retail calls sio slot 6 (write) on +0x45c, then base
struct BitmapBase_g { virtual int write(StreamIO_g &sio, int version, int user); char _pad[0x458]; };  // size 0x45c
struct BitmapBox_g : BitmapBase_g
{
   char bmaTag;              // +0x45c
   int write(StreamIO_g &sio, int version, int user);
};
int BitmapBox_g::write(StreamIO_g &sio, int version, int user)
{
   sio.write(1, &bmaTag);
   return BitmapBase_g::write(sio, version, user);
}

// 0x4c285c (23 B): twin SimLight::processEvent
struct SimObjectBase_g { virtual bool processEvent(const SimEvent_g *event); };
struct GuiIRCJoinControl_g : SimObjectBase_g
{
   bool onTrigger();
   bool processEvent(const SimEvent_g *event);
};
bool GuiIRCJoinControl_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x401: return onTrigger();
   }
   return SimObjectBase_g::processEvent(event);
}

// 0x4dbf80 (78 B): twin PaletteCtrl::read, retail reads two ints at +0x2e0 and +0x2e4
struct PalParent_g { virtual int read(StreamIO_g &sio, int version, int user); char _pad[0x2dc]; };  // size 0x2e0
struct PaletteCtrl_g : PalParent_g
{
   int palTag;               // +0x2e0
   int field2e4;             // +0x2e4
   int read(StreamIO_g &sio, int version, int user);
};
int PaletteCtrl_g::read(StreamIO_g &sio, int version, int user)
{
   sio.read(4, &palTag);
   sio.read(4, &field2e4);
   return PalParent_g::read(sio, version, user);
}

// 0x4f52f4 (34 B): twin ComboPopUp::onRender
struct ControlBase_g { void renderChildControls(GFXSurface_g *sfc, Point2I_g offset, const Box2I_g &updateRect); };
struct ComboPopUp_g : ControlBase_g
{
   void onRender(GFXSurface_g *sfc, Point2I_g offset, const Box2I_g &updateRect);
};
void ComboPopUp_g::onRender(GFXSurface_g *sfc, Point2I_g offset, const Box2I_g &updateRect)
{
   renderChildControls(sfc, offset, updateRect);
}

// 0x4f59d8 (22 B): twin EventManager::onDeleteNotify, parent call is SimSet
struct SimSet_g { virtual void onDeleteNotify(SimObject_g *object); char _pad[0x1a8]; };   // size 0x1ac
struct EventManager_g : SimSet_g
{
   SimObject_g *polledSet;    // +0x1ac
   void onDeleteNotify(SimObject_g *object);
};
void EventManager_g::onDeleteNotify(SimObject_g *object)
{
   if (object == polledSet)
      polledSet = 0;
   SimSet_g::onDeleteNotify(object);
}

// 0x4f59c0 (22 B): same as above with a different parent
struct SimGroup_g { virtual void onDeleteNotify(SimObject_g *object); char _pad[0x1a8]; };   // size 0x1ac
struct ChatController_g : SimGroup_g
{
   SimObject_g *polledSet;    // +0x1ac
   void onDeleteNotify(SimObject_g *object);
};
void ChatController_g::onDeleteNotify(SimObject_g *object)
{
   if (object == polledSet)
      polledSet = 0;
   SimGroup_g::onDeleteNotify(object);
}

// 0x45c4d8 (20 B): twin SimIdGenerator::reset
struct SimIdPool_g { int count; void clear() { count = 0; } };
struct SimIdGenerator_g
{
   int idBlockBase;
   int idBlockLimit;
   int nextId;
   SimIdPool_g pool;
   void reset();
};
void SimIdGenerator_g::reset()
{
   idBlockBase = 0;
   idBlockLimit = 0;
   nextId = 0;
   pool.clear();
}

// 0x45c3bc (20 B): twin IRCClient::processEvent; retail DustManager::processEvent
struct SimContainer_g { virtual void onRemove(); };
struct DustManager_g : SimContainer_g
{
   void clearDust();
   bool onFrameEnd();
   bool onInputPriority();
   bool processEvent(const SimEvent_g *event);
   bool processQuery(SimQuery_g *query);
   void onRemove();
};
bool DustManager_g::processEvent(const SimEvent_g *event)
{
   if (event->type == 0x40a)
      return onFrameEnd();
   return false;
}

// 0x45c3a8 (19 B): twin BayWatch::processQuery; retail DustManager::processQuery
bool DustManager_g::processQuery(SimQuery_g *query)
{
   if (query->type == 0x402)
      return onInputPriority();
   return false;
}

// 0x45bc90 (19 B): twin Canvas::paint; retail DustManager::onRemove
void DustManager_g::onRemove()
{
   clearDust();
   SimContainer_g::onRemove();
}

// 0x493fe8 (77 B): twin BayWatch::onIDM_BW_COPY (empty there); retail body is a float function
// retail body is not empty (Ghidra shows none): float result from flags at +0x48 and +0x3c vs this+0x9c
struct ESObj_g { char _pad0[0x3c]; int field3c; char _pad1[0x48 - 0x40]; int flags48; };
struct ESBeam_g
{
   char _pad[0x9c];
   int field9c;
   float slot23(ESObj_g **pp, int a, int b);
};
float ESBeam_g::slot23(ESObj_g **pp, int a, int b)
{
   ESObj_g *o = *pp;
   int flags = o->flags48;
   if (!(flags & 0x200))
      return 0.0f;
   if (o->field3c == field9c)
      return 1.0f;
   return 0.0f;
}

// 0x4e250c (51 B): twin BlockStream ctor. Base ctor call, vptr at 0, second vptr at +0x6c.
struct Ctrl2_g { Ctrl2_g(); virtual ~Ctrl2_g(); char _pad[0x68]; };   // size 0x6c
struct Responder2_g { virtual void onMouseDown(); char _pad[0x13c]; }; // 0x6c..0x1ac
struct BlockStream_g : Ctrl2_g, Responder2_g
{
   BlockStream_g();
   int a1ac;                 // +0x1ac
   int pad1b0;
   int a1b4;                 // +0x1b4
   int a1b8;                 // +0x1b8
};
BlockStream_g::BlockStream_g() : Ctrl2_g()
{
   a1ac = 0;
   a1b8 = 0;
   a1b4 = 0;
}

// 0x4e1fe4 (23 B): twin SimLight::processEvent; retail SmackerCtrl::processEvent
struct SmackerCtrl_g : SimObjectBase_g
{
   bool onTrigger();
   bool processEvent(const SimEvent_g *event);
};
bool SmackerCtrl_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x401: return onTrigger();
   }
   return SimObjectBase_g::processEvent(event);
}

// Slider: Control base at 0 (0x6c bytes), Responder base at +0x6c
struct Control4_g { virtual ~Control4_g(); char _pad[0x68]; void setUpdate(); };
struct Responder_g { virtual void onKeyRepeat(const Event_g &event); virtual void onMouseRepeat(const Event_g &event); };
struct Slider_g : Control4_g, Responder_g
{
   bool onKeyLine(const Event_g &event);
   void onMousePage(const Event_g &event);
   void onKeyRepeat(const Event_g &event);
   void onMouseRepeat(const Event_g &event);
};

// 0x4ddc88 (39 B): twin Slider::onKeyRepeat
void Slider_g::onKeyRepeat(const Event_g &event)
{
   setUpdate();
   if (onKeyLine(event))
      return;
   Responder_g::onKeyRepeat(event);
}

// 0x4dde90 (35 B): twin Slider::onMouseRepeat
void Slider_g::onMouseRepeat(const Event_g &event)
{
   onMousePage(event);
   setUpdate();
   Responder_g::onMouseRepeat(event);
}

// 0x66c734 (33 B): twin CMDerror
struct CMDConsole_g { static CMDConsole_g *getLocked(); void printf(const char *fmt, ...); };
extern char *fileName;
extern int lineIndex;
void CMDerror(char *s, ...)
{
   s;
   CMDConsole_g::getLocked()->printf("****************************************************************** %s Line: %d - SYNTAX ERROR.",
      fileName, lineIndex);
}

// CSDelegate: 0x66c1b0 (19 B) and 0x66da7c (17 B)
void PacketStream__disconnect(void *p);
void SimObject__deleteObject(void *p);
struct GameInfo_g { char _pad[0x108]; int field108; };
struct CSDelegate_g
{
   void onConnectionError(void *obj);
   int getGameInfo(GameInfo_g *info);
};

// 0x66c1b0 (19 B): twin Canvas::paint; retail CSDelegate::onConnectionError
void CSDelegate_g::onConnectionError(void *obj)
{
   PacketStream__disconnect(obj);
   SimObject__deleteObject(obj);
}

// 0x66da7c (17 B): twin LZHRStream::write; retail CSDelegate::getGameInfo
int CSDelegate_g::getGameInfo(GameInfo_g *info)
{
   info->field108 = 0;
   return 0;
}
