// Reconstruction (retail 1.000), Starsiege-only, PART x3 of ESShapeInstance (retail 0x4bc574-0x4bc649, no data; see esShapeInstance.cpp). Name is a GUESS.
// Compiler note: a local `const char *src` before strcpy changes register allocation to retail's.
#include <string.h>
#include <ctype.h>
#include <g_bitmap.h>
#include "esShapeInstance.h"

using namespace TS;

// 0x4bc574
void ESShapeInstance::getSkinName(char *out)
{
   int n = baseMats.getMaterialsCount();
   TSMaterialList shapeMats(*fpShape->fpMaterials);
   *out = 0;
   for (int i = 0; i < n && skinPattern[0]; i++) {
      TSMaterial &m = shapeMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && wildMatch(skinPattern, m.fParams.fMapFile)) {
         const char *src = baseMats[i].fParams.fMapFile;
         strcpy(out, src);
      }
   }
}
