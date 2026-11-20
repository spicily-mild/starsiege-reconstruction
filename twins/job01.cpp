// Twin job job01: guessed reconstructions (all names are guesses).
#include <string.h>
// Offsets are from the retail 1.000 decompilation; class and method names are guesses.

struct StreamIO_g
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void slot5();
   virtual void write(int size, const void *p);   // slot 6 (0x18)
   virtual void read(int size, void *p);          // slot 7 (0x1c)
};

struct Inspect_g
{
   void write(int type, int id, const void *p, int size);  // guessed name
   void read(int type, int id, void *p, int size);         // guessed name
};

struct Point2I_g { int x; int y; };

struct GFXSurface_g
{
   virtual void slot0();
   virtual void slot1();
   virtual void slot2();
   virtual void slot3();
   virtual void slot4();
   virtual void drawBitmap2d(void *bmp, Point2I_g *pt, int flags);  // slot 5 (0x14)
};

struct CMDConsole_g
{
   bool isFunction(const char *fn);
};
extern CMDConsole_g *Console;
#include <tString.h>

struct SimManager_g
{
   char _pad[0x80];
   float currentTime;
};

// ---- SimGui::AnimateBMA (guessed) ----
struct Bitmap_g
{
   char _pad0[0x10];
   int width;
   int height;
   char _pad1[0x30 - 0x18];
   unsigned attribute;
};

int BmaSet_index_g(void *bma, int i);   // retail 0x648254

struct BmaSet_g
{
   Bitmap_g **bitmaps;   // +0x00
   int _p4;
   int sparse;           // +0x08
   int numBitmaps;       // +0x0c

   int getCount() { return numBitmaps; }
   Bitmap_g *getBitmap(int i)
   {
      if (sparse == 0)
         return bitmaps[i];
      int j = BmaSet_index_g(this, i);
      if (j == -1)
         return 0;
      return bitmaps[j];
   }
};

struct BmaRes_g
{
   char _pad0[0x14];
   BmaSet_g *bma;        // +0x14
   char _pad1[0x40 - 0x18];
   void *manager;        // +0x40
};

BmaRes_g *SimResource_loadByTag(void *mgr, int tag, bool flag);   // guessed
struct ResourceManager_g
{
   void unlock(BmaRes_g *res, int flag);   // guessed
};
void Control_setUpdate(void *self);                              // guessed

void SimpleText__inspectWrite(void *self, Inspect_g *insp);
void SimpleText__inspectRead(void *self, Inspect_g *insp);
bool SimpleText__onAdd(void *self);
int SimpleText__read(void *self, StreamIO_g *sio, int version, int user);
void SimpleText__write(void *self, StreamIO_g *sio, int version, int user);

struct AnimateBMA_g
{
   virtual void vslot0();
   virtual void vslot1();
   virtual void vslot2();
   virtual void vslot3();
   virtual void vslot4();
   virtual void vslot5();
   virtual void vslot6();
   virtual void vslot7();
   virtual void vslot8();
   virtual void vslot9();
   virtual void vslot10();
   virtual void vslot11();
   virtual void vslot12();
   virtual void vslot13();
   virtual void vslot14();
   virtual void vslot15();
   virtual void vslot16();
   virtual void vslot17();
   virtual void vslot18();
   virtual void vslot19();
   virtual void vslot20();
   virtual void vslot21();
   virtual void vslot22();
   virtual void vslot23();
   virtual void vslot24();
   virtual void vslot25();
   virtual void vslot26();
   virtual void vslot27();
   virtual void vslot28();
   virtual void vslot29();
   virtual void vslot30();
   virtual void vslot31();
   virtual void vslot32();
   virtual void vslot33();
   virtual void vslot34();
   virtual void vslot35();
   virtual void vslot36();
   virtual void vslot37();
   virtual void vslot38();
   virtual void setVisible(bool v);          // slot 39 (0x9c)
   char _pad0[0x40];
   SimManager_g *manager;   // +0x44
   char _pad1[0x190 - 0x48];
   unsigned char visBits;   // +0x190, bit 0 = visible (guessed)
   char _pad2[0x1a4 - 0x191];
   int extentX;             // +0x1a4
   int extentY;             // +0x1a8
   char _pad3[0x2e0 - 0x1ac];
   BmaRes_g *hBma;          // +0x2e0
   float lastFrameTime;     // +0x2e4 (SimTime)
   int frame;               // +0x2e8
   int bmaTag;              // +0x2ec
   float timePerFrame;      // +0x2f0
   int sleepBetweenLoop;    // +0x2f4
   unsigned char animating; // +0x2f8
   bool looping;            // +0x2f9

