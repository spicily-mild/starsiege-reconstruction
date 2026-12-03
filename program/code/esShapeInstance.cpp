// Reconstruction (retail 1.000), Starsiege-only: ESShapeInstance, retail 0x4bbed8-0x4bcff4, data 0x6ccb04-0x6ccb78 (+ vtable 0x6ccb80).
// Bounds (evidence): 0x4bbed8 is the first ESShapeInstance constructor (vtable user); 0x4bbaf0-0x4bbed8 are template functions of the
// previous file (SimDebrisCloud/Snowfall). The file ends with the Vector<ESShapeInstance*> dtor/ctor/resize triple 0x4bce1c/0x4bce4c/0x4bce68;
// 0x4bcff4 reads flags at +0x48 of an unrelated object and starts the next file. Names are GUESSES (see esShapeInstance.h).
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

// 0x4bc158
void ESShapeInstance::setSkin(const TSMaterial *mat, ResourceManager &rm)
{
   if (skinMats.isLoaded())
      skinMats.unload();
   if (!mat)
      fpMaterialList = &baseMats;
   else {
      int n = baseMats.getMaterialsCount();
      skinMats.setSize(n, 1);
      skinMats.setDetailLevel(0);
      for (int i = 0; i < n; i++)
         skinMats.setMaterial(i, *mat);
      skinMats.load(rm, true);
      fpMaterialList = &skinMats;
   }
   for (int i = 0; i < children.size(); i++)
      children[i]->setSkin(mat, rm);
}

// 0x4bc248
bool ESShapeInstance::wildMatch(const char *pat, const char *str)
{
   switch (*pat) {
      case 0:
         return *str == 0;
      case '*':
         if (wildMatch(pat + 1, str)) return true;
         if (*str && wildMatch(pat, str + 1)) return true;
         return false;
      case '?':
         if (*str && wildMatch(pat + 1, str + 1)) return true;
         return false;
      default:
         if (tolower(*str) == *pat && wildMatch(pat + 1, str + 1)) return true;
         return false;
   }
}

// 0x4bc2e8
void ESShapeInstance::setSkinPattern(const char *prefix)
{
   if (prefix && *prefix) {
      strncpy(skinPattern, prefix, 4);
      skinPattern[4] = 0;
      strcat(skinPattern, "_*");
      strupr(skinPattern);
   }
   else
      skinPattern[0] = 0;
}

// 0x4bc330
bool ESShapeInstance::loadSkin(const char *file, ResourceManager &rm)
{
   if (skinPattern[0] == 0 || !file || *file == 0) {
      baseMats.unload();
      baseMats = *fpShape->fpMaterials;
      baseMats.load(rm, true);
      return true;
   }
   if (strlen(file) >= 0x20)
      return false;
   TSMaterialList shapeMats(*fpShape->fpMaterials);
   bool found = false;
   int n = baseMats.getMaterialsCount();
   for (int i = 0; i < n && found != true; i++) {
      TSMaterial &m = shapeMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && wildMatch(skinPattern, m.fParams.fMapFile))
         found = true;
   }
   if (!found)
      return false;
   if (!rm.findFile(file))
      return false;
   baseMats.unload();
   for (int i = 0; i < n; i++) {
      TSMaterial &m = shapeMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && wildMatch(skinPattern, m.fParams.fMapFile))
         strcpy(baseMats[i].fParams.fMapFile, file);
   }
   ResourceObject *ro = rm.load(file, true);
   bool ok = ro && ro->resource;
   if (ok && ((GFXBitmap *)ro->resource)->attribute == (DWORD)-1)
      ((GFXBitmap *)ro->resource)->attribute = 8;
   baseMats.load(rm, true);
   if (ro)
      rm.unlock(ro, 0);
   return true;
}

// 0x4bc574
void ESShapeInstance::getSkinName(char *out)
{
   int n = baseMats.getMaterialsCount();
   TSMaterialList shapeMats(*fpShape->fpMaterials);
   *out = 0;
   for (int i = 0; i < n && skinPattern[0]; i++) {
      TSMaterial &m = shapeMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && wildMatch(skinPattern, m.fParams.fMapFile))
         strcpy(out, baseMats[i].fParams.fMapFile);
   }
}

