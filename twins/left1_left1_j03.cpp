// Twin job job03: guessed reconstructions (all names are guesses).
// Offsets, slots and call shapes are from the retail 1.000 decompilation (work/twins/jobs/job03.md).
// Parent calls are free functions with the parent's name, so no base class offsets are involved.

typedef int Int32;
typedef int Bool;
typedef int SimTag;
typedef int Error_g;
struct Point2I_g
{
   Int32 x;
   Int32 y;
   Point2I_g() {}
   Point2I_g(Int32 a, Int32 b) { x = a; y = b; }
   Point2I_g(const Point2I_g &p) { x = p.x; y = p.y; }
   void set(Int32 a, Int32 b) { x = a; y = b; }
};

#define VD10(p) virtual void p##0() {} virtual void p##1() {} virtual void p##2() {} virtual void p##3() {} virtual void p##4() {} \
   virtual void p##5() {} virtual void p##6() {} virtual void p##7() {} virtual void p##8() {} virtual void p##9() {}

struct Inspect_g
{
   enum Display { Decimal = 0 };
   enum Type { Type_Invalid = -1, Type_Description, Type_StringDescription, Type_StringIndexDescription, Type_Int32 };
   void _write(Type t, SimTag des, int size, const void *val);
   void write(SimTag des, Int32 val, Display display = Decimal);
};
struct Inspect_Int32_g { Inspect_g::Display display; Int32 val; };

inline void Inspect_g::write(SimTag des, Int32 val, Display display)
{
   Inspect_Int32_g i;
   i.val = val;
   i.display = display;
   _write(Type_Int32, des, sizeof(Inspect_Int32_g), (const void *)&i);
}

struct StreamIO_g
{
   virtual void v0() {} virtual void v1() {} virtual void v2() {}
   virtual void v3() {} virtual void v4() {} virtual void v5() {}
   virtual Bool write(int size, const void *d);   // slot 6 (0x18)
   virtual Bool read(int size, void *d);          // slot 7 (0x1c)
   Bool write(Int32 v) { return write(sizeof(v), &v); }
};

// ---- parents (retail: FUN_xxxxxxxx, one per target) ----
void SimpleText__inspectWrite(void *self, Inspect_g *insp);
Error_g PaletteCtrlParent__read(void *self, StreamIO_g &sio, int version, int user);
Error_g PaletteCtrlParent__write(void *self, StreamIO_g &sio, int version, int user);
Error_g BitmapBoxParent__write(void *self, StreamIO_g &sio, int version, int user);
bool SimpleText__onAdd(void *self);
void SimSet__onDeleteNotify(void *self, void *object);
void Control__onRemove(void *self);
void Control__setUpdate(void *self);
void Control__setUpdateRegion(void *self, Point2I_g pos, Point2I_g ext);
void GWCanvas__paint(void *self);
void Canvas__resetUpdateRegions(void *self);
void ComboBox__fn_004dd34c(void *cb);
void SimObject__clearNotify(void *self, void *obj);
void SimManager__deleteObject(void *mgr, void *obj);
void Turret__parentProcessQuery(void *self, void *query);
int *findInt_guess(int *first, int *last, int *value);

// ---- 0x4e77a0 SimSoundSource::inspectWrite (103 B), twin 0x674368 ----
struct SimSoundSource_g
{
   char _pad0[0x2e8];
   Int32 channel;      // +0x2e8
   char _pad1[4];
   Int32 soundId;      // +0x2f0
   void inspectWrite(Inspect_g *insp);
};
void SimSoundSource_g::inspectWrite(Inspect_g *insp)
{
   SimpleText__inspectWrite(this, insp);
   insp->write(0x10c8fd, soundId);
   insp->write(0x10c8fd, channel);
}

