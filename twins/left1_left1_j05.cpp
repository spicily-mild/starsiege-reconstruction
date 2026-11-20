// Twin job job05: guessed reconstructions (all names are guesses).
#include <string.h>
#include <new.h>

typedef struct HWND__ *HWND;
typedef unsigned int UINT;

// ---- PaletteCtrl::read (0x501068)
struct StreamIO_g {
   virtual void v0() {} virtual void v1() {} virtual void v2() {}
   virtual void v3() {} virtual void v4() {} virtual void v5() {} virtual void v6() {}
   virtual void read(int size, void *p) {}
};
struct GuiEncyEntry_g
{
   virtual int read(StreamIO_g *sio, int version, int user);
   char _pad[0x1bc - 4];
};
struct PaletteCtrl_g : GuiEncyEntry_g
{
   int palTag;
   char _pad2[0x1d8 - 0x1c0];
   int palTagB;
   virtual int read(StreamIO_g *sio, int version, int user);
};
int PaletteCtrl_g::read(StreamIO_g *sio, int version, int user)
{
   sio->read(4, &palTag);
   sio->read(4, &palTagB);
   GuiEncyEntry_g::read(sio, version, user);
}

// ---- TextWrap::setFont (0x500834)
struct ResourceManager_g;
struct SimResource_g
{
   char _pad[0x40];
   ResourceManager_g *manager;
   static SimResource_g *loadByTag(ResourceManager_g *mgr, int tag, bool flag);
};
struct ResourceManager_g
{
   void unlock(SimResource_g *res, int flag);
};
struct TextWrap_g
{
   virtual void v0() {}
   char _pad0[0x44 - 4];
   ResourceManager_g *manager;
   char _pad1[0x1bc - 0x48];
   int fontNameTag;
   char _pad2[0x1cc - 0x1c0];
   SimResource_g *hFont;
   void setUpdate();
   void setFont(int tag);
};
void TextWrap_g::setFont(int tag)
{
   fontNameTag = tag;
   SimResource_g *newFont = SimResource_g::loadByTag(manager, tag, true);
   SimResource_g *oldFont = hFont;
   if (oldFont != 0)
      oldFont->manager->unlock(oldFont, 0);
   hFont = newFont;
   setUpdate();
}

// ---- Control base (slot 59 = onKeyDown, slots 60/61 = resize/editResized)
struct Event_g { int x; };
struct Control_g
{
   virtual void v0() {}
   virtual void v1() {}
   virtual void v2() {}
   virtual void v3() {}
   virtual void v4() {}
   virtual void v5() {}
   virtual void v6() {}
   virtual void v7() {}
   virtual void v8() {}
   virtual void v9() {}
   virtual void v10() {}
   virtual void v11() {}
   virtual void v12() {}
   virtual void v13() {}
   virtual void v14() {}
   virtual void v15() {}
   virtual void v16() {}
   virtual void v17() {}
   virtual void v18() {}
   virtual void v19() {}
   virtual void v20() {}
   virtual void v21() {}
   virtual void v22() {}
   virtual void v23() {}
   virtual void v24() {}
   virtual void v25() {}
   virtual void v26() {}
   virtual void v27() {}
   virtual void v28() {}
   virtual void v29() {}
   virtual void v30() {}
   virtual void v31() {}
   virtual void v32() {}
   virtual void v33() {}
   virtual void v34() {}
   virtual void v35() {}
   virtual void v36() {}
   virtual void v37() {}
   virtual void v38() {}
   virtual void v39() {}
   virtual void v40() {}
   virtual void v41() {}
   virtual void v42() {}
   virtual void v43() {}
   virtual void v44() {}
   virtual void v45() {}
   virtual void v46() {}
   virtual void v47() {}
   virtual void v48() {}
   virtual void v49() {}
   virtual void v50() {}
   virtual void v51() {}
   virtual void v52() {}
   virtual void v53() {}
   virtual void v54() {}
   virtual void v55() {}
   virtual void v56() {}
   virtual void v57() {}
   virtual void v58() {}
   virtual void onKeyDown(const Event_g &e) {}
   virtual void resize();
   virtual void editResized();
   Control_g();
   virtual ~Control_g();
   char _pad[0x68];
};

