// Reconstruction (part vehicle_qa, 152nd we_veh_a; Starsiege-only; retail 1.000 0x46d2b8-0x46d460: VehicleCollisionImage constructor,
// destructor, collide). Names are GUESSES, see vehicleCollImg_q.h.
#include "code/vehicleCollImg_q.h"
#include <m_mul.h>
#include <m_mat3.h>

extern void animateDetail0(TSShapeInstance *s);

VehicleCollisionImage::VehicleCollisionImage()
{
   type = 7;
   mode = 2;
   priority = 7;
   shapeImage = 0;
   sphereA = 0;
   sphereB = 0;
   useShape = false;
}

VehicleCollisionImage::~VehicleCollisionImage()
{
   delete shapeImage;
   delete sphereA;
   delete sphereB;
}

bool VehicleCollisionImage::collide(SimCollisionImage *image, CollisionSurfaceList *list)
{
   bool r;
   if (image->getType() == Line) {
      sphereA->radius = radiusB;
      sphereA->center = centerB;
   }
   else {
      sphereA->radius = radiusA;
      sphereA->center = centerA;
   }
   switch (image->getType()) {
      case Sphere:
      case Tube:
      case Line:
         if (shapeImage && (mode == 3 || useShape)) {
            shapeImage->shapeInst->animateDetail(shapeImage->collisionDetail);
            shapeImage->transform = transform;
            return shapeImage->collide(image, list);
         }
   }
   {
      list->tWorld = image->transform;
      buildImageTransform(image, &list->tLocal);
      sphereA->transform = transform;
      r = image->collide(sphereA, list);
      if (sphereB) {
         sphereB->transform = transform;
         r |= image->collide(sphereB, list);
      }
   }
   return r;
}

// 0x46d460: builds the two sphere images and the shape image of the vehicle from its shape (GUESS 0.3). `direct` set: the radius and
// center are taken as given; clear: radius/center come from the shape's own bounds (fRadius +4, fCenter +8) and are blended with the
// given ones (0.2 shape, 0.8 given).
void VehicleCollisionImage::setup(TSShapeInstance *shape, bool direct, Point3F center, float radius)
{
   sphereA = new SimCollisionSphereImage;
   if (direct) {
      radiusB = radius;
      centerB = center;
      radiusA = radius;
      centerA = center;
      shapeImage = new SimCollisionTS3Image;
      shapeImage->shapeInst = shape;
      shapeImage->collisionDetail = shape->getShape().findDetail("coll0");
      if (shape->getDetail(shapeImage->collisionDetail)->fObjectList.size() != 0) {
         TSShapeInstance::ShapeObjectInstance *o = (TSShapeInstance::ShapeObjectInstance *)shape->getDetail(shapeImage->collisionDetail)->fObjectList[0];
         o->fActive = false;
         o->fVisible = false;
      }
   }
   else {
      radiusB = shape->getShape().fRadius;
      centerB = shape->getShape().fCenter;
      radiusA = 0.8f * radius + 0.2f * radiusB;
      centerA.x = 0.8f * center.x + 0.2f * centerB.x;
      centerA.y = 0.8f * center.y + 0.2f * centerB.y;
      centerA.z = 0.8f * center.z + 0.2f * centerB.z;
      shapeImage = new SimCollisionTS3Image;
      shapeImage->shapeInst = shape;
      shapeImage->collisionDetail = shape->getShape().findDetail("coll0");
      if (shape->getDetail(shapeImage->collisionDetail)->fObjectList.size() != 0) {
         TSShapeInstance::ShapeObjectInstance *o = (TSShapeInstance::ShapeObjectInstance *)shape->getDetail(shapeImage->collisionDetail)->fObjectList[0];
         o->fActive = false;
         o->fVisible = false;
      }
   }
}

// 0x46d630: setup, then the second sphere sits one radius above the first and the first one radius below (a capsule of two spheres; GUESS 0.3).
void VehicleCollisionImage::setupCapsule(TSShapeInstance *shape, bool direct, Point3F center, float radius)
{
   setup(shape, direct, center, radius);
   radiusA = radius;
   centerA = center;
   sphereB = new SimCollisionSphereImage;
   sphereB->center = centerA;
   sphereB->center.y += radiusA;
   sphereB->radius = radiusA;
   centerA.y -= radiusA;
}
