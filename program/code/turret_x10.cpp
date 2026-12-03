// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443c38 setNodeBytes (60 B)). Names are GUESSES (wa_turret_p.h, a copy of turret_p.h with these members).
#include "wa_turret_p.h"

struct TurretNodeInst { char pad[9]; char value; };       // the byte at +9 of a node instance (GUESS 0.2)
struct TurretShapePeek { char pad[0x54]; TurretNodeInst **nodes; };   // ShapeInstance +0x54 = the node instance array

void Turret::setNodeBytes(char b)
{
   TurretShapePeek *s = (TurretShapePeek *)shapeInst;
   if (s != 0)
      for (int i = 0; i < nodeIds.count; i++)
      {
         int idx = nodeIds.array[i];
         TurretNodeInst *n = s->nodes[idx];
         n->value = b;
      }
}
