// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443a88-0x443b38: onImageTransformQuery (query 0x494, 56 B) and onRenderQueryImage (query 0x493, 120 B)). Names are GUESSES (turret_p.h).
// The query layout is read from the two handlers (GUESS names 0.2): +4 object id, +8 the query id byte (StaticShape::queryId), +0xc a size/kind constant, +0x10 / +0x1c zero, +0x18 a pointer (0x494) or a BitSet32 of flags (0x493).
#include "wa_turret_p.h"

struct TurretImgQuery494
{
   int type;            // +0
   unsigned int objType;   // +4 (SimObject::type)
   char queryId;        // +8
   int kind;            // +0xc
   int zero10;          // +0x10
   int pad14;
   void *shape;         // +0x18
   int zero1c;          // +0x1c
};

struct TurretImgQuery493
{
   int type;            // +0
   unsigned int objType;   // +4 (SimObject::type)
   char queryId;        // +8
   int kind;            // +0xc
   int pad10[2];
   BitSet32 flags;      // +0x18
};

// 0x443a88: describe the shape image (id, id byte, the shape instance)
bool Turret::onImageTransformQuery(SimQuery *q)
{
   TurretImgQuery494 *r = (TurretImgQuery494 *)q;
   r->objType = getType();
   r->queryId = queryId;
   r->zero10 = 0;
   r->kind = 0x800;
   r->shape = shapeInst;
   r->zero1c = 0;
   return true;
}

// 0x443ac0: describe the render image: kind 2.0f, flags 4 set, 0x20 when autoFire, 0x100 set
bool Turret::onRenderQueryImage(SimQuery *q)
{
   TurretImgQuery493 *r = (TurretImgQuery493 *)q;
   r->objType = getType();
   r->queryId = queryId;
   *(float *)&r->kind = 2.0f;
   r->flags = 0;
   r->flags.set(4, true);
   r->flags.set(0x20, orderFlags.test(0x100));
   r->flags.set(0x100, true);
   return true;
}
