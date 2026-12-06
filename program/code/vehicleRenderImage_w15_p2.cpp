// Reconstruction (partial file of the VehicleRenderImage file, Starsiege-only; retail 1.000 0x482b68-0x482e10: sub_482b68 alone, 680 B with its literals 0x482dd8-0x482e10). All names are GUESSES.
// Bounds (evidence): this file is the VehicleRenderImage file (constructor 0x481f34 .. TaggedClass end block 0x48398c, see vehicleRenderImage_p1.cpp's head); the part lies between the swapped
// vehicleRenderImage_p2 (vriDrawBox, clearSkinned: 0x4828c8-0x482b68) and vehicleRenderImage_p4 (setSkin 0x483148). Literals of the part (floats at 0x482dd8-0x482e0c, 0x483114-0x483144) follow their functions.
// Sources: StaticShape::sub_457104 (staticShape_p3.cpp) is the same probe (line down from the shape's centre, terrain material + 4-4-4 lighting, interior = 1.0); sources.py showed no Tribes form.
#include "vehicleRenderImage_w15_p.h"
#include <grdFile.h>
#include <simTerrain.h>
#include <simContainer.h>
#include <simInteriorShape.h>
#include <itrinstance.h>
#include <m_collision.h>
#include <simCollision.h>

// 0x482b68 (declared in vehicle_m.h; GUESS name): the lighting coefficient of a piece of debris from the vehicle's shape; true when the ground under it gave a value
char sub_482b68(float *out, TMat3F *xf, ESShapeInstance *shape, SimObject *root)
{
   if (root == 0 || shape == 0)
      return false;
   {
      SimCollisionInfo info;
      SimContainerQuery query;
      query.id = -1;
      query.type = -1;
      query.mask = 0x2002;
      Point3F p;
      m_mul(shape->getShape().fCenter, *xf, &p);
      query.box.fMin = p;
      query.box.fMin.z += shape->getShape().fRadius;
      query.box.fMax = p;
      query.box.fMax.z -= 100.0f;
      if (((SimContainer *)root)->findLOS(query, &info, 2))
      {
         bool found = false;
         UInt16 lighting;
         if (info.object->getType() & 2)
         {
            SimTerrain *ted = (SimTerrain *)info.object;
            if (ted->getGridFile()->getMaterial((const Point2F &)info.surfaces[0].position))
            {
               ted->getGridFile()->getLighting((const Point2F &)info.surfaces[0].position, lighting);
               found = true;
            }
         }
         else if (info.object->getType() & 0x2000)
         {
            *out = 1.0f;
            return true;
         }
         if (found)
         {
            ColorF c;
            c.set(float(lighting & 0xf00) / 3840.0f, float(lighting & 0xf0) / 240.0f, float(lighting & 0xf) / 15.0f);
            *out = 0.299f * c.red + 0.587f * c.blue + 0.114f * c.green;
            *out = *out * 2.0f;
            return true;
         }
      }
      return false;
   }
}
