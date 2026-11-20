// Twin job job09: guessed reconstructions. All class and function names are guesses.
// Minimal declarations: members at the retail offsets, padding between them. Functions are defined out of line (not inline).

// T01 0x50b298, T02 0x50b274, T03 0x4881b0, T04 0x48818c: forward write/read to the base (twin shape).
struct T01Base { virtual int __fastcall write(void *sio, int a, int b); };
struct T01 : T01Base { int __fastcall write(void *sio, int a, int b); };
int __fastcall T01::write(void *sio, int a, int b) { return T01Base::write(sio, a, b); }

struct T02Base { virtual int __fastcall write(void *sio, int a, int b); };
struct T02 : T02Base { int __fastcall write(void *sio, int a, int b); };
int __fastcall T02::write(void *sio, int a, int b) { return T02Base::write(sio, a, b); }

struct T03Base { virtual int __fastcall write(void *sio, int a, int b); };
struct T03 : T03Base { int __fastcall write(void *sio, int a, int b); };
int __fastcall T03::write(void *sio, int a, int b) { return T03Base::write(sio, a, b); }

struct T04Base { virtual int __fastcall read(void *sio, int a, int b); };
struct T04 : T04Base { int __fastcall read(void *sio, int a, int b); };
int __fastcall T04::read(void *sio, int a, int b) { return T04Base::read(sio, a, b); }

// T05 0x5c9940: ArrayCtrl::onKeyRepeat in the secondary base (+0x6c); root at this+0x14 (= object +0x80);
// onKeyDown is vtable slot 55 (0xdc).
struct T05Root { char _pad[0x268]; void *firstResponder; };
struct T05Prim { virtual void p(); char _pad[0x68]; };
struct T05Arr {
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
   virtual void onKeyDown();
   char _pad[0x10];
   T05Root *root;
};
struct T05 : T05Prim, T05Arr { void onKeyRepeat(); };
void T05::onKeyRepeat()
{
   T05Arr *arr = this;
   if (root->firstResponder == arr)
      arr->onKeyDown();
}

// T06 0x5c8fa4 (onWake) and T07 0x5c8d68 (resize): base call, then a helper, both with this only.
struct T06Base { virtual void onWake(); virtual void resize(); };
struct T06 : T06Base { void helper(); void onWake(); void resize(); };
void T06::onWake() { T06Base::onWake(); helper(); }
void T06::resize() { T06Base::resize(); helper(); }

struct T07Base { virtual void resize(); };
struct T07 : T07Base { void helper(); void resize(); };
void T07::resize() { T07Base::resize(); helper(); }

// T08 0x559674: switch on event->type (0x401, 0x450, 0x46c), default base processEvent.
struct T08Event { int _v; int type; };
struct T08Base { virtual void processEvent(const T08Event *e); };
struct T08 : T08Base { void onA(); void onB(); void onC(); void processEvent(const T08Event *e); };
void T08::processEvent(const T08Event *e)
{
   switch (e->type) {
      case 0x401: onA(); return;
      case 0x450: onB(); return;
      case 0x46c: onC(); return;
   }
   T08Base::processEvent(e);
}

// T09 0x5589cc: base onRemove, then helper.
struct T09Base { virtual void onRemove(); };
struct T09 : T09Base { void helper(); void onRemove(); };
void T09::onRemove() { T09Base::onRemove(); helper(); }

// T10 0x49c490: empty two-argument method.
struct T10 { void onIDM_BW_COPY(void *, unsigned int); };
void T10::onIDM_BW_COPY(void *, unsigned int) { }

// T11 0x49be10: timer event, timerId at +0x20, timerInterval at +0x24 (guess).
struct T11Event { char _pad[0x20]; int timerId; int timerInterval; };
struct T11Base { virtual bool onSimTimerEvent(const T11Event *e); };
struct T11 : T11Base { void updateMoveState(); bool onSimTimerEvent(const T11Event *e); };
bool T11::onSimTimerEvent(const T11Event *e)
{
   if (e->timerId == 1) {
      updateMoveState();
      return true;
   }
   return T11Base::onSimTimerEvent(e);
}

// T12 0x507f20: constructor. Base at 0, second base at +0x6c, members at +0x1bc..+0x1c8.
struct T12A { T12A(); virtual void a(); char _pad[0x68]; };
struct T12B { virtual void b(); char _pad[0x14c]; };
struct T12 : T12A, T12B { int m1bc, m1c0, m1c4, m1c8; T12(); };
T12::T12() : T12A() { m1bc = 0; m1c0 = 0; m1c4 = 0; m1c8 = 0; }

// T13 0x5a3df0: vector add: count at +0x13c, capacity at +0x140, data at +0x148.
void T13grow(int *, int);
struct T13 { char _pad[0x13c]; int count; int capacity; int _pad2; void **data; void addItem(void *item); };
void T13::addItem(void *item)
{
   int *pc = &count;
   *pc = *pc + 1;
   if (capacity < *pc)
      T13grow(pc, *pc);
   data[*pc - 1] = item;
}

// T14 0x5a3a94: stores the third argument at +0x13c, then base setTexts.
struct T14Base { void setTexts(); };
struct T14 : T14Base { char _pad[0x13c]; int value; void setTexts(int a, int b, int c); };
void T14::setTexts(int a, int b, int c) { value = c; T14Base::setTexts(); }

// T15 0x4095a8: switch on query type (0x400, 0x401), returns the handler value, else 0.
struct T15Q { int type; };
struct T15 { int onA(); int onB(); int processQuery(const T15Q *q); };
int T15::processQuery(const T15Q *q)
{
   switch (q->type) {
      case 0x400: return onA();
      case 0x401: return onB();
   }
   return 0;
}

// T16 0x40a1ac: delete [] m_pColorWeights at +0x4c, then NULL it.
struct T16 { char _pad[0x4c]; unsigned char *m_pColorWeights; void stripQuantizationInfo(); };
void T16::stripQuantizationInfo() { delete [] m_pColorWeights; m_pColorWeights = 0; }

// T17 0x493170: switch on type (0x401, 0x40a), default base processEvent.
struct T17Event { int _v; int type; };
struct T17Base { virtual void processEvent(const T17Event *e); };
struct T17 : T17Base { void onA(); void onB(); void processEvent(const T17Event *e); };
void T17::processEvent(const T17Event *e)
{
   switch (e->type) {
      case 0x401: onA(); return;
      case 0x40a: onB(); return;
   }
   T17Base::processEvent(e);
}

// T18 0x4933b0: type 0x402 handler, default base processQuery.
struct T18Q { int type; };
struct T18Base { virtual void processQuery(T18Q *q); };
struct T18 : T18Base { void onQ(); void processQuery(T18Q *q); };
void T18::processQuery(T18Q *q)
{
   if (q->type == 0x402) { onQ(); return; }
   T18Base::processQuery(q);
}

// T19 0x4c4fb0: unpackHostilities(bs), then zero fields at +0x304, +0x314, +0x324.
struct T19 {
   char _pad[0x304]; int a304; char _pad2[0xc]; int a314; char _pad3[0xc]; int a324;
   void unpackHostilities(void *bs);
   void unpack(void *manager, void *ps, void *bs);
};
void T19::unpack(void *manager, void *ps, void *bs)
{
   unpackHostilities(bs);
   a304 = 0; a314 = 0; a324 = 0;
}

// T20 0x4c4890: helper call, then base onRemove.
struct T20Base { virtual void onRemove(); };
struct T20 : T20Base { void helper(); void onRemove(); };
void T20::onRemove() { helper(); T20Base::onRemove(); }
