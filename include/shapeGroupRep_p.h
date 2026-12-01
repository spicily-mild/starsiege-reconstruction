// Reconstruction (private header of shapeGroupRep*.cpp; nothing else includes it). Not a 1999 header: where the 1999 source declared ShapeGroupRep is
// unknown. Names of members and helpers are GUESSES (0.3); the RTTI name "ShapeGroupRep" is verified.
//
// Layout evidence: retail RTTI ShapeGroupRep 188 B (0xbc) with base SimShapeGroupRep 188 B (ladder 0183-1004: 188): the class adds no data. Members used
// by the code, all of SimShapeGroupRep: m_objectList (VectorPtr<SimShape*>, count at +0x94, data at +0xa0), SimObject::flags at +0x48 (the constructor ORs
// BIT(20), resetUpdateRegions sets/clears BIT(17)), manager at +0x44.
// The list members are shapes of a derived class (the StaticShape of retail: byte flags at +0x1fc, int at +0x744); the 1999 SimShape of Tribes has
// neither, so the two fields are read through GroupMember (unknown bytes before them, at their real offsets).
#ifndef _SHAPEGROUPREP_P_H_
#define _SHAPEGROUPREP_P_H_
#include "simBase.h"
#include "persist.h"
#include "simContainer.h"
#include "simShapeGroupRep.h"

struct GroupMember {                       // a list member as the retail code sees it (GUESS name 0.2)
   char          pad0[0x1fc];
   unsigned char shapeFlags;               // +0x1fc (bit 1: not eligible)
   char          pad1[0x744 - 0x1fd];
   int           rank;                     // +0x744
};

class ShapeGroupRep : public SimShapeGroupRep
{
public:
   typedef SimShapeGroupRep Parent;
   static Persistent::TaggedClass<ShapeGroupRep> t;       // 0x6b9fd0 (tag 'SGRE', 0x108)
   virtual Persistent::AbstractTaggedClass *getClass();   // slot 5, 0x44fb88

   ShapeGroupRep();                                       // 0x44fa30 (also inline in the create function 0x44fd8c)
   bool onAdd();                                          // slot 13, 0x44fa4c
   bool processQuery(SimQuery *query);                    // slot 9, 0x44fa84
   void resetUpdateRegions();                             // 0x44fabc (GUESS name 0.3, from staticShape_p.h)
   GroupMember *bestMember();                             // 0x44fb40 (GUESS name 0.2)
   void _addObject(SimObject *io_pAdd);                   // slot 44, 0x44fb18
   void _removeObject(SimObject *io_pAdd);                // slot 45, 0x44fb2c
   Persistent::Base::Error read(StreamIO &sio, int version, int user);    // slot 0, 0x44fb90
   Persistent::Base::Error write(StreamIO &sio, int version, int user);   // slot 1, 0x44fbb4
};

#endif