// 0x4bc64c
void ESShapeInstance::getSkinNameBase(char *out)
{
   TSMaterialList shapeMats(*fpShape->fpMaterials);
   *out = 0;
   int n = shapeMats.getMaterialsCount();
   for (int i = 0; i < n && skinPattern[0]; i++) {
      TSMaterial &m = shapeMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && wildMatch(skinPattern, m.fParams.fMapFile))
         strcpy(out, m.fParams.fMapFile);
   }
}

// 0x4bc6fc
bool ESShapeInstance::hasSkinTexture()
{
   int n = baseMats.getMaterialsCount();
   for (int i = 0; n > i; i++) {
      TSMaterial &m = baseMats[i];
      if ((m.fParams.fFlags & 0xf) == 3 && stricmp(m.fParams.fMapFile, (*fpShape->fpMaterials)[i].fParams.fMapFile) != 0)
         return true;
   }
   return false;
}

// 0x4bc784
void ESShapeInstance::useAltMats(bool force)
{
   if (force || &skinMats != fpMaterialList) {
      fpMaterialList = &altMats;
      for (int i = 0; i < children.size(); i++)
         children[i]->useAltMats(true);
   }
}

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

// 0x4bcae8
void ESShapeInstance::resetObjectAnim(int node, int seq, float pos)
{
   NodeInstance *ni = fNodeInstanceList[node];
   bool none = ni->fObjectList.empty();
   if (!none) {
      TS::ObjectInstance *&first = ni->fObjectList[0];
      ShapeObjectInstance *obj = dynamic_cast<ShapeObjectInstance *>(first);
      if (obj) {
         const TSShape::SubSequence *sub = obj->fObject.findSubSequence(*fpShape, seq);
         if (sub) {
            const TSShape::Keyframe &key = sub->findCelKey(*fpShape, pos);
            obj->fFrameIndex = 0;
            obj->fMatIndex = 0;
            obj->fVisible = true;
            if (key.usesFrameTrack())
               obj->fFrameIndex = key.getIndex();
            if (key.usesVisibilityTrack())
               obj->fVisible = key.getVisibility() != 0;
            if (key.usesMaterialTrack())
               obj->fMatIndex = key.getMatIndex();
         }
      }
   }
}

// 0x4bcbac
static void dumpNode(int depth, StreamIO &os, TSShapeInstance::NodeInstance *node, TSShape *shape)
{
   if (node) {
      char indent[256];
      char line[512];
      for (int i = 0; i < depth * 5; i++)
         indent[i] = ' ';
      indent[depth * 5] = 0;
      const char *name = "";
      if (node->fNode.fName != -1)
         name = shape->fNames[node->fNode.fName];
      sprintf(line, "%s%s\r\n", indent, name);
      os.write(strlen(line), line);
      dumpNode(depth + 1, os, node->fpChild, shape);
      dumpNode(depth, os, node->fpNext, shape);
   }
}

// 0x4bcc88
void ESShapeInstance::dumpShape(const char *file)
{
   FileWStream os(file, true);
   char buf[256];
   TSShape *shape = (TSShape *)fpShape;
   sprintf(buf, "Shape File: %s\r\n\r\n", file);
   os.write(strlen(buf), buf);
   sprintf(buf, "Hierarchy:\r\n");
   os.write(strlen(buf), buf);
   for (int i = 0; i < shape->fDetails.size(); i++) {
      NodeInstance *d = getDetail(i);
      const char *name = "";
      if (d->fNode.fName != -1)
         name = shape->fNames[d->fNode.fName];
      sprintf(buf, "%s (detail level %d)\r\n", name, i);
      os.write(strlen(buf), buf);
      dumpNode(1, os, d->fpChild, shape);
   }
   sprintf(buf, "\r\nSequences:\r\n");
   os.write(strlen(buf), buf);
   for (int i = 0; i < shape->fSequences.size(); i++) {
      const char *name = "(none)";
      if (shape->fSequences[i].fName != -1)
         name = shape->fNames[shape->fSequences[i].fName];
      sprintf(buf, "%3d: %s\r\n", i, name);
      os.write(strlen(buf), buf);
   }
}

// template instances: Vector<ESShapeInstance*> dtor/ctor/resize 0x4bce1c/0x4bce4c/0x4bce68
