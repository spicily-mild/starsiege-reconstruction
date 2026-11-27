// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x481fc0-0x483408 setNodeState, setShadowDetailsA: 0x481fc0-0x4820a8). All names are GUESSES, see vehicleRenderImage_p.h.
// Bounds (evidence): the file starts at the VehicleRenderImage constructor 0x481f34 (140 B, BaseShadowRenderImage + Material constructors; 0x481e40 before it is the previous file's Timer helper, the
// swapped vehicle_p3b ends at 0x481e40), its first function after it is 0x481fc0; it ends with the TaggedClass<ESRegenEvent>/<ESDestroyEvent> create/dump block 0x48383c-0x48398c
// (0x48398c starts a Timer-using function of the next file: another class). The ES events' pack/unpack (0x483410-0x483724) sit inside it, the registration objects' static initialiser 0x483724.
#include "vehicleRenderImage_p.h"
#include <string.h>
#include <g_surfac.h>
#include "simContainer.h"

// 0x481fc0 (GUESS 0.2): drives the two node lists' object animations of the shape to 0 or 1 for the part index
void VehicleRenderImage::setNodeState(char on, int idx)
{
   int a = -1;
   int b = -1;
   if (nodesA.size() > idx)
      a = nodesA[idx];
   if (nodesB.size() > idx)
      b = nodesB[idx];
   if (flag224 = on)
   {
      if (a != -1)
         esShape->resetObjectAnim(a, animSeq, 1.0f);
      if (b != -1)
         esShape->resetObjectAnim(b, animSeq, 1.0f);
   }
   else
   {
      if (a != -1)
         esShape->resetObjectAnim(a, animSeq, 0.0f);
      if (b != -1)
         esShape->resetObjectAnim(b, animSeq, 0.0f);
   }
}

