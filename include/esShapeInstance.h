// Reconstruction (retail 1.000), Starsiege-only: ESShapeInstance (a TS::ShapeInstance with a skin (material replacement) and child plugin
// instances), retail 0x4bbed8-0x4bcff4. Private header; nothing else includes it (Weapon.h has a stand-in of the same name).
// Every name below is a GUESS (confidence 0.3) except the class name, size and base (RTTI: ESShapeInstance 444 B, base TS::ShapeInstance
// 264 B, vtable 0x6ccb80, 2 slots: 0 the ShapeInstance destructor-side slot 0x464c44, 1 render 0x4bc134).
// Layout, from the constructors 0x4bbed8/0x4bbf94 and the users:
//   +0x108 MaterialList baseMats (copy of the shape's list)   +0x138 MaterialList skinMats (the replacement skin, set by setSkin)
//   +0x168 MaterialList altMats (a second copy of the shape's list; 0x4bc784 points fpMaterialList at it)
//   +0x198 Vector<ESShapeInstance*> children (16 B; array at +0x1a4)   +0x1a8 int lastDetail   +0x1ac int savedDetail
//   +0x1b0 int collDetail (findDetail("coll0"))   +0x1b4 char skinPattern[8]   (total 0x1bc = 444)
#ifndef _ESSHAPEINSTANCE_H_
#define _ESSHAPEINSTANCE_H_

#include <ts.h>
#include <ts_material.h>
#include <tVector.h>
#include <resManager.h>
#include <filstrm.h>

class ESShapeInstance : public TSShapeInstance
{
public:
   TSMaterialList       baseMats;        // +0x108
   TSMaterialList       skinMats;        // +0x138
   TSMaterialList       altMats;         // +0x168
   Vector<ESShapeInstance*> children;    // +0x198
   int                  lastDetail;      // +0x1a8
   int                  savedDetail;     // +0x1ac
   int                  collDetail;      // +0x1b0
   char                 skinPattern[8];  // +0x1b4

   ESShapeInstance( Resource<TSShape> const & shape, Resource<TSMaterialList> const & mats, ResourceManager &rm );   // 0x4bbed8
   ESShapeInstance( Resource<TSShape> const & shape, ResourceManager &rm );                                          // 0x4bbf94

   int  findSequence(const char *name);                    // 0x4bc040
   void pushCollisionDetail();                             // 0x4bc09c
   void popCollisionDetail();                              // 0x4bc0e0
   void updateDetail();                                    // 0x4bc124
   virtual void render( TS::RenderContext & rc );          // 0x4bc134
   void setSkin(const TSMaterial *mat, ResourceManager &rm);   // 0x4bc158
   static bool wildMatch(const char *pat, const char *str);    // 0x4bc248
   void setSkinPattern(const char *prefix);                // 0x4bc2e8
   bool loadSkin(const char *file, ResourceManager &rm);   // 0x4bc330
   void getSkinName(char *out);                            // 0x4bc574
   void getSkinNameBase(char *out);                        // 0x4bc64c
   bool hasSkinTexture();                                  // 0x4bc6fc
   void useAltMats(bool force);                            // 0x4bc784
   void useCurrentMats();                                  // 0x4bc7c4
   void setAlphaAll(bool on, float val);                   // 0x4bc808
   void AddPluginObject(char *node, ESShapeInstance *obj, TMat3F const &offset);   // 0x4bc858
   void RemovePluginObject(char *node, ESShapeInstance *obj);                       // 0x4bc924
   void setDetailScaleAll(float scale);                    // 0x4bca18
   void selectDetailAll(TS::RenderContext &rc, int minD, int maxD);   // 0x4bca50
   void selectDetailChildren(TS::RenderContext &rc, int minD, int maxD);   // 0x4bca9c
   void resetObjectAnim(int node, int seq, float pos);                // 0x4bcae8
   void dumpShape(const char *file);                       // 0x4bcc88
};

#endif
