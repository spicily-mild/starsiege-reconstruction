// Twin job job04: guessed reconstructions (all names are guesses).
// Shapes follow the retail 1.000 decompilation; class, member and parent-call names are guesses.

struct ResourceHandle_j04;
struct ResourceManager_j04;
struct ResourceHandle_j04 { char _pad[0x40]; ResourceManager_j04 *manager; };
void ResourceManager_unlock_j04(ResourceManager_j04 *mgr, ResourceHandle_j04 *handle, bool flag);
void *SimResource_loadByTag(void *manager, int tag, bool flag);

// ---- SimpleText::setFont variants (0x4d74fc, 0x4d74c8, 0x4d7414, 0x4d73e0, 0x4d73ac)
#define SETFONT_J04(CLS, TAGOFF, HOFF) \
struct CLS { char _pad0[0x44]; void *manager; char _pad1[TAGOFF - 0x48]; int fontNameTag; \
             char _pad2[HOFF - TAGOFF - 4]; ResourceHandle_j04 *hFont; void setFont(int tag); }; \
void CLS::setFont(int tag) \
{ \
   fontNameTag = tag; \
   ResourceHandle_j04 *&slot = hFont; \
   ResourceHandle_j04 *h = (ResourceHandle_j04 *)SimResource_loadByTag(manager, fontNameTag, true); \
   if (slot) ResourceManager_unlock_j04(slot->manager, slot, 0); \
   slot = h; \
}
SETFONT_J04(SimpleText_j04a, 0x370, 0x3d4)
SETFONT_J04(SimpleText_j04b, 0x368, 0x3d0)
SETFONT_J04(SimpleText_j04c, 0x2fc, 0x364)
SETFONT_J04(SimpleText_j04d, 0x2f8, 0x360)
SETFONT_J04(SimpleText_j04e, 0x2f4, 0x35c)

// ---- TextWrap::setFont (0x501474): as above, then setUpdate()
struct TextWrap_j04 { char _pad0[0x44]; void *manager; char _pad1[0x1bc - 0x48]; int fontNameTag;
                      char _pad2[0x1cc - 0x1c0]; ResourceHandle_j04 *hFont; void setUpdate(); void setFont(int tag); };
void TextWrap_j04::setFont(int tag)
{
   fontNameTag = tag;
   ResourceHandle_j04 *&slot = hFont;
   ResourceHandle_j04 *h = (ResourceHandle_j04 *)SimResource_loadByTag(manager, fontNameTag, true);
   if (slot) ResourceManager_unlock_j04(slot->manager, slot, 0);
   slot = h;
   setUpdate();
}

// ---- Inspect and StreamIO helpers
struct IntPair_j04 { int lo; int hi; };
struct Inspect_j04 { void write(int type, int id, int size, const void *data);
   void writeRange(int id, int lo, int hi) { IntPair_j04 v; v.hi = hi; v.lo = lo; write(3, id, 8, &v); }
   void writeBool(int id, unsigned char b) { unsigned char c = b; write(5, id, 1, &c); } };
#define Inspect_write_j04(insp, type, id, size, data) (insp)->write(type, id, size, data)
void ActiveCtrl_inspectWrite_j04(void *self, Inspect_j04 *insp);
void SoundSource_inspectWrite_j04(void *self, Inspect_j04 *insp);

// ---- TextEdit::inspectWrite (0x50c8bc)
struct TextEdit_j04 { char _pad0[0x1c8]; unsigned char mbNumbersOnly; char _pad1[0x1e4 - 0x1c9]; int maxStrLen;
                      void inspectWrite(Inspect_j04 *insp); };
void TextEdit_j04::inspectWrite(Inspect_j04 *insp)
{
   ActiveCtrl_inspectWrite_j04(this, insp);
   insp->writeRange(0x61aae, 0, maxStrLen);
   insp->writeBool(0x61aaf, mbNumbersOnly);
}

// ---- StreamIO: slot 6 = write, slot 7 = read (vtable offsets 0x18, 0x1c)
struct StreamIO_j04
{
   virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
   virtual void write(int size, void *p);
   virtual void read(int size, void *p);
   void read(int *p) { read(4, p); }
};
int ActiveCtrl_write_j04(void *self, StreamIO_j04 &sio, int version, int user);

