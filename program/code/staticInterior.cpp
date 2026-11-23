// Reconstruction (Starsiege-only; draft of the 1999 StaticInterior source, retail 1.000 0x457854-0x458824; its second class OneShotScoper is
// oneShotScoper.cpp). All names are GUESSES, see staticInterior_p.h.
//
// File bounds (evidence). Start: 0x457728/0x45772c/0x457738 are the inline virtuals of the StaticShape file's SSRenderImage (a 4-byte "return 0", its
// this-adjusting thunk (add eax,-0x224) and the deleting destructor), so the StaticShape file ends at 0x457760; 0x457760-0x457853 is a copy of the
// Axis/Timer helper set (small accessors and Timer::reset/getElapsed callers; not written: the delinker keeps it from retail) that opens this file as
// it opens the vehicle files B/C. 0x457854 is vtable slot 5 of StaticInterior (returns the address of the class's static table 0x6ba62c) and 0x45785c
// its constructor (first user of the vtable 0x6ba77c). Then: destructor 0x4578c0, fnLookup 0x45792c (twin of StaticShape::fnLookup), fnResolve
// 0x457b30 (five "structure::on..." strings), callFn 0x457bf8, the overrides of slots 56/8/9/13/57/58/0/1/11/12/25/26 (0x457c54-0x458194).
// End: the static initialiser/destructor of the registration object (0x458194/0x4581dc: table 0x6ba62c, tag 0x10c), the type descriptors (0x4581ec-
// 0x458338: StaticInterior, SimInteriorShape), create 0x458338, dump 0x458358 ("%8d %s\n"), initFields 0x458374 (a jump into SimNetObject), then the
// communal code of the types the file uses (0x4583a4-0x458824: Vector<LightAnimParam>/Vector<LightThread*>/Vector<InteriorLink> members, the
// SimCollisionItrImage and ITRRender destructors; type descriptor blocks 0x4585b4, 0x458644, 0x458824). OneShotScoper starts at 0x458824 (its
// constructor: first user of the vtable 0x6baa60) and is a second file: its own static table 0x6ba870, its own static initialiser (0x458be4) and
// descriptors; it shares nothing with StaticInterior but the SimNetObject base.
// Status (sint, 2026-11-22): all 20 functions exact; the whole file is swapped (swaps line `staticInterior.cpp 457854 6ba62c`, tools/check_state --full ALL CHECKS PASSED).
// Spellings that mattered: m_pDamageParent (SimShape +0x200) and getIsDestroyed() (m_shapeFlags +0x1fc) for the two flag tests; `type &= ~(solid ? 0x20000 : 0)`;
// `solid` a char (the byte is written as `sio.write(solid ? true : false)` and read as `solid = b == 1` with a UInt8), `team` an unsigned char; `ver >= 3`; processEvent a
// switch with the 0x433 case first; query 0x493 copies `BitSet32 t = type` (as StaticShape's); the three default-argument includes (C38) before the class header.
#include <grdBlock.h>
#include <grdFile.h>
#include "simAction.h"
#include "staticInterior_p.h"
#include "netGhostManager.h"
#include "console.h"
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>
#include <tString.h>

// helper: t (the class's registration object, retail 0x6ba62c; its static initialiser 0x458194 and destructor 0x4581dc are generated)
Persistent::TaggedClass<StaticInterior> StaticInterior::t(0x10c);


// 0x457854 (vtable slot 5)
Persistent::AbstractTaggedClass *StaticInterior::getClass()
{
   return &t;
}

// 0x45785c (constructor)
StaticInterior::StaticInterior()
{
   type |= 0x2000;
   type &= ~4;
   team = 0;
   solid = true;
   resolveFns = true;
   className = 0;
   fn[0] = 0;
   fn[1] = 0;
   fn[2] = 0;
   fn[3] = 0;
   fn[4] = 0;
}

// 0x4578c0 (slot 7)
StaticInterior::~StaticInterior()
{
   delete [] fn[0];
   delete [] fn[1];
   delete [] fn[2];
   delete [] fn[3];
   delete [] fn[4];
}

// 0x45792c (twin job01, same code as StaticShape::fnLookup 0x4504cc): looks a script function up as "<name>::fn", "<className>::fn", then "fn"
void StaticInterior::fnLookup(const char *fn, const char *name, char **result)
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

// 0x457b30 (GUESS name 0.3): looks the five "structure::on..." script functions up again
void StaticInterior::fnResolve()
{
   if (resolveFns)
   {
      delete [] fn[0];
      delete [] fn[1];
      delete [] fn[2];
      delete [] fn[3];
      delete [] fn[4];
      const char *n = getName();
      fnLookup("structure::onAdd", n, &fn[0]);
      fnLookup("structure::onAttacked", n, &fn[1]);
      fnLookup("structure::onEnabled", n, &fn[2]);
      fnLookup("structure::onDisabled", n, &fn[3]);
      fnLookup("structure::onDestroyed", n, &fn[4]);
      resolveFns = false;
   }
}