   bool isVisible() { return (visBits & 1) != 0; }
   void doNotLoop();
   void loadBma(int _bmaTag);
   bool onAdd();
   void onPreRender();
   void onRender(GFXSurface_g *sfc, Point2I_g offset, const void *box);
   void inspectWrite(Inspect_g *insp);
   int read(StreamIO_g *sio, int version, int user);
};

void AnimateBMA_g::loadBma(int _bmaTag)
{
   bmaTag = _bmaTag;
   BmaRes_g **piVar1 = &hBma;
   BmaRes_g *nu = SimResource_loadByTag(manager, _bmaTag, true);
   BmaRes_g *old = *piVar1;
   if (old != 0)
      ((ResourceManager_g *)old->manager)->unlock(old, 0);
   *piVar1 = nu;
   bool bVar4;
   if (*piVar1 == 0 || (*piVar1)->bma == 0)
      bVar4 = false;
   else
      bVar4 = true;
   if (bVar4)
   {
      for (int i = 0; i < (*piVar1)->bma->numBitmaps; i++)
         (*piVar1)->bma->getBitmap(i)->attribute |= 1;
      extentX = (*piVar1)->bma->getBitmap(0)->width;
      extentY = (*piVar1)->bma->getBitmap(0)->height;
   }
}

bool AnimateBMA_g::onAdd()
{
   if (!SimpleText__onAdd(this))
      return false;

   lastFrameTime = manager->currentTime;
   loadBma(bmaTag);
   if (!looping)
      doNotLoop();
   return true;
}

void AnimateBMA_g::onPreRender()
{
   bool bVar1;
   bool bVis = (visBits & 1) != 0;
   if (bVis)
   {
      if (hBma == 0 || hBma->bma == 0)
         bVar1 = false;
      else
         bVar1 = true;
      if (bVar1 && (looping || animating))
      {
         if (timePerFrame < manager->currentTime - lastFrameTime)
         {
            frame++;
            if (frame >= hBma->bma->getCount() + sleepBetweenLoop)
            {
               frame = 0;
               if (!looping)
               {
                  animating = 0;
                  setVisible(false);
               }
            }
            lastFrameTime = manager->currentTime;
            Control_setUpdate(this);
         }
      }
   }
}

void AnimateBMA_g::onRender(GFXSurface_g *sfc, Point2I_g offset, const void *box)
{
   if (hBma == 0 || hBma->bma == 0)
      return;
   if (frame < hBma->bma->getCount())
      sfc->drawBitmap2d(hBma->bma->getBitmap(frame), &offset, 0);
   else
      sfc->drawBitmap2d(hBma->bma->getBitmap(hBma->bma->getCount() - 1), &offset, 0);
}

int AnimateBMA_g::read(StreamIO_g *sio, int version, int user)
{
   int dummy;
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   sio->read(4, &dummy);
   looping = !dummy;
   sio->read(4, &sleepBetweenLoop);
   sio->read(4, &timePerFrame);
   sio->read(4, &bmaTag);
   return SimpleText__read(this, sio, version, user);
}