// ---- 0x4e7d54 PaletteCtrl::read (74 B) and 0x4e7d08 PaletteCtrl::write (74 B), twin 0x5c08d8 ----
struct PaletteCtrl_g
{
   char _pad0[0x2e0];
   char palTag[8];      // +0x2e0
   char _pad1[0x0c];    // +0x2e8
   char palName[0x51];  // +0x2f4, Inspect::MAX_STRING_LEN + 1
   Error_g read(StreamIO_g &sio, int version, int user);
   Error_g write(StreamIO_g &sio, int version, int user);
};
Error_g PaletteCtrl_g::read(StreamIO_g &sio, int version, int user)
{
   sio.read(8, palTag);
   sio.read(0x51, palName);
   return PaletteCtrlParent__read(this, sio, version, user);
}
Error_g PaletteCtrl_g::write(StreamIO_g &sio, int version, int user)
{
   sio.write(8, palTag);
   sio.write(0x51, palName);
   return BitmapBoxParent__write(this, sio, version, user);
}

// ---- 0x4e7718 BitmapBox::write (65 B), twin 0x5c8ab4 ----
struct BitmapBox_g
{
   char _pad0[0x2f0];
   Int32 bmaTag;        // +0x2f0
   Error_g write(StreamIO_g &sio, int version, int user);
};
Error_g BitmapBox_g::write(StreamIO_g &sio, int version, int user)
{
   sio.write(bmaTag);
   return BitmapBoxParent__write(this, sio, version, user);
}

// ---- 0x4e71fc ArrayCtrl::onKeyRepeat (30 B), twin 0x5bdd64 ----
struct Event_g;
struct Root_g { char _pad[0x268]; void *firstResponder; };
struct ArrayCtrl_g
{
   VD10(a) VD10(b) VD10(c) VD10(d) VD10(e)
   virtual void f0() {} virtual void f1() {} virtual void f2() {} virtual void f3() {} virtual void f4() {}
   virtual void f5() {} virtual void f6() {} virtual void f7() {} virtual void f8() {}
   virtual void onKeyDown(const Event_g &event);   // slot 59 (0xec)
   char _pad[0x7c];    // vptr (4) + 0x7c = 0x80
   Root_g *root;       // +0x80
   void onKeyRepeat(const Event_g &event);
};
void ArrayCtrl_g::onKeyRepeat(const Event_g &event)
{
   if (root->firstResponder == (char *)this + 0x6c)
      onKeyDown(event);
}

// ---- 0x4e795c BitmapCtrl::onAdd (29 B), twin 0x5c051c ----
struct BitmapCtrl_g
{
   void setBitmap();
   bool onAdd();
};
bool BitmapCtrl_g::onAdd()
{
   if (!SimpleText__onAdd(this))
      return false;
   setBitmap();
   return true;
}

// ---- 0x446370 (146 B) and 0x443c74 (64 B): twin BayWatch::onIDM_BW_COPY (decompilation is empty) ----
struct BayWatch_g
{
   void onIDM_BW_COPY(void *hwnd, unsigned int msg);
   void onIDM_BW_DEBUG(void *hwnd, unsigned int msg);
};
void Thunk_0064d4a5(void);   // retail FUN_0064d4a5 (the decompilation calls it; DebugBreak in the twin)
void BayWatch_g::onIDM_BW_DEBUG(void *hwnd, unsigned int msg)
{
   Thunk_0064d4a5();
}
void BayWatch_g::onIDM_BW_COPY(void *hwnd, unsigned int msg)
{
}

// ---- 0x443a4c Turret::processQuery (58 B) ----
struct SimQuery_g { Int32 type; };
struct Turret_g
{
   void onObjectTransformQuery_g();
   void onCollisionImageQuery_g();
   void onRenderQueryImage_g();
   void onImageTransformQuery_g();
   void processQuery(SimQuery_g *query);
};
void Turret_g::processQuery(SimQuery_g *query)
{
   switch (query->type)
   {
   case 0x402: onObjectTransformQuery_g(); return;
   case 0x407: onCollisionImageQuery_g(); return;
   case 0x493: onRenderQueryImage_g(); return;
   case 0x494: onImageTransformQuery_g(); return;
   }
   Turret__parentProcessQuery(this, query);
}

// ---- 0x4453a4 EditControl::selectionContains (49 B), twin 0x5bb950 ----
struct Control_g;
struct VecCtrl_g
{
   Int32 count;                // +0
   char _pad0[8];
   Control_g **data;           // +0xc
   Control_g **begin() { return data; }
   Control_g **end() { return data + count; }
};
struct EditControl_g
{
   char _pad0[0x1004];
   VecCtrl_g selectedControls; // +0x1004
   bool selectionContains(Control_g *ctrl);
};
bool EditControl_g::selectionContains(Control_g *ctrl)
{
   Control_g **i;
   for (i = selectedControls.begin(); i != selectedControls.end(); i++)
      if (ctrl == *i) return true;
   return false;
}