// ---- Canvas::resize / editResized (0x500874, 0x500820)
struct Canvas_g : Control_g
{
   void resetUpdateRegions();
   virtual void resize();
   virtual void editResized();
};
void Canvas_g::resize()
{
   Control_g::resize();
   resetUpdateRegions();
}
void Canvas_g::editResized()
{
   Control_g::editResized();
   resetUpdateRegions();
}

// ---- HudMtrShields / HudMtrSelectPopUp deleting dtors (0x4cb024, 0x4cadc4)
void HudMtr_body_guess();
struct HudField_g
{
   char _pad[0x10];
   ~HudField_g();
};
struct HudElem_g
{
   char _pad[0x28];
   ~HudElem_g();
};
struct HudMtrShields_g : Control_g
{
   char _pad[0x238 - 0x6c];
   HudField_g field;
   HudElem_g elems[2];
   virtual ~HudMtrShields_g();
};
HudMtrShields_g::~HudMtrShields_g()
{
}
struct HudMtrSelectPopUp_g : Control_g
{
   char _pad[0x238 - 0x6c];
   HudField_g field;
   HudElem_g elems[2];
   virtual ~HudMtrSelectPopUp_g();
};
HudMtrSelectPopUp_g::~HudMtrSelectPopUp_g()
{
}

// ---- GFXSoftwareDevice deleting dtor and create (0x6260ec, 0x6261bc)
struct GFXLockHolder_g
{
   char _pad[8];
   ~GFXLockHolder_g();
};
struct GFXDevice_g
{
   virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
   virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
   virtual void disable();
   virtual ~GFXDevice_g();
   char _pad[0x10];
   bool enabled;
   char _pad2[3];
};
struct GFXSoftwareDevice_g : GFXDevice_g
{
   GFXLockHolder_g holder;
   char _tail[0x40 - 0x20];
   GFXSoftwareDevice_g(HWND hApp, HWND hSurface);
   virtual ~GFXSoftwareDevice_g();
   static GFXDevice_g *create(HWND hApp, HWND hSurface);
};
GFXSoftwareDevice_g::~GFXSoftwareDevice_g()
{
   if (enabled)
      disable();
}
GFXDevice_g *GFXSoftwareDevice_g::create(HWND hApp, HWND hSurface)
{
   GFXDevice_g *gwsurface = new GFXSoftwareDevice_g(hApp, hSurface);
   return gwsurface;
}

// ---- GFXGlideDevice disable and lock (0x626220, 0x626128)
struct GFXSurface_g
{
   virtual void s0() {} virtual void s1() {}
   virtual void lockSurface() {}
   virtual void s3() {}
   virtual ~GFXSurface_g();
   char _pad[0x5c - 4];
   int lockCount;
   void lock() { if (lockCount++ == 0) lockSurface(); }
};
struct GFXGlideDevice_g : GFXDevice_g
{
   char _pad[0x3c - 0x18];
   GFXSurface_g *m_pSurface;
   virtual void disable();
   void lock(int mode);
};
void GFXGlideDevice_g::disable()
{
   delete m_pSurface;
   m_pSurface = 0;
   enabled = false;
}
void GFXGlideDevice_g::lock(int mode)
{
   if (m_pSurface)
      m_pSurface->lock();
}

// ---- CMDerror (0x5afa68)
struct CMDConsole_g
{
   static CMDConsole_g *getLocked();
   void printf(const char *fmt, ...);
};
extern const char *fileName;
extern int lineIndex;
void CMDerror(char * s, ...)
{
   s;
   CMDConsole_g::getLocked()->printf("****************************************************************** %s Line: %d - SYNTAX ERROR.",
      fileName, lineIndex);
}