void AnimateBMA_g::inspectWrite(Inspect_g *insp)
{
   SimpleText__inspectWrite(this, insp);
   struct PbaTag { unsigned char flag; char name[0x53]; int tag; } pba;
   const char *tagName = "IDPBA*";
   pba.flag = 1;
   if (tagName)
      strcpy(pba.name, tagName);
   else
      pba.name[0] = 0;
   pba.tag = bmaTag;
   insp->write(7, 0x10c8fb, &pba, 0x58);
   insp->write(4, 0x10c8f4, &timePerFrame, 4);
   struct { int a; int b; } two;
   two.a = 0;
   two.b = sleepBetweenLoop;
   insp->write(3, 0x10c8f4, &two, 8);
   unsigned char loopFlag = looping;
   insp->write(5, 0x10c8f4, &loopFlag, 1);
}

void AnimateBMA_g::setVisible(bool v) { (void)v; }

// ---- SimGui::HudButton / HudForceExitButton (guessed) ----

struct HudButton_g
{
   char _pad0[0x2e0];
   bool produce3DMouseEvents;   // +0x2e0
   int read(StreamIO_g *sio, int version, int user);     // 0x50aaf8
   void write(StreamIO_g *sio, int version, int user);   // 0x50aab4
   void inspectWrite(Inspect_g *insp);                   // 0x50ab84
   void inspectRead(Inspect_g *insp);                    // 0x50ab58
};

struct HudForceExitButton_g
{
   char _pad0[0x2e4];
   bool produce3DMouseEvents;   // +0x2e4
   int read(StreamIO_g *sio, int version, int user);     // 0x50ac94
   void write(StreamIO_g *sio, int version, int user);   // 0x50ac50
   void inspectWrite(Inspect_g *insp);                   // 0x50ac18
   void inspectRead(Inspect_g *insp);                    // 0x50abec
};

// 0x50aaf8
int HudButton_g::read(StreamIO_g *sio, int version, int user)
{
   bool *local_c = &produce3DMouseEvents;
   char local_d = 0;
   sio->read(1, &local_d);
   *local_c = local_d != 0;
   return SimpleText__read(this, sio, version, user);
}

// 0x50aab4
void HudButton_g::write(StreamIO_g *sio, int version, int user)
{
   unsigned char local_9 = produce3DMouseEvents;
   sio->write(1, &local_9);
   SimpleText__write(this, sio, version, user);
}

// 0x50ab84
void HudButton_g::inspectWrite(Inspect_g *insp)
{
   SimpleText__inspectWrite(this, insp);
   unsigned char local_c = produce3DMouseEvents;
   insp->write(5, 0x61a96, &local_c, 1);
}

// 0x50ab58
void HudButton_g::inspectRead(Inspect_g *insp)
{
   SimpleText__inspectRead(this, insp);
   insp->read(5, 0x61a96, &produce3DMouseEvents, 1);
}

// 0x50ac94
int HudForceExitButton_g::read(StreamIO_g *sio, int version, int user)
{
   bool *local_c = &produce3DMouseEvents;
   char local_d = 0;
   sio->read(1, &local_d);
   *local_c = local_d != 0;
   return ((HudButton_g *)this)->read(sio, version, user);
}

// 0x50ac50
void HudForceExitButton_g::write(StreamIO_g *sio, int version, int user)
{
   unsigned char local_9 = produce3DMouseEvents;
   sio->write(1, &local_9);
   ((HudButton_g *)this)->write(sio, version, user);
}

// 0x50ac18
void HudForceExitButton_g::inspectWrite(Inspect_g *insp)
{
   ((HudButton_g *)this)->inspectWrite(insp);
   unsigned char local_c = produce3DMouseEvents;
   insp->write(5, 0x61a96, &local_c, 1);
}

// 0x50abec
void HudForceExitButton_g::inspectRead(Inspect_g *insp)
{
   ((HudButton_g *)this)->inspectRead(insp);
   insp->read(5, 0x61a96, &produce3DMouseEvents, 1);
}

// ---- SimStarField / StaticShape / StaticInterior / EditControl (guessed) ----
struct SimStarField_g
{
   char _pad0[0x360];
   unsigned char bottomVisible;   // +0x360
   void setMaskBits(unsigned int bits);
   void setBottomVisible(bool v);
};

