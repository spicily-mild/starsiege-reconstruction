// Twin job job12: guessed reconstructions. All class and function names are guesses.
// Members at the retail offsets (padding between them); methods defined out of line.

struct SimObject;

// ---- 0x54ee30: SimSoundCockpit::processEvent (event type at +4, SimFrameEnd type 0x420) ----
struct J12Event { int _vptr; int type; };
struct J12Snd {
   virtual bool processEvent(const J12Event *event);
   bool onFrameEnd();
};
bool J12Snd::processEvent(const J12Event *event)
{
   switch (event->type)
   {
      case 0x420:
         return onFrameEnd();
      default:
         break;
   }
   return false;
}

// ---- 0x528e78: paint override, base call then member reset ----
struct J12C1 {
   virtual void paint();
   void wakeBase();
   void resetRegions();
};
void J12C1::paint()
{
   wakeBase();
   resetRegions();
}

// ---- 0x4ff6f4: paint override, inspectRead then helper ----
struct J12C2 {
   virtual void paint();
   void inspectRead();
   void helper();
};
void J12C2::paint()
{
   inspectRead();
   helper();
}

// ---- 0x4ee1cc: paint override, helper then onRemove ----
struct J12C3 {
   virtual void paint();
   void helper();
   void onRemove();
};
void J12C3::paint()
{
   helper();
   onRemove();
}

// ---- 0x4d6550: paint override, onRemove then helper ----
struct J12C4 {
   virtual void paint();
   void onRemove();
   void helper();
};
void J12C4::paint()
{
   onRemove();
   helper();
}

// ---- 0x4bec80: one stack argument (ret 4), passed on to a stdcall helper ----
void __stdcall J12Free(int arg);
struct J12C5 {
   virtual void onActivate(int arg);
};
void J12C5::onActivate(int arg)
{
   register int v = arg;
   J12Free(v);
}

// ---- 0x4592e0: onDeleteNotify, notify object at +0x8c ----
struct J12Ci {
   virtual void onDeleteNotify(SimObject *object);
   char _p[0x88];
   SimObject *notifyObject;
};
void J12Ci::onDeleteNotify(SimObject *object)
{
   if (notifyObject == object)
      notifyObject = 0;
}