// ---- IRCClient::findPerson (0x5aed14)
struct Person_g { char _pad[0xc]; char *nick; };
struct PersonVec_g
{
   int count;
   char _pad[0xc - 4];
   Person_g **data;
   Person_g **begin() { return data; }
   Person_g **end() { return data + count; }
};
struct IRCClient_g
{
   char _pad0[0xa0];
   PersonVec_g people;
   Person_g *findPerson(const char *nick);
};
Person_g *IRCClient_g::findPerson(const char *nick)
{
   Person_g **itr;
   for (itr = people.begin(); itr != people.end(); itr++)
      if (stricmp((*itr)->nick, nick) == 0)
         return *itr;
   return 0;
}

// ---- GuiFancyScrollList ctor (0x4f9ee0)
struct Responder_g
{
   virtual void onMouseDown() {}
   char _pad[0x140 - 4];
};
struct P2_g { int x, y; void set(int a, int b) { x = a; y = b; } };
struct Control2_g : Control_g, Responder_g { Control2_g(); };
struct GuiFancyScrollList_g : Control2_g
{
   int f1ac; int f1b0; int f1b4;
   P2_g p1;
   int _padq[2];
   P2_g p2;
   int f1d0; int f1d4; int f1d8;
   GuiFancyScrollList_g();
};
GuiFancyScrollList_g::GuiFancyScrollList_g()
{
   f1ac = 0;
   f1b4 = 0;
   f1b0 = 0;
   p1.set(0, 0);
   p2.set(0, 0);
   f1d8 = 0x29811;
   f1d0 = 0xf0;
   f1d4 = 0xee;
}

// ---- ArrayCtrl::onKeyRepeat (0x4f7ffc)
struct Responder14_g
{
   virtual void onMouseDown() {}
   char _pad[0x14 - 4];
};
struct RootCanvas_g
{
   char _pad[0x268];
   Responder14_g *firstResponder;
   Responder14_g *getFirstResponder() const { return firstResponder; }
};
struct ArrayCtrl_g : Control_g, Responder14_g
{
   RootCanvas_g *root;
   void onKeyRepeat(const Event_g &e);
};
void ArrayCtrl_g::onKeyRepeat(const Event_g &e)
{
   if (root->getFirstResponder() == this)
      onKeyDown(e);
}

// ---- BayWatch::onIDM_BW_DEBUG (0x517170)
struct BayWatch_g
{
   void onIDM_BW_DEBUG(HWND, UINT);
};
void BayWatch_g::onIDM_BW_DEBUG(HWND, UINT)
{
   void m_Point3F_lenf();
   m_Point3F_lenf();
}

// ---- SimTed::onAdd (0x51f820)
struct SimObject_g
{
   virtual bool onAdd();
};
struct HudMtrAimReticle_g : SimObject_g
{
   void addToSet(int setId);
   bool onAdd();
};
bool HudMtrAimReticle_g::onAdd()
{
   if (!SimObject_g::onAdd())
      return false;
   addToSet(0);
   addToSet(1);
   return true;
}

