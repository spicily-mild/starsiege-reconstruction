// Reconstruction (retail 1.000), Starsiege-only, PART 2 of ESShapeInstance (retail 0x4bc7c4-0x4bcae8, no data). The whole draft is
// esShapeInstance.cpp (bounds and evidence there). Names are GUESSES, see esShapeInstance.h.
#include <string.h>
#include <ctype.h>
#include <g_bitmap.h>
#include "esShapeInstance.h"

using namespace TS;


// 0x4bc7c4
void ESShapeInstance::useCurrentMats()
{
   if (skinMats.isLoaded())
      fpMaterialList = &skinMats;
   else
      fpMaterialList = &baseMats;
   for (int i = 0; i < children.size(); i++)
      children[i]->useCurrentMats();
}

// 0x4bc808
void ESShapeInstance::setAlphaAll(bool on, float val)
{
   for (int i = 0; i < children.size(); i++)
      children[i]->setAlphaAll(on, val);
   setAlphaAlways(on, val);
}

// 0x4bc858
void ESShapeInstance::AddPluginObject(char *node, ESShapeInstance *obj, TMat3F const &offset)
{
   children.push_back(obj);
   char *p = node + (strlen(node) - 1);
   if (*p != '0') {
      TSShapeInstance::AddPluginObject(node, obj, offset);
      return;
   }
   int idx;
   while (*p <= '9' && (idx = fpShape->findNode(node)) != -1) {
      fNodeInstanceList[idx]->AddPluginObject(obj, offset);
      (*p)++;
   }
   *p = 0;
   if ((idx = fpShape->findNode(node)) != -1)
      fNodeInstanceList[idx]->AddPluginObject(obj, offset);
   *p = '0';
}

// 0x4bc924
void ESShapeInstance::RemovePluginObject(char *node, ESShapeInstance *obj)
{
   if (children.size() != 0) {
      int i = 0;
      ESShapeInstance **it = children.address();
      for (; i < children.size(); i++, it++)
         if (obj == *it) break;
      children.erase(i);
      char *p = node + (strlen(node) - 1);
      if (*p != '0') {
         TSShapeInstance::RemovePluginObject(node, obj);
         return;
      }
      int idx;
      while (*p <= '9' && (idx = fpShape->findNode(node)) != -1) {
         fNodeInstanceList[idx]->RemovePluginObject(obj);
         (*p)++;
      }
      *p = 0;
      if ((idx = fpShape->findNode(node)) != -1)
         fNodeInstanceList[idx]->RemovePluginObject(obj);
      *p = '0';
   }
}

// 0x4bca18
void ESShapeInstance::setDetailScaleAll(float scale)
{
   for (int i = 0; i < children.size(); i++)
      children[i]->setDetailScaleAll(scale);
   setDetailScale(scale);
}

// 0x4bca50
int ESShapeInstance::selectDetailAll(RenderContext &rc, int minD, int maxD)
{
   for (int i = 0; i < children.size(); i++)
      children[i]->selectDetailAll(rc, minD, maxD);
   return selectDetail(rc, minD, maxD);
}

// 0x4bca9c
void ESShapeInstance::selectDetailChildren(RenderContext &rc, int minD, int maxD)
{
   for (int i = 0; i < children.size(); i++) {
      children[i]->selectDetailAll(rc, minD, maxD);
      children[i]->updateDetail();
   }
}

