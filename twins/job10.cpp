// Twin job job10: guessed reconstructions. All class and function names are guesses.
// Members at the retail offsets (padding between them); methods defined out of line.

// ---- shared bases: Control-like (vtable at 0, Responder at +0x6c) ----
struct J10CtrlP { virtual void read(); char _pad[0x68]; };             // size 0x6c
struct J10Resp { virtual void onMouseDown(); };                         // size 4 (secondary, at +0x6c)
struct J10Ctrl : J10CtrlP, J10Resp { J10Ctrl(); };                      // size 0x70; ctor is the Control__Control call
J10Ctrl::J10Ctrl() {}
void J10CtrlP::read() {}
void J10Resp::onMouseDown() {}

// 0x503780: ctor, ints at 0x1b4..0x1bc
struct J10A503780 : J10Ctrl { J10A503780(); virtual void read(); virtual void onMouseDown(); char _p1[0x1b4 - 0x70]; int m1b4; int m1b8; int m1bc; };
void J10A503780::read() {}
void J10A503780::onMouseDown() {}
J10A503780::J10A503780() { m1b4 = 0; m1b8 = 0; m1bc = 0; }

// 0x5cacec: ctor, ints at 0x264, 0x268, 0x1b4
struct J10Pt264 { int x; int y; J10Pt264() { x = 0; y = 0; } };
struct J10B5cacec : J10Ctrl { J10B5cacec(); virtual void read(); virtual void onMouseDown(); char _p1[0x1b4 - 0x70]; int m1b4; char _p2[0x264 - 0x1b8]; J10Pt264 m264; };
void J10B5cacec::read() {}
void J10B5cacec::onMouseDown() {}
J10B5cacec::J10B5cacec() { m1b4 = 0; }

// 0x407854: vtable slot 26 (+0x68) call, then extern call
int ext_6a9464(int a, void *b, const char *c, const char *d, int e);
struct J10C407854 {
   virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
   virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
   virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
   virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
   virtual void v24(); virtual void v25(); virtual void *v26();
   int check();
};
int J10C407854::check() { void *o = v26(); if (o) return ext_6a9464(o ? *(int *)o : 0, o, "J10 file", "J10 msg", 0); return 0; }

// 0x4c0c7c: ctor, int at 0x1ac, bytes at 0x1b0 and 0x1b1
struct J10D4c0c7c : J10Ctrl { J10D4c0c7c(); virtual void read(); virtual void onMouseDown(); char _p1[0x1ac - 0x70]; int m1ac; char c1b0; char c1b1; };
void J10D4c0c7c::read() {}
void J10D4c0c7c::onMouseDown() {}
J10D4c0c7c::J10D4c0c7c() { m1ac = 0; c1b0 = 0; c1b1 = 0; }

// 0x446fc4: selection search over an element vector (count at 0x1014, elements at 0x1020)
struct J10Vec { int count; int alloc; int a2; void **elems; void **begin() { return elems; } void **end() { return elems + count; } };
struct J10E446fc4 { char _p1[0x1014]; J10Vec sel; bool selectionContains(void *ctrl); };
bool J10E446fc4::selectionContains(void *ctrl) {
   void **i;
   for (i = sel.begin(); i != sel.end(); i++)
      if (ctrl == *i) return true;
   return false;
}

// 0x4e0308: onAdd, base onAdd, then setFont/setFontHL from fields at 0x2f0 and 0x2f8
struct J10SText { virtual bool onAdd(); char _pad[0x2ec]; };           // size 0x2f0
struct J10F4e0308 : J10SText {
   bool onAdd(); void setFont(int); void setFontHL(int);
   int fontNameTag; char _p1[4]; int fontNameTagHL;
};
bool J10F4e0308::onAdd() {
   if (!J10SText::onAdd()) return false;
   setFont(fontNameTag);
   setFontHL(fontNameTagHL);
   return true;
}

// 0x48d554: ctor of a class with a float/int field trio at 0x194..0x19c
struct J10ESFBase { virtual void read(); char _pad[0x190]; J10ESFBase(); };  // size 0x194
J10ESFBase::J10ESFBase() {}
void J10ESFBase::read() {}
struct J10G48d554 : J10ESFBase { J10G48d554(); float m194; float m198; float m19c; };
J10G48d554::J10G48d554() { m194 = 0.6f; m198 = 20.0f; m19c = 0.0f; }

// 0x48cf30: __fastcall (eax, edx, ecx, one stack arg); 12-byte struct result of 0x64d7c0, passed on
struct J10Pt3 { float x; float y; float z; };
void ext_64d7c0(int b, int c, J10Pt3 *out);
void __fastcall helper_48cf60(int a, J10Pt3 *t, int d);
void __fastcall J10H48cf30(int a, int b, int c, int d) { J10Pt3 t; ext_64d7c0(b, c, &t); helper_48cf60(a, &t, d); }