// 0x4570f0
void SimStarField_g::setBottomVisible(bool v)
{
   bottomVisible = v;
   setMaskBits(0x80000);
}

struct SimQuery_g { int type; };
void SimInteriorShape__processQuery(void *self, SimQuery_g *q);   // guessed
void StaticInterior__onTransform(void *self);                    // guessed

struct StaticInterior_g
{
   char _pad0[1];
   void processQuery(SimQuery_g *query);
};

// 0x457d18
void StaticInterior_g::processQuery(SimQuery_g *query)
{
   switch (query->type)
   {
      case 0x493:
         StaticInterior__onTransform(this);
         return;
      default:
         SimInteriorShape__processQuery(this, query);
         return;
   }
}

struct Control_g { int dummy; };
struct EditControl_g
{
   char _pad0[0x984];
   int selCount;          // +0x984
   char _pad1[0x990 - 0x988];
   Control_g **selData;   // +0x990
   bool selectionContains(Control_g *ctrl);
};

// 0x479fbc
bool EditControl_g::selectionContains(Control_g *ctrl)
{
   Control_g **i;
   for (i = selData; i != selData + selCount; i++)
      if (ctrl == *i)
         return true;
   return false;
}

// ---- StaticShape / SimTrigger-like lookups (guessed) ----
struct StaticShape_g
{
   char _pad0[4];
   const char *name;             // +0x04
   char _pad1[0x334 - 0x08];
   unsigned char resolve;        // +0x334
   char _pad2[0x344 - 0x335];
   const char *className;        // +0x344
   char *onAddFn;                // +0x348
   char *onAttackedFn;           // +0x34c
   char *onEnabledFn;            // +0x350
   char *onDisabledFn;           // +0x354
   char *onDestroyedFn;          // +0x358
   char *onScanFn;               // +0x35c
   void fnLookup(const char *fn, const char *name, char **result);   // 0x4504cc
   void fnResolve();                                                  // 0x4506d0
};

struct StaticShapeB_g
{
   char _pad0[0x338];
   const char *className;        // +0x338
   void fnLookup(const char *fn, const char *name, char **result);   // 0x4782a4
};

struct StaticShapeC_g
{
   char _pad0[0x488];
   const char *className;        // +0x488
   void fnLookup(const char *fn, const char *name, char **result);   // 0x45792c
};

// fnLookup body (guessed class StaticShape_g)
void StaticShape_g::fnLookup(const char *fn, const char *name, char **result)
{
   *result = 0;
   char function[256];
   if (name)
   {
      strcpy(function, name);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function, className);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}

// fnLookup body (guessed class StaticShapeB_g)
void StaticShapeB_g::fnLookup(const char *fn, const char *name, char **result)
{
   *result = 0;
   char function[256];
   if (name)
   {
      strcpy(function, name);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function, className);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}

// fnLookup body (guessed class StaticShapeC_g)
void StaticShapeC_g::fnLookup(const char *fn, const char *name, char **result)
{
   *result = 0;
   char function[256];
   if (name)
   {
      strcpy(function, name);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function, className);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}

// 0x4506d0
void StaticShape_g::fnResolve()
{
   if (resolve)
   {
      delete [] onAddFn;
      delete [] onAttackedFn;
      delete [] onEnabledFn;
      delete [] onDisabledFn;
      delete [] onDestroyedFn;
      delete [] onScanFn;

      const char *n = name;
      fnLookup("structure::onAdd", n, &onAddFn);
      fnLookup("structure::onAttacked", n, &onAttackedFn);
      fnLookup("structure::onEnabled", n, &onEnabledFn);
      fnLookup("structure::onDisabled", n, &onDisabledFn);
      fnLookup("structure::onDestroyed", n, &onDestroyedFn);
      fnLookup("structure::onScan", n, &onScanFn);
      resolve = 0;
   }
}