// ---- ActiveCtrl::write (0x50c780)
struct ActiveCtrl_j04 { char _pad0[0x1c8]; unsigned char active; char _pad1[0x1e4 - 0x1c9]; int message;
                        int write(StreamIO_j04 &sio, int version, int user); };
int ActiveCtrl_j04::write(StreamIO_j04 &sio, int version, int user)
{
   int v = message;
   sio.write(4, &v);
   unsigned char b = active;
   sio.write(1, &b);
   return ActiveCtrl_write_j04(this, sio, version, user);
}

// ---- SimExplosionTable::lookup(id) (0x50dc4c)
struct SimExplosionRecord_j04 { int id; char _pad[0x5c]; };
struct SimExplosionTable_j04 { char _pad0[0x1ac]; int recordCount; char _pad1[0x8]; SimExplosionRecord_j04 *records;
                               SimExplosionRecord_j04 *lookup(int id); };
SimExplosionRecord_j04 *SimExplosionTable_j04::lookup(int id)
{
   int i = 0;
   int *p = (int *)records;
   while (i < recordCount)
   {
      if (id == *p) return (SimExplosionRecord_j04 *)((char *)records + i * 0x60);
      i++;
      p += 0x18;
   }
   return 0;
}

// ---- SimLight::processEvent (0x50d6a4)
struct SimEvent_j04 { char _pad[0x50]; int type; };
int SimLight_trigger_j04(void *self);
int SimLight_parentEvent_j04(void *self, const SimEvent_j04 *event);
struct SimLight_j04 { int processEvent(const SimEvent_j04 *event); };
int SimLight_j04::processEvent(const SimEvent_j04 *event)
{
   if (event->type != 0) return SimLight_parentEvent_j04(this, event);
   return SimLight_trigger_j04(this);
}

// ---- BayWatch::onIDM_BW_COPY (0x47e534)
struct BayWatch_j04 { void onIDM_BW_COPY(void *hwnd, unsigned int cmd); };
void BayWatch_j04::onIDM_BW_COPY(void *hwnd, unsigned int cmd)
{
}

// ---- SimSky::setMaterialListTag (0x47b0a8)
void Vehicle_loadAIData_j04(void *self);
struct SimSky_j04 { char _pad0[0x44]; void *manager; char _pad1[0x9bc - 0x48]; int matListTag;
                    void load(); void setMaterialListTag(int tag); };
void SimSky_j04::setMaterialListTag(int tag)
{
   matListTag = tag;
   if (manager) load();
}

// ---- SimTerrain bayes evaluate (0x47efd4)
struct BayesNetInstance_j04;
void BayesNetInstance_evaluate_j04(BayesNetInstance_j04 *bn);
struct SimTerrain_j04 { char _pad0[0x770]; BayesNetInstance_j04 *bayes; void updateBoundingBox(); };
void SimTerrain_j04::updateBoundingBox()
{
   if (bayes) BayesNetInstance_evaluate_j04(bayes);
}

// ---- SimSoundSource::inspectWrite (0x4be338)
struct SoundSource_j04 { char _pad0[0x1cc]; int soundId; int channel; void inspectWrite(Inspect_j04 *insp); };
void SoundSource_j04::inspectWrite(Inspect_j04 *insp)
{
   SoundSource_inspectWrite_j04(this, insp);
   insp->writeRange(0x62267, 0, soundId);
   insp->writeRange(0x62268, 0, channel);
}

// ---- PaletteCtrl::read (0x4be3a0) and GuiScanxEntry::read (0x501ca0)
int PaletteCtrl_read_parent_j04(void *self, StreamIO_j04 &sio, int version, int user);
struct PaletteCtrl_j04 { char _pad0[0x1cc]; int palA; int palB;
                         int read(StreamIO_j04 *sio, int version, int user); };
int PaletteCtrl_j04::read(StreamIO_j04 *sio, int version, int user)
{
   sio->read(&palA);
   sio->read(&palB);
   return PaletteCtrl_read_parent_j04(this, *sio, version, user);
}

int GuiScanxEntry_read_parent_j04(void *self, StreamIO_j04 &sio, int version, int user);
struct GuiScanxEntry_j04 { char _pad0[0x1bc]; int fieldA; char _pad1[0x1dc - 0x1c0]; int fieldB;
                           int read(StreamIO_j04 &sio, int version, int user); };
