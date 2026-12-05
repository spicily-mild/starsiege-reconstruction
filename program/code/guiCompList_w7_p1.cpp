// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCompList functions 0x4e87c8-0x4e9b0c+ (buildSkinList, addCell, vfunc 68).
// Bounds (evidence): the file is guiCompList.cpp (constructor 0x4e80bc ... Vector<Component *> instances 0x4ea9f8-0x4eab34, see its first comment);
// this part is the middle run 0x4e87c8-0x4ea9f8. Names are GUESSES (guiCompList_p.h). Data: literals 0x6d87c3-0x6d88e7.
#include "guiCompList_w7_p.h"

WeaponData *findWeaponData(int id);   // 0x49839c (the name weaponArray_p4.cpp defines, swapped; as vehicle_m4.h)

// the inline accessor of the vehicle's mount list (+0x718), as retail shows it: the vehicle pointer goes through a stack temporary
// (GUESS name; same stand-in view as vehCustController_p.h's LabMounts, which this file does not include)
struct VehMounts { char pad[0x718]; Vector<PairB> list718; PairB *at(int i) { if (i < 0 || i >= list718.size()) return 0; return &list718[i]; } };

inline PairB *vehMountAt(Vehicle *v, int i) { if (i < 0 || i >= v->list718.size()) return 0; return &v->list718[i]; }   // GUESS (inline helper of the 1999 source)

namespace SimGui
{

// 0x4e87c8 (GUESS 0.3): the skin list of a vehicle: cell 0 is the vehicle's own skin, then every skins\<shape>_*.bmp of the same size and
// depth; returns the index of the cell that is the current skin
int GuiCompList::buildSkinList()
{
   skinMode = true;
   int current = 0;
   Component *c = new Component;
   SkinShapeQuery q;
   vehicle->processQuery(&q);
   char base[256];
   char full[256];
   WIN32_FIND_DATA fd;
   char pattern[128];
   char path[256];
   ESShapeInstance *shape = q.shape;
   shape->getSkinNameBase(base);
   shape->getSkinName(full);
   c->small = SimResource::loadByName(manager, base, true);
   if (!(bool) c->small)
      c->small = SimResource::loadByName(manager, "no_weapon_l.bmp", true);
   c->large = SimResource::loadByName(manager, base, true);
   if (!(bool) c->large)
      c->large = SimResource::loadByName(manager, "no_weapon_l.bmp", true);
   GFXBitmap *ref = c->small;
   HANDLE h;
   components.push_back(c);
   sprintf(pattern, "skins\\%s_*.bmp", vehicle->def->field14);
   h = FindFirstFile(pattern, &fd);
   if (h != INVALID_HANDLE_VALUE)
   {
      do
      {
         sprintf(path, "skins\\%s", fd.cFileName);
         Resource<GFXBitmap> bmp = SimResource::loadByName(manager, path, true);
         if ((bool) bmp && bmp->bitDepth == 8 && ref->width >= bmp->width && ref->height >= bmp->height)
         {
            bmp->paletteIndex = 8;
            Component *cell = new Component;
            cell->name = stringTable.insert(fd.cFileName, true);
            cell->small = bmp;
            cell->large = bmp;
            if (stricmp(full, path) == 0)
               current = components.size();
            components.push_back(cell);
         }
      } while (FindNextFile(h, &fd));
   }
   setNumCells(components.size());
   return current;
}

};
