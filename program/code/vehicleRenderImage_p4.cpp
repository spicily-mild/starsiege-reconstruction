// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x481fc0-0x483408 setSkin, clearSkin, getUnknownPolys: 0x483148-0x4831f0). All names are GUESSES, see vehicleRenderImage_p.h.
// Bounds (evidence): the file starts at the VehicleRenderImage constructor 0x481f34 (140 B, BaseShadowRenderImage + Material constructors; 0x481e40 before it is the previous file's Timer helper, the
// swapped vehicle_p3b ends at 0x481e40), its first function after it is 0x481fc0; it ends with the TaggedClass<ESRegenEvent>/<ESDestroyEvent> create/dump block 0x48383c-0x48398c
// (0x48398c starts a Timer-using function of the next file: another class). The ES events' pack/unpack (0x483410-0x483724) sit inside it, the registration objects' static initialiser 0x483724.
#include "vehicleRenderImage_p.h"
#include <string.h>
#include <g_surfac.h>
#include "simContainer.h"

// 0x483148 (GUESS 0.3): puts a material on the shape as its skin unless it is the one already there (compared by map file name when asked)
bool VehicleRenderImage::setSkin(const Material &m, bool onlyIfChanged)
{
   if (onlyIfChanged && strcmp(m.fParams.fMapFile, skin.fParams.fMapFile) == 0)
      return true;
   {
      skin = m;
      skin.fParams.fFlags &= ~Material::ShadingFlags;
      skin.fParams.fFlags |= Material::ShadingFlat;
      esShape->setSkin(&skin, *(ResourceManager *)unk294);
   }
   return true;
}

// 0x4831bc (GUESS 0.3): takes the skin off
void VehicleRenderImage::clearSkin()
{
   esShape->setSkin(0, *(ResourceManager *)0);
   skinned = false;
}

// 0x4831d8 (slot 2; the override of BaseShadowRenderImage::getUnknownPolys): only interior shapes (type bit 0x2000; retail calls the SimInteriorShape overload, 0x67fe54) are projected on
void VehicleRenderImage::getUnknownPolys(SimContainer *c)
{
   if (c->getType() & 0x2000)
      getItrPolys((SimInteriorShape *)c);
}

// 0x4831f0 (the file's static initialiser of RandomGen vriRandom(0x8377) at 0x71fc9c; belongs with render, not written: a part with it needs esDamage.h's data)
