// Reconstruction (retail 1.000), Starsiege-only, PART x1 of ESShapeInstance (retail 0x4bc784-0x4bc7c4, no data; see esShapeInstance.cpp). Name is a GUESS.
#include <string.h>
#include <ctype.h>
#include <g_bitmap.h>
#include "esShapeInstance.h"

using namespace TS;

// 0x4bc784
void ESShapeInstance::useAltMats(bool force)
{
   if (!force && &skinMats == fpMaterialList)
      return;
   fpMaterialList = &altMats;
   for (int i = 0; i < children.size(); i++)
      children[i]->useAltMats(true);
}
