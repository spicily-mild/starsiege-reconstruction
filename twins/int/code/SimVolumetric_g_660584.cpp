// Reconstruction (partial file, twin integration). Retail 1.000 0x660584-0x6605a4 (1 function, 33 B, no _DATA).
// Code from recon/twins/left1_left1_j05.cpp (twin left1 job05: SimVolumetric::processEvent, verified SAME-SHAPE by scripts/twin_verify.py).
// Class, member and file names are GUESSES (confidence 0.3): the volumetric's event dispatch (transform and edit events).
// No base class and no virtual specifier here (the event handler is virtual in retail; the vtable stays in retail).
// The two handlers are delinked (any name); the type at +4 of the event.
struct SimEvent_g
{
   int pad0;
   int type;
};
struct SimVolumetric_g
{
   int processEvent(const SimEvent_g *event);
   int onSimObjectTransformEvent(const SimEvent_g *event);
   int onSimEditEvent(const SimEvent_g *event);
};

// 0x660584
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
