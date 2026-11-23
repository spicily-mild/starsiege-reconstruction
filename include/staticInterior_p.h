// Reconstruction (private header of staticInterior*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared
// StaticInterior is unknown. Every name is a GUESS (confidence 0.3-0.5, from the script names "structure::onAdd" ... and the sibling StaticShape).
//
// Layout evidence: retail RTTI StaticInterior 1,188 B (0x4a4), base SimInteriorShape; the Tribes class (simInteriorShape.h) ends at 0x47c (the
// constructor 0x45785c writes its own first member at 0x47c). Own members 0x47c-0x4a4, from the constructor 0x45785c, the destructor 0x4578c0
// (five frees: 0x48c..0x49c), fnResolve 0x457b30, callFn 0x457bf8, onAdd 0x457d68 and read/write/inspect/pack/unpack:
//   0x47c bool   resolveFns   set by onAdd and by event 0x419, cleared by fnResolve (the script function names are looked up again)
//   0x47d char[11] idString   itoa(object id) text passed to the script functions as the first argument (0x457d68: itoa(id, this+0x47d, 10))
//   0x488 char *className     the class name tried second by fnLookup (twin 0x45792c; read/write persist it; inspector id 1010001)
//   0x48c..0x49c char *fn[5]  structure::onAdd / onAttacked / onEnabled / onDisabled / onDestroyed (StaticShape has the same five plus onScan)
//   0x4a0 bool   solid        (GUESS name 0.3; the inspector id 400058 "sensorable") when set the type flag 0x20000 is cleared while the shape is
//                             alive and set when it is destroyed/has no damage parent; query 0x493 answers only while it is set
//   0x4a1 char  team          (GUESS 0.4: read by sub_419748 and written by sub_4196e4, the team selection of the inspector)
#ifndef _STATICINTERIOR_P_H_
#define _STATICINTERIOR_P_H_
#include "simBase.h"
#include "simInteriorShape.h"
#include "simDamageEv.h"
#include "inspect.h"
#include "tVector.h"
#include "bitstream.h"
#include "streamio.h"

extern char sub_419748(Inspect *insp);                  // 0x419748 (inspector: reads the team selection; another file; GUESS 0.4)
extern void sub_4196e4(Inspect *insp, int team);       // 0x4196e4 (inspector: writes the team selection; GUESS 0.4)

enum SIInspectIds { SI_IDITG_SENSORABLE = 400058, SI_IDCOMEDIT_ITG_CLASSNAME = 1010001 };

// query 0x493 (as in staticShape_p.h Query493): +4 type mask, +8 id byte, +0xc 2.0f, +0x18 0
struct SIQuery493 : SimQuery { unsigned typeMask; char id; char pad9[3]; float f; int g10; int g14; int g18; };

class StaticInterior : public SimInteriorShape
{
public:
   typedef SimInteriorShape Parent;
   bool        resolveFns;                 // +0x47c
   char        idString[11];               // +0x47d
   char       *className;                  // +0x488
   char       *fn[5];                      // +0x48c .. 0x49c
   char        solid;                      // +0x4a0
   unsigned char team;                       // +0x4a1
   char        pad4a2[2];

   static Persistent::TaggedClass<StaticInterior> t;   // 0x6ba62c (tag 0x10c)
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x457854

   StaticInterior();                                    // 0x45785c
   ~StaticInterior();                                   // slot 7, 0x4578c0
   void  fnLookup(const char *fn, const char *name, char **result);   // 0x45792c (twin job01)
   void  fnResolve();                                   // 0x457b30
   const char *callFn(int argc, char **fnp, ...);       // 0x457bf8 (cdecl, `this` first stack argument)
   bool  onDamageEvent(const SimDamageEvent *ev);       // 0x457cc8
   bool  onQuery493(SimQuery *q);                       // 0x457d30

   void  shapeFlagsChanged();                           // slot 56, 0x457c54
   bool  processEvent(const SimEvent *event);           // slot 8, 0x457ca4
   bool  processQuery(SimQuery *query);                 // slot 9, 0x457d18
   bool  onAdd();                                       // slot 13, 0x457d68
   void  setDamageParent(SimShapeGroupRep *);           // slot 57, 0x457e0c
   void  clearDamageParent();                           // slot 58, 0x457e54
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x457e78
   Persistent::Base::Error write(StreamIO &sio, int version, int user);   // slot 1, 0x457efc
   void  inspectRead(Inspect *insp);                    // slot 11, 0x457f80
   void  inspectWrite(Inspect *insp);                   // slot 12, 0x458040
   DWORD packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream);   // slot 25, 0x4580e8
   void  unpackUpdate(Net::GhostManager *gm, BitStream *stream);             // slot 26, 0x458130
};
#endif