// ---- 0x444da4 Canvas::paint (19 B), twin 0x5b4854 ----
struct Canvas_g
{
   void paint();
};
void Canvas_g::paint()
{
   Canvas__resetUpdateRegions(this);
   GWCanvas__paint(this);
}

// ---- ComboBox / ComboPopUp (0x4dc410 .. 0x4dd4bc) ----
struct TextList_g;
struct ScrollCtrl_g { char _pad[0x19c]; Point2I_g position; Point2I_g extent; const Point2I_g &getPosition() { return position; } const Point2I_g &getExtent() { return extent; } };  // +0x19c, +0x1a4
struct ComboBox_g;
struct ComboPopUp_g
{
   char _pad0[0x1bc];
   void *parentCb;      // +0x1bc
   void *sc;            // +0x1c0
   void *ac;            // +0x1c4 (the array control)
   void onPreRender();                       // 0x4dc410 (guess name)
   void onDeleteNotify(void *object);        // 0x4dc8c0
   void setPos(Int32 x, Int32 y);            // 0x4dc3f0
   void vfunc_54_guess();                    // 0x4dc884 (source unknown)
};
void ComboPopUp_g::onPreRender()
{
   if (sc != 0)
   {
      ScrollCtrl_g *s = (ScrollCtrl_g *)sc;
      Point2I_g pos = s->getPosition();
      pos.x -= 3;
      pos.y -= 3;
      Point2I_g ext = s->getExtent();
      ext.x += 6;
      ext.y += 6;
      Control__setUpdateRegion(this, pos, ext);
   }
}
void ComboPopUp_g::onDeleteNotify(void *object)
{
   if (object == parentCb) parentCb = 0;
   if (object == ac) ac = 0;
   if (object == sc) sc = 0;
   SimSet__onDeleteNotify(this, object);
}
void ComboPopUp_g::setPos(Int32 x, Int32 y)
{
   if (sc != 0)
   {
      ((ScrollCtrl_g *)sc)->position.set(x, y);
   }
   Control__setUpdate(this);
}
void ComboPopUp_g::vfunc_54_guess()
{
   if (parentCb != 0)
      ComboBox__fn_004dd34c(parentCb);
}

struct TextList_g { const char *getSelectedText(); };
struct SimManager_g { void deleteObject(void *obj); };
struct ComboBox_g
{
   VD10(a) VD10(b) VD10(c) VD10(d) VD10(e) VD10(f)
   virtual void g0() {} virtual void g1() {} virtual void g2() {} virtual void g3() {} virtual void g4() {}
   virtual void setText(const char *text);   // slot 65 (0x104)
   char _pad0[0x40];                          // vptr (4) + 0x40 = 0x44
   SimManager_g *manager;                     // +0x44
   char _pad1[0x2b8];                         // 0x48..0x2ff
   void *popUpCtrl;                           // +0x300
   void onDeleteNotify(void *object);         // 0x4dd4bc
   void updateFromArrayCtrl();                // 0x4dd3b8
   void onRemove();                           // 0x4dd49c
};
void ComboBox_g::onDeleteNotify(void *object)
{
   if (object == popUpCtrl)
   {
      SimObject__clearNotify(this, popUpCtrl);
      popUpCtrl = 0;
   }
   SimSet__onDeleteNotify(this, object);
}
void ComboBox_g::updateFromArrayCtrl()
{
   setText(((TextList_g *)((ComboPopUp_g *)popUpCtrl)->ac)->getSelectedText());
}
void ComboBox_g::onRemove()
{
   if (popUpCtrl != 0)
      manager->deleteObject(popUpCtrl);
   Control__onRemove(this);
}

// ---- 0x42d8f0 (18 B), twin ? (not found) ----
int *findInt_guess(int *first, int *last, int *value)
{
   for (; first != last && *value != *first; first++)
   {
   }
   return first;
}
