// Reconstruction (partial file of the StaticShape tail, Starsiege-only; retail 1.000 0x4570f0-0x457518: setQueryId, the lighting probe, the tag helpers). Exact functions of staticShape_p3.cpp (see there for bounds and evidence; names are GUESSES, see staticShape_p.h). No literals (the float constants sit in the code).
#include "staticShape_p.h"
#include <string.h>
#include <tString.h>
#include <grdFile.h>

// 0x4570f0 (vtable slot 66, GUESS name 0.3)
void StaticShape::setQueryId(char id)
{
   queryId = id;
   setMaskBits(0x80000);
}

// retail reads the terrain object's grid file through a pointer at +0x580 (null-checked, the file at +0x14 of it); GUESS stand-in view (0.3), the recon SimTerrain keeps its render image inline
struct TerrainGridHolder { char pad[0x14]; GridFile *gridFile; };
struct TerrainGridRef { TerrainGridHolder *holder; GridFile *get() { return holder ? holder->gridFile : 0; } };
struct TerrainView : SimObject
{
   char pad[0x580 - sizeof(SimObject)];
   TerrainGridRef ref;
   GridFile *getGridFile() { return ref.get(); }
};

// 0x457104 (GUESS name 0.3, called once: the object-lighting probe): sets the render image's light scale from the lighting under the shape. A line from above the shape's centre
// (the bounding radius up) to 100 units below it looks for terrain or interior; on terrain with a material the 4-4-4 lighting of the grid square is read, on an interior the scale
// is 1 (the Starsiege interior object type is 0x2000, not the Tribes 1 << 2). The scale is the luminance (0.299 / 0.587 / 0.114; the retail code swaps the roles of the second and third channel) of that colour, times 2.
void StaticShape::sub_457104()
{
   image.lightScale = 1.0f;
   SimCollisionInfo info;
   SimContainerQuery query;
   query.id = -1;
   query.type = -1;
   query.mask = 0x2000 | SimTerrainObjectType;
   Point3F p;
   m_mul(shapeInst->getShape().fCenter, getTransform(), &p);
   query.box.fMin = p;
   query.box.fMin.z += shapeInst->getShape().fRadius;
   query.box.fMax = p;
   query.box.fMax.z -= 100.0f;
   SimContainer *root = (SimContainer *)manager->findObject(7);
   if (root->findLOS(query, &info, 2))
   {
      bool found = false;
      UInt16 lighting;
      if (info.object->getType() & SimTerrainObjectType)
      {
         TerrainView *ted = (TerrainView *)info.object;
         if (ted->getGridFile()->getMaterial((const Point2F &)info.surfaces[0].position))
         {
            ted->getGridFile()->getLighting((const Point2F &)info.surfaces[0].position, lighting);
            found = true;
         }
      }
      else if (info.object->getType() & 0x2000)
         image.lightScale = 1.0f;
      if (found)
      {
         ColorF c;
         c.set(float(lighting & 0xf00) / 3840.0f, float(lighting & 0xf0) / 240.0f, float(lighting & 0xf) / 15.0f);
         image.lightScale = 0.299f * c.red + 0.587f * c.blue + 0.114f * c.green;
         image.lightScale = image.lightScale * 2.0f;
      }
   }
}

// 0x4573b8 (GUESS name 0.3): the tag id of the first name: tagVal1, else a default chosen by the type flag 0x800000
int StaticShape::sub_4573b8()
{
   if (tagVal1 == 0)
      return (BitSet32(type) & 0x800000) != 0 ? 0x1fede : 0x1fedd;
   return tagVal1;
}

// 0x4573e8 (GUESS name 0.3, called from inspectRead): sets the first name from an inspector string: a tag define if the dictionary knows it, else a copy of the text
void StaticShape::sub_4573e8(const char *name)
{
   delete [] tagName1;
   tagName1 = 0;
   tagVal1 = 0;
   if (name && strlen(name) > 0)
   {
      tagVal1 = SimTagDictionary::getDefine(manager, name);
      if (tagVal1 == 0)
      {
         tagName1 = new char[strlen(name) + 1];
         strcpy(tagName1, name);
      }
   }
   setMaskBits(0x100);
}

// 0x457480 (GUESS name 0.3, called from inspectRead): the same for the second name
void StaticShape::sub_457480(const char *name)
{
   delete [] tagName2;
   tagName2 = 0;
   tagVal2 = 0;
   if (name && strlen(name) > 0)
   {
      tagVal2 = SimTagDictionary::getDefine(manager, name);
      if (tagVal2 == 0)
      {
         tagName2 = new char[strlen(name) + 1];
         strcpy(tagName2, name);
      }
   }
   setMaskBits(0x100);
}