// 0x457bf8 (GUESS name 0.3, cdecl with a variable argument list: `this` is the first stack argument): runs a script function (unlike StaticShape's, on
// both server and client) with `argc` arguments (the function name `*fnp` first)
const char *StaticInterior::callFn(int argc, char **fnp, ...)
{
   va_list ap;
   va_start(ap, fnp);
   fnResolve();
   const char *argv[16];
   const char *f = *fnp;
   if (!f)
      return 0;
   argv[0] = f;
   for (int i = 1; i < argc; i++)
      argv[i] = va_arg(ap, const char *);
   return Console->execute(argc, argv, 0);
}

// 0x457c54 (slot 56)
void StaticInterior::shapeFlagsChanged()
{
   Parent::shapeFlagsChanged();
   if (getIsDestroyed())
   {
      type &= ~(solid ? 0x20000 : 0);
      callFn(2, &fn[4], idString);
   }
}

// 0x457ca4 (slot 8): event 0x419 asks for a new function lookup, 0x433 is the damage event
bool StaticInterior::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case 0x433:
         return onDamageEvent((const SimDamageEvent *)event);
      case 0x419:
         resolveFns = true;
         break;
   }
   return Parent::processEvent(event);
}

// 0x457cc8 (event 0x433)
bool StaticInterior::onDamageEvent(const SimDamageEvent *ev)
{
   SimShape::onSimDamageEvent(ev);
   if (ev->damageType == 0)
   {
      char buf[8];
      itoa(ev->origin, buf, 10);
      callFn(3, &fn[1], idString, buf);
   }
   return true;
}

// 0x457d18 (slot 9, twin job01)
bool StaticInterior::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case 0x493:
         return onQuery493(query);
      default:
         return Parent::processQuery(query);
   }
}

// 0x457d30 (query 0x493): answers with the type mask and the team byte while solid is set
bool StaticInterior::onQuery493(SimQuery *q)
{
   if (solid)
   {
      SIQuery493 *query = (SIQuery493 *)q;
      BitSet32 t = type;
      query->typeMask = t;
      query->id = team;
      query->f = 2.0f;
      query->g18 = 0;
      return true;
   }
   return false;
}

// 0x457d68 (slot 13)
bool StaticInterior::onAdd()
{
   if (!Parent::onAdd())
      return false;
   if (m_pDamageParent != 0)
      type &= ~(solid ? 0x20000 : 0);
   else
      type |= (solid ? 0x20000 : 0);
   if (manager->isServer())
   {
      resolveFns = true;
      itoa(id, idString, 10);
      callFn(2, &fn[0], idString);
      callFn(2, &fn[2], idString);
   }
   return true;
}

// 0x457e0c (slot 57)
void StaticInterior::setDamageParent(SimShapeGroupRep *parent)
{
   SimShape::setDamageParent(parent);
   if (m_pDamageParent != 0)
   {
      type &= ~(solid ? 0x20000 : 0);
      return;
   }
   type |= (solid ? 0x20000 : 0);
}

// 0x457e54 (slot 58)
void StaticInterior::clearDamageParent()
{
   SimShape::clearDamageParent();
   type |= (solid ? 0x20000 : 0);
}

// helper: siVersion
// the version written by write (retail 0x6ba6c4 = 3: version 3 added the solid byte)
static int siVersion = 3;

// 0x457e78 (slot 0)
Persistent::Base::Error StaticInterior::read(StreamIO &sio, int version, int user)
{
   int ver;
   sio.read(4, &ver);
   sio.read((UInt8 *)&team);
   sio.readCharString((char **)&className);
   if (ver >= 3)
   {
      UInt8 b;
      sio.read(1, &b);
      solid = b == 1;
   }
   return Parent::read(sio, version, user);
}

// 0x457efc (slot 1)
Persistent::Base::Error StaticInterior::write(StreamIO &sio, int version, int user)
{
   int ver = siVersion;
   sio.write(4, &ver);
   char b = team;
   sio.write(1, &b);
   sio.writeCharString(className);
   sio.write(solid ? true : false);
   return Parent::write(sio, version, user);
}

// 0x457f80 (slot 11)
void StaticInterior::inspectRead(Inspect *insp)
{
   char cls[Inspect::MAX_STRING_LEN + 1];
   team = sub_419748(insp);
   insp->read(SI_IDCOMEDIT_ITG_CLASSNAME, cls);
   delete [] (char *)className;
   className = strnew(cls);
   insp->read(SI_IDITG_SENSORABLE, (bool &)solid);
   insp->readDivider();
   Parent::inspectRead(insp);
}

// 0x458040 (slot 12)
void StaticInterior::inspectWrite(Inspect *insp)
{
   sub_4196e4(insp, (unsigned char)team);
   insp->write(SI_IDCOMEDIT_ITG_CLASSNAME, (Inspect::IString)className);
   insp->write(SI_IDITG_SENSORABLE, (bool &)solid);
   insp->writeDivider();
   Parent::inspectWrite(insp);
}

// 0x4580e8 (slot 25)
DWORD StaticInterior::packUpdate(Net::GhostManager *gm, DWORD mask, BitStream *stream)
{
   DWORD ret = Parent::packUpdate(gm, mask, stream);
   stream->writeInt(team, 4);
   stream->writeFlag((bool &)solid);
   return ret;
}

// 0x458130 (slot 26)
void StaticInterior::unpackUpdate(Net::GhostManager *gm, BitStream *stream)
{
   Parent::unpackUpdate(gm, stream);
   team = stream->readInt(4);
   solid = stream->readFlag();
}
