// Reconstruction (retail 1.000), Starsiege-only, PART 1 of ESShapeInstance (retail 0x4bbed8-0x4bc158, data 0x6ccb04-0x6ccb10 + vtable 0x6ccb80).
// The whole draft is esShapeInstance.cpp (bounds and evidence there). Names are GUESSES, see esShapeInstance.h.
#include <string.h>
#include <ctype.h>
#include <g_bitmap.h>
#include "esShapeInstance.h"

using namespace TS;


// 0x4bbed8
ESShapeInstance::ESShapeInstance( Resource<TSShape> const & shape, Resource<TSMaterialList> const & mats, ResourceManager &rm )
   : TSShapeInstance(shape, mats, rm), children(5)
{
   baseMats = *fpMaterialList;
   altMats = *fpMaterialList;
   skinPattern[0] = 0;
   baseMats.load(rm, true);
   altMats.load(rm, true);
   collDetail = fpShape->findDetail("coll0");
   lastDetail = -1;
   savedDetail = -1;
}

// 0x4bbf94
ESShapeInstance::ESShapeInstance( Resource<TSShape> const & shape, ResourceManager &rm )
   : TSShapeInstance(shape, rm), children(5)
{
   baseMats = *fpMaterialList;
   altMats = *fpMaterialList;
   skinPattern[0] = 0;
   baseMats.load(rm, true);
   altMats.load(rm, true);
   collDetail = fpShape->findDetail("coll0");
   lastDetail = -1;
   savedDetail = -1;
}

// 0x4bc040
int ESShapeInstance::findSequence(const char *name)
{
   const Vector<TSShape::Sequence> &seqs = fpShape->fSequences;
   for (int i = 0; i < seqs.size(); i++)
      if (seqs[i].fName != -1 && !stricmp(fpShape->fNames[seqs[i].fName], name))
         return i;
   return -1;
}

// 0x4bc09c
void ESShapeInstance::pushCollisionDetail()
{
   for (int i = 0; i < children.size(); i++)
      children[i]->pushCollisionDetail();
   if (collDetail != -1) {
      savedDetail = fDetailLevel;
      setDetailLevel(collDetail);
   }
}

// 0x4bc0e0
void ESShapeInstance::popCollisionDetail()
{
   for (int i = 0; i < children.size(); i++)
      children[i]->popCollisionDetail();
   if (savedDetail != -1) {
      setDetailLevel(savedDetail);
      savedDetail = -1;
   }
}

// 0x4bc124
void ESShapeInstance::updateDetail()
{
   lastDetail = fDetailLevel;
   animate();
}

// 0x4bc134
void ESShapeInstance::render( RenderContext & rc )
{
   if (fDetailLevel != lastDetail)
      updateDetail();
   TSShapeInstance::render(rc);
}

