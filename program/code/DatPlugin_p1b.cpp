// Reconstruction (partial file 1b of the DatPlugin file, retail 1.000 0x4108a0-0x41092c): the projectile-definition lookup. Needs a header
// change (see the report): ProjDef (projectile_p.h) must be 0x164 B (now 0x144), have ints at +0x50/+0x54/+0x58 and a constructor
// (`ProjDef() {}`: retail tests the result of operator new before the memset, as for a class with a constructor).
#include "projectile_p.h"
#include <string.h>

// 0x4108a0: the projectile definition with this id; a new id makes a zeroed definition (0x164 B) with three -1 fields (+0x50..+0x58) and
// appends it to the global list (0x71e58c). GUESS name 0.3 (the list is projDefs, projectile_p.h)
ProjDef *findOrNewProjDef(int id)
{
   ProjDef *def = Projectile::findDef(id);
   if (!def)
   {
      def = new ProjDef;
      memset(def, 0, sizeof(ProjDef));
      def->id = id;
      def->i50 = -1;
      def->i54 = -1;
      def->i58 = -1;
      projDefs.push_back(def);
   }
   return def;
}
