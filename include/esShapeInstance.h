// Reconstruction (retail 1.000), Starsiege-only: ESShapeInstance (a TS::ShapeInstance with a skin (material replacement) and child plugin
// instances), retail 0x4bbed8-0x4bcff4. The ONE definition of the class (2026-11-24, headers): Weapon.h, staticShape_p.h, herc_p.h,
// vehicle_p.h and tank_p.h had per-file stand-ins of it (the last three as "AimObj"); they include this header now. Union of the members
// they used, by offset (stand-in name -> the name kept here; the stand-in names are guesses of the files that used them):
//   +0x24  xforms (Vector<TMat3F>, array at +0x30)  = TS::ShapeInstance::fTransformList (Tribes name, same type; xformAt() below)
//   +0x44  flag44 (set to 1 in 0x42f278, tank_p1a)  = TS::ShapeInstance::fThreadList.forceListDirty (ThreadList at +0x34 is a
//          SortableVectorPtr (16 B) + this bool): Tribes' inline clearThreadOptimizations() is exactly that store
//   +0x48  nodes (ShapeNode **, +0x54)            = TS::ShapeInstance::fNodeInstanceList (VectorPtr<NodeInstance*>; array at +0x54)
//   +0x70  shape (struct Shape *: radius +4, center +8, findNode)  = TS::ShapeInstance::fpShape (TS::Shape: fRadius +4, fCenter +8,
//          findNode 0x615ddc); read through the public inline getShape()
//          vehicle_p.h's Shape stand-in also had count0c0 at +0xc0 (veh7 GUESS: the number of detail levels): TS::Shape::fDetails.size()
//          (Tribes layout: fDetails is the Vector at +0xc0, its count first)
//   +0xa0  headXform (TMat3F)                     = TS::ShapeInstance::fRootDeltaTransform (Tribes name, same type)
//   +0x168 matList (staticShape_p.h: 0x450448/0x45082c use +0x170/+0x184/+0x194 of it)  = altMats below
//   +0x1b0 numDetails (vehicle_p.h, veh6 GUESS 0.3)  = collDetail below (the constructors store findDetail("coll0") there: better evidence;
//          the vehicle uses agree: animateDetail(collDetail) in vehicle_m2/m2c, and vehicle_m1 animates the details 0..collDetail-1)
//   size 0x1bc: operator new 0x1bc in 0x45104c (StaticShape) and in setVehicleType (tank3); RTTI 444 B.
// Methods the stand-ins called by address: sub_4bc784 = useAltMats, sub_4bc6fc = hasSkinTexture, sub_4bc574 = getSkinName,
// sub_4bc2e8 = setSkinPattern, sub_4bc330 = loadSkin, sub_61ffec = TS::ShapeInstance::setDetailLevel, sub_620190/sub_6201d0 =
// TS::ShapeInstance::CreateThread/DestroyThread. selectDetailAll returns selectDetail's value (SSRenderImage::render 0x454274, staticShape_p2b,
// uses eax after the call; 0x4bca8f leaves it in eax). No offset conflicts among the stand-ins.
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
   int  selectDetailAll(TS::RenderContext &rc, int minD, int maxD);   // 0x4bca50 (returns selectDetail's result, see above)
   void selectDetailChildren(TS::RenderContext &rc, int minD, int maxD);   // 0x4bca9c
   void resetObjectAnim(int node, int seq, float pos);                // 0x4bcae8
   void dumpShape(const char *file);                       // 0x4bcc88

   TMat3F &xformAt(int i) { return fTransformList[i]; }    // GUESS name (vehicle stand-in): an inline accessor in retail (quirk C40: the
                                                           // Vector::operator[] indexing is what retail shows)
};
// was: typedef ESShapeInstance AimObj; the users now say ESShapeInstance (W-012, 2026-11-24)

// compile-time size check (RTTI 444 B)
typedef char ESShapeInstance_size_check[sizeof(ESShapeInstance) == 0x1bc ? 1 : -1];

#endif
