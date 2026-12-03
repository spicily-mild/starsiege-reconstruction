// Reconstruction (152nd, we_veh_a): VehicleCollisionImage (retail RTTI: 120 B, base SimCollisionImage@0, vtable 0x6c62d8; ctor 0x46d2b8,
// deleting destructor 0x46d2f4, collide 0x46d350). Layout from retail evidence: the constructor stores type 7 and priority 7 (base +4/+8),
// +0x44 = 2, three pointers at +0x48..+0x50 = 0, bool +0x74 = 0; collide passes *(+0x48)+0x48 / +0x64 to animateDetail (shapeInst and
// collisionDetail of a SimCollisionTS3Image) and writes center (+0x44..0x4c) and radius (+0x50) of the sphere at +0x4c / +0x50
// (SimCollisionSphereImage layout). All member names are GUESSES (0.3).
#ifndef VEHICLECOLLIMG_Q_H
#define VEHICLECOLLIMG_Q_H
#include "simBase.h"
#include <ts.h>
#include "simCollision.h"
#include "simCollisionImages.h"

class VehicleCollisionImage : public SimCollisionImage
{
public:
   int mode;                              // +0x44 (2 after construction; 3 is tested in collide)
   SimCollisionTS3Image *shapeImage;      // +0x48
   SimCollisionSphereImage *sphereA;      // +0x4c
   SimCollisionSphereImage *sphereB;      // +0x50
   Point3F centerA;                       // +0x54 (used for every type but Line)
   Point3F centerB;                       // +0x60 (used against a Line image)
   float radiusA;                         // +0x6c
   float radiusB;                         // +0x70
   bool useShape;                         // +0x74
   VehicleCollisionImage();
   ~VehicleCollisionImage();
   void setup(TSShapeInstance *shape, bool direct, Point3F center, float radius);   // 0x46d460 (GUESS 0.3)
   void setupCapsule(TSShapeInstance *shape, bool direct, Point3F center, float radius);   // 0x46d630 (GUESS 0.3)
   bool collide(SimCollisionImage *image, CollisionSurfaceList *list);
};
#endif
