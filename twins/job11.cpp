// Twin job job11: guessed reconstructions. All class and function names are guesses.
// Members at the retail offsets (padding between them); methods defined out of line.

struct SimObject;
typedef void *HWND;
typedef unsigned int UINT;

struct J11Event { virtual void v(); int type; };          // SimEvent: vtable at 0, type at +4
struct J11Query { int type; };                             // SimQuery: type at +0
struct J11Key;

// SimObject-like base: processEvent / processQuery / onDeleteNotify (size 4)
struct J11Obj {
   virtual bool processEvent(const J11Event *event);
   virtual bool processQuery(J11Query *query);
   virtual void onDeleteNotify(SimObject *object);
};

// ---- 0x419a58: IRCClient::setNotifyObject (notify object at 0x68) ----
struct J11A419a58 {
   char _p[0x68]; SimObject *notifyObject;
   void setNotifyObject(SimObject *obj);
   void clearNotify(SimObject *o);
   void deleteNotify(SimObject *o);
};
void J11A419a58::setNotifyObject(SimObject *obj)
{
   if (notifyObject)
      clearNotify(notifyObject);
   notifyObject = obj;
   deleteNotify(notifyObject);
}

// ---- 0x4f2838 and 0x4e404c: BitmapBox::onAdd (base onAdd, then setBitmapArray(tag)) ----
struct J11TextBase { virtual bool onAdd(); char _pad[0x2ec]; };     // size 0x2f0
struct J11B4f2838 : J11TextBase {
   bool onAdd(); void setBitmapArray(int a);
   int bmaTag;                                                      // +0x2f0
};
bool J11B4f2838::onAdd()
{
   if (!J11TextBase::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}

struct J11TextBase2 { virtual bool onAdd(); char _pad[0x2fc]; };    // size 0x300
struct J11B4e404c : J11TextBase2 {
   bool onAdd(); void setBitmapArray(int a);
   int bmaTag;                                                      // +0x300
};
bool J11B4e404c::onAdd()
{
   if (!J11TextBase2::onAdd())
      return false;
   setBitmapArray(bmaTag);
   return true;
}

// ---- 0x53b188: two-case processEvent (0x400, 0x401), base otherwise ----
struct J11D53b188 : J11Obj {
   bool processEvent(const J11Event *event);
   bool onSimActionEvent(const J11Event *event);
   bool onSimMessageEvent(const J11Event *event);
};
bool J11D53b188::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x401: return onSimMessageEvent(event);
      case 0x400: return onSimActionEvent(event);
   }
   return J11Obj::processEvent(event);
}

// ---- 0x4ed474: ArrayCtrl::onKeyRepeat (root at +0x80, Responder at +0x6c, onKeyDown is vtable slot 59) ----
struct J11Resp { virtual void onMouseDown(); };                       // secondary base at +0x6c
struct J11CtrlP {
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
   virtual void v55();
   virtual void v56();
   virtual void v57();
   virtual void v58();
   virtual void onKeyDown(const J11Key &event);                       // slot 59 (0xec)
   char _pad[0x68];
};
struct J11Ctrl : J11CtrlP, J11Resp {};                                // size 0x70
struct J11Root { char _p[0x268]; J11Resp *firstResponder; };
struct J11Arr4ed474 : J11Ctrl {
   void onKeyRepeat(const J11Key &event);
   char _p[0x80 - 0x70]; J11Root *root;                               // +0x80
};
void J11Arr4ed474::onKeyRepeat(const J11Key &event)
{
   if (root->firstResponder == (J11Resp *)this)
      onKeyDown(event);
}

// ---- 0x48f368: processQuery, two cases (0x400, 0x401), default false ----
struct J11Q48f368 : J11Obj {
   bool processQuery(J11Query *query);
   bool onSimRenderQueryImage(J11Query *query);
   bool onSimCollisionImageQuery(J11Query *query);
};
bool J11Q48f368::processQuery(J11Query *query)
{
   switch (query->type)
   {
      case 0x400: return onSimRenderQueryImage(query);
      case 0x401: return onSimCollisionImageQuery(query);
      default: return false;
   }
}

// ---- 0x53e8ac and 0x423234: step a pair (a at +0, b at +4), restore a if the advance fails ----
struct J11P53e8ac {
   int a; int b;
   char advance();
   void step(int n);
};
void J11P53e8ac::step(int n)
{
   int save;
   if (b < n) {
      save = a;
      if (advance() != '\0')
         a = save;
   }
}
struct J11P423234 {
   int a; int b;
   char advance();
   void step(int n);
};
void J11P423234::step(int n)
{
   int save;
   if (b < n) {
      save = a;
      if (advance() != '\0')
         a = save;
   }
}

// ---- 0x4d63d4: two stack arguments (cdecl), pushed as **a and **b to 0x671af8; the twin's DebugBreak body does not match ----
extern void __cdecl J11Trace(int a, int b);
void __cdecl J11Dbg4d63d4(int **a, int **b)
{
   int *pa = *a;
   int *pb = *b;
   J11Trace(*pa, *pb);
}

// ---- 0x5e4448: sets breakP (float at +0x238) and clears the flag at +0x24c ----
struct J11G5e4448 {
   char _p[0x238]; float breakP; char _p2[0x24c - 0x23c]; bool useBreakP;
   void setBreakProbability(float p);
};
void J11G5e4448::setBreakProbability(float p)
{
   useBreakP = false;
   breakP = p;
}

// ---- 0x548614, 0x527b10, 0x509d90, 0x4bfc44, 0x497964, 0x4588f0: one-case processEvent, base otherwise ----
struct J11E548614 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E548614::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x416: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

struct J11E527b10 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E527b10::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x40b: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

struct J11E509d90 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E509d90::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x40b: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

struct J11E4bfc44 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E4bfc44::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x401: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

struct J11E497964 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E497964::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x401: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

struct J11E4588f0 : J11Obj { bool processEvent(const J11Event *event); bool onSimX(const J11Event *event); };
bool J11E4588f0::processEvent(const J11Event *event)
{
   switch (event->type)
   {
      case 0x401: return onSimX(event);
   }
   return J11Obj::processEvent(event);
}

// ---- 0x40c4f0 and 0x408138: virtual destructors (deleting) ----
struct J11V40c4f0 { virtual ~J11V40c4f0(); };
J11V40c4f0::~J11V40c4f0() {}
struct J11V408138 { virtual ~J11V408138(); };
J11V408138::~J11V408138() {}

// ---- 0x4fc5e4: onDeleteNotify clears polledSet (at +0x21c4), then base ----
struct J11F4fc5e4 : J11Obj {
   char _p[0x21c4 - 4]; SimObject *polledSet;
   void onDeleteNotify(SimObject *object);
};
void J11F4fc5e4::onDeleteNotify(SimObject *object)
{
   if (object == polledSet)
      polledSet = 0;
   J11Obj::onDeleteNotify(object);
}

// ---- 0x44f98c: processQuery, one case (0x402), base otherwise ----
struct J11Q44f98c : J11Obj { bool processQuery(J11Query *query); bool onSimObjectTransformQuery(J11Query *query); };
bool J11Q44f98c::processQuery(J11Query *query)
{
   switch (query->type)
   {
      case 0x402: return onSimObjectTransformQuery(query);
   }
   return J11Obj::processQuery(query);
}