int GuiScanxEntry_j04::read(StreamIO_j04 &sio, int version, int user)
{
   sio.read(&fieldA);
   sio.read(&fieldB);
   return GuiScanxEntry_read_parent_j04(this, sio, version, user);
}

// ---- Control::resize / editResized wrappers (0x5014b4, 0x501460)
void Control_resize_j04(void *self);
void Control_editResized_j04(void *self);
struct Canvas_j04 { void setUpdate(); void resize(); void editResized(); };
void Canvas_j04::resize()
{
   Control_resize_j04(this);
   setUpdate();
}
void Canvas_j04::editResized()
{
   Control_editResized_j04(this);
   setUpdate();
}

// ---- Vehicle vtable slot 63 (0x4391ac): returns a pointer to a local {0, 0, 1.0f} (the twin does not match)
struct Vec3_j04 { float x; float y; float z; };
struct Vehicle_j04 { float *vfunc_63(); };
float *Vehicle_j04::vfunc_63()
{
   Vec3_j04 v;
   v.x = 0;
   v.y = 0;
   v.z = 1;
   return (float *)&v;
}

// ---- 0x47e534 (64 B): the twin (onIDM_BW_COPY, empty) does not match; retail is a float angle wrap into [-pi, pi]
struct AngleWrap_j04 { static float __stdcall wrap(float a); };
float __stdcall AngleWrap_j04::wrap(float a)
{
   if (a > 3.141592653589793)
      a -= 6.2831854820251465f;
   else if (a < -3.141592653589793)
      a = 6.2831854820251465f + a;
   return a;
}

// ---- ProgressCtrl constructor (0x5134c0): base Control at 0 (ctor out of line), second polymorphic base at 0x6c
struct CtlA_j04 { virtual void vfunc0(); char _pad[0x6c - 4]; };
struct Iface_j04 { virtual void vfunc0(); };
struct Control_j04 : CtlA_j04, Iface_j04 { Control_j04(); virtual void vfunc0(); };
struct ProgressCtrl_j04 : Control_j04
{
   char _pad0[0x1ac - 0x70];
   int fieldA;   // 0x1ac
   int fieldB;   // 0x1b0
   int fieldC;   // 0x1b4
   int fieldD;   // 0x1b8
   ProgressCtrl_j04();
};
ProgressCtrl_j04::ProgressCtrl_j04()
{
   fieldA = 0x2983d;
   fieldB = 0x27195;
   fieldD = 0xf7;
   fieldC = 0xf6;
}

// ---- SimContainer constructor (0x513504): base at 0 (ctor out of line), second polymorphic base at 0x6c
struct SimBaseA_j04 { virtual void vfunc0(); char _pad[0x6c - 4]; };
struct SimBase_j04 : SimBaseA_j04, Iface_j04 { SimBase_j04(); virtual void vfunc0(); };
struct SimContainer_j04 : SimBase_j04
{
   char _pad0[0x1bc - 0x70];
   int fieldA;   // 0x1bc
   int fieldB;   // 0x1c0
   char _pad1[0x2d8 - 0x1c4];
   int fieldC;   // 0x2d8
   char _pad2[0x2e0 - 0x2dc];
   int fieldD; int fieldE; int fieldF; int fieldG; int fieldH; int fieldI;   // 0x2e0 .. 0x2f4
   SimContainer_j04();
};
SimContainer_j04::SimContainer_j04()
{
   int zero = 0;
   fieldD = 0x29857;
   fieldE = 0xf6;
   fieldF = 0xf5;
   fieldG = 0xfb;
   fieldH = 0xf7;
   fieldI = 0xf7;
   fieldA = 0x24a47;
   fieldB = 0x24a47;
   fieldC = zero;
}

// 0x501068
int PaletteCtrl2_read_parent_j04(void *self, StreamIO_j04 *sio, int version, int user);
struct PaletteCtrl2_j04 { char _pad0[0x1bc]; int palA; char _pad1[0x1d8 - 0x1c0]; int palB;
                          int read(StreamIO_j04 *sio, int version, int user); };
int PaletteCtrl2_j04::read(StreamIO_j04 *sio, int version, int user)
{
   sio->read(&palA);
   sio->read(&palB);
   return PaletteCtrl2_read_parent_j04(this, sio, version, user);
}