// 0x44cc30: processEvent, cases 0x401 / 0x40a / 0x433, default base
struct J10Event { int size; int type; };
struct J10SimObj { virtual void processEvent(J10Event *e); };
struct J10I44cc30 : J10SimObj { void processEvent(J10Event *e); void evA(); void evB(); void evC(); };
void J10I44cc30::processEvent(J10Event *e) {
   switch (e->type) {
      case 0x401: evA(); return;
      case 0x40a: evB(); return;
      case 0x433: evC(); return;
      default: J10SimObj::processEvent(e); return;
   }
}

// 0x45c808: compare of two 8-byte pairs (copied to locals), returns b.x - a.x
struct J10P2 { int x; int y; };
int __cdecl J10J45c808(J10P2 *a, J10P2 *b) { J10P2 x = *a; J10P2 y = *b; return y.x - x.x; }

// 0x4be084: ctor, ints at 0x1cc and 0x1d0
struct J10K4be084 : J10Ctrl { J10K4be084(); virtual void read(); virtual void onMouseDown(); char _p1[0x1cc - 0x70]; int m1cc; int m1d0; };
void J10K4be084::read() {}
void J10K4be084::onMouseDown() {}
J10K4be084::J10K4be084() { m1cc = 0; m1d0 = 0x100; }

// 0x52b18c: processEvent, one case
struct J10L52b18c : J10SimObj { void processEvent(J10Event *e); void evTrig(); };
void J10L52b18c::processEvent(J10Event *e) {
   switch (e->type) {
      case 0x401: evTrig(); return;
   }
   J10SimObj::processEvent(e);
}

// 0x52ac5c: wrapper call
extern void *J10gConsole;
int __cdecl ext_evaluatef(void *con, const char *fmt, int v);
void __fastcall J10M52ac5c(int unused, int v) { ext_evaluatef(J10gConsole, "J10 fmt", v); }

// 0x557d4c: ctor, base at 0x3c, call with (this+0x4c, 5)
struct J10NBase { virtual void read(); char _pad[0x38]; int m3c; char _pad2[0x0c]; J10NBase(); };  // size 0x4c
J10NBase::J10NBase() {}
void J10NBase::read() {}
struct J10Arr { int v; void __fastcall init(short n); };
struct J10N557d4c : J10NBase { J10N557d4c(); J10Arr arr; };
J10N557d4c::J10N557d4c() { arr.init(5); m3c = 0x286; }

// 0x4fa8c4: ctor, int at 0x1b0 then int at 0x1ac
struct J10O4fa8c4 : J10Ctrl { J10O4fa8c4(); virtual void read(); virtual void onMouseDown(); char _p1[0x1ac - 0x70]; int m1ac; int m1b0; };
void J10O4fa8c4::read() {}
void J10O4fa8c4::onMouseDown() {}
J10O4fa8c4::J10O4fa8c4() { m1b0 = 0; m1ac = 0; }

// 0x4023c0: deleting dtor, base dtor (flag 0)
struct J10PBase { virtual ~J10PBase(); };
J10PBase::~J10PBase() {}
struct J10P4023c0 : J10PBase { virtual ~J10P4023c0(); };
J10P4023c0::~J10P4023c0() {}

// 0x40193c: deleting dtor, second base
struct J10QBase { virtual ~J10QBase(); };
J10QBase::~J10QBase() {}
struct J10Q40193c : J10QBase { virtual ~J10Q40193c(); };
J10Q40193c::~J10Q40193c() {}

// 0x4ef274: onDeleteNotify, polledSet-like field at 0x1ac
struct J10SSet { virtual void onDeleteNotify(void *obj); char _pad[0x1a8]; };   // size 0x1ac
struct J10R4ef274 : J10SSet { void onDeleteNotify(void *obj); void *polledSet; };
void J10R4ef274::onDeleteNotify(void *obj) {
   if (obj == polledSet) polledSet = 0;
   J10SSet::onDeleteNotify(obj);
}

// 0x4f09d8: hasChildren, field at 0x1d8
struct J10S4f09d8 { char _pad[0x1d8]; int m1d8; bool hasChildren(); };
bool J10S4f09d8::hasChildren() { return m1d8 != 0x22556; }

// 0x430318: onSimTimerEvent, timerId at 0x20
struct J10TimerEv { char _pad[0x20]; int timerId; };
struct J10TBase { virtual bool onSimTimerEvent(J10TimerEv *e); };
struct J10T430318 : J10TBase { bool onSimTimerEvent(J10TimerEv *e); void updateMoveState(); };
bool J10T430318::onSimTimerEvent(J10TimerEv *e) {
   switch (e->timerId) {
      case 1: updateMoveState(); return true;
      default: return J10TBase::onSimTimerEvent(e);
   }
}

// 0x42fcd4: onRemove, base then one member call
struct J10UVeh { virtual void onRemove(); };
struct J10U42fcd4 : J10UVeh { void onRemove(); void resetCustom(); };
void J10U42fcd4::onRemove() { J10UVeh::onRemove(); resetCustom(); }