// ---- SimTimerSet::onAdd (0x461ba8, 0x4619d8)
struct SimEventA_g
{
   virtual void pa();
   int type;
   SimEventA_g() {}
};
struct EvM1_g { int v; EvM1_g() { v = 0; } };
struct EvM2_g { int a, b, c; EvM2_g() { a = 0; b = -1; c = 0; } };
struct SimEventB_g : SimEventA_g
{
   EvM1_g m1;
   float time;
   EvM2_g m2;
   int f7;
   virtual void pb();
};
struct SimTimeEvent_g : SimEventB_g
{
   SimTimeEvent_g()
   {
      type = 0x400;
   }
   virtual void pc();
};
struct SimManager_g
{
   char _pad[0x80];
   float currentTime;
};
struct SimTimerSetBase_g
{
   virtual void v0() {}
   virtual void v1() {}
   virtual void v2() {}
   virtual void v3() {}
   virtual void v4() {}
   virtual void v5() {}
   virtual void v6() {}
   virtual void v7() {}
   virtual void v8() {}
   virtual void v9() {}
   virtual void v10() {}
   virtual void v11() {}
   virtual void v12() {}
   virtual void v13() {}
   virtual void v14() {}
   virtual void v15() {}
   virtual void v16() {}
   virtual void v17() {}
   virtual void v18() {}
   virtual void v19() {}
   virtual void postEvent(SimTimeEvent_g *ev, int when);
   char _pad0[0x44 - 4];
   SimManager_g *manager;
   char _pad1[0x60 - 0x48];
   float timerInterval;
   bool baseOnAdd();
};
struct SSTimerSet_DoubleSet_g : SimTimerSetBase_g
{
   bool onAdd();
};
bool SSTimerSet_DoubleSet_g::onAdd()
{
   SimTimerSetBase_g *self = this;
   float t = manager->currentTime + timerInterval;
   SimTimeEvent_g *ev = new SimTimeEvent_g;
   ev->time = t;
   self->postEvent(ev, 0);
   return baseOnAdd();
}
struct SSTimerSet_FullSet_g : SimTimerSetBase_g
{
   bool onAdd();
};
bool SSTimerSet_FullSet_g::onAdd()
{
   SimTimerSetBase_g *self = this;
   float t = manager->currentTime + timerInterval;
   SimTimeEvent_g *ev = new SimTimeEvent_g;
   ev->time = t;
   self->postEvent(ev, 0);
   return baseOnAdd();
}

// ---- Shadow::blurBitmap (0x40fe7c)
struct Shadow_g
{
   void blurBitmap(int blurMethod);
};
void Shadow_g::blurBitmap(int blurMethod)
{
   if (blurMethod == 1) { CMDConsole_g::getLocked()->printf("blur 1"); return; }
   if (blurMethod == 2) { CMDConsole_g::getLocked()->printf("blur 2"); return; }
   if (blurMethod == 3) { CMDConsole_g::getLocked()->printf("blur 3"); return; }
   if (blurMethod == 4) { CMDConsole_g::getLocked()->printf("blur 4"); return; }
}

// ---- SimVolumetric::leaveContainer / processEvent (0x66091c, 0x660584)
struct SimContainer_g
{
   virtual void leaveContainer(SimContainer_g *obj);
};
struct SimMovement_g : SimContainer_g
{
   void removeForce(int force);
};
struct SimEvent_g
{
   int pad0;
   int type;
};
struct SimVolumetric_g : SimContainer_g
{
   virtual void leaveContainer(SimContainer_g *obj);
   int processEvent(const SimEvent_g *event);
   int onSimObjectTransformEvent(const SimEvent_g *event);
   int onSimEditEvent(const SimEvent_g *event);
};
void SimVolumetric_g::leaveContainer(SimContainer_g *obj)
{
   if (SimMovement_g *mobj = dynamic_cast<SimMovement_g *>(obj))
      mobj->removeForce(2);
   SimContainer_g::leaveContainer(obj);
}
int SimVolumetric_g::processEvent(const SimEvent_g *event)
{
   switch (event->type)
   {
      case 0x405:
         return onSimObjectTransformEvent(event);
      case 0x419:
         return onSimEditEvent(event);
      default:
         return 0;
   }
}

// ---- SimMarker::onSimImageTransformQuery (0x6603dc)
struct Transform_g { int d[13]; };
struct SimImageTransformQuery_g { int type; Transform_g transform; };
struct SimMarker_g
{
   virtual void v0() {}
   char _pad[0x110 - 4];
   Transform_g xform;
   bool onSimImageTransformQuery(SimImageTransformQuery_g *query);
};
bool SimMarker_g::onSimImageTransformQuery(SimImageTransformQuery_g *query)
{
   query->transform = xform;
   return true;
}

// 0x6260ec : base GFXDevice deleting dtor (own vtable, holder member at 0x18)
struct GFXDeviceB_g
{
   virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
   virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
   virtual void disable();
   virtual ~GFXDeviceB_g();
   char _pad[0x10];
   bool enabled;
   char _pad2[3];
   GFXLockHolder_g holder;
};
GFXDeviceB_g::~GFXDeviceB_g()
{
   if (enabled)
      disable();
}
