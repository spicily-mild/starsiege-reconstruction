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


// 0x4e8c84 (GUESS 0.3): adds the cell of a component or weapon id (0: the empty cell of the slot, with the "no_<type>" bitmaps) when the
// stock, the tech base and the slot size allow it
void GuiCompList::addCell(int id)
{
   const char *smallDisName = 0;
   const char *largeDisName = 0;
   int shortTag = 0;
   int longTag = 0;
   bool have = false;
   bool unavail = false;
   int tech = 0;
   int flags = 7;
   int size = 0;
   int spec = 0;
   float combat = 0;
   float mass = 0;
   const char *smallName = 0;
   const char *largeName = 0;
   unsigned k = kind;
   if (k < 8)
   {
      if (id == 0)
   {
      switch (vehMountAt(vehicle, kind)->slot->mask)
      {
      case 8:
         smallName = "no_component_s.bmp";
         largeName = "no_component_l.bmp";
         break;
      case 1:
         smallName = "no_armor_s.bmp";
         largeName = "no_armor_l.bmp";
         break;
      case 4:
         smallName = "no_engine_s.bmp";
         largeName = "no_engine_l.bmp";
         break;
      case 0x10:
         smallName = "no_reactor_s.bmp";
         largeName = "no_reactor_l.bmp";
         break;
      case 0x20:
         smallName = "no_computer_s.bmp";
         largeName = "no_computer_l.bmp";
         break;
      default:
         smallName = "no_special_s.bmp";
         largeName = "no_special_l.bmp";
         break;
      }
      have = true;
      shortTag = 0x1fc21;
      longTag = 0x1fc21;
      smallDisName = 0;
      largeDisName = 0;
      tech = 0;
      combat = 0;
      mass = 0;
      flags = 7;
      size = 0;
   }
      else
   {
      CompRec *c = findComponent(id);
      if (c && getComponentStock(c) != 0)
      {
         have = true;
         shortTag = c->shortNameTag;
         smallName = c->smallBmp;
         largeName = c->largeBmp;
         longTag = c->longNameTag;
         smallDisName = c->smallDisBmp;
         largeDisName = c->largeDisBmp;
         tech = c->techLevel;
         combat = c->combatValue;
         flags = c->techBase;
         size = c->mountSize;
         spec = c->specTag;
         if (c->f24 == 0)
            mass = c->mass;
         else
            mass = c->mass * vehicle->def->massLimit5c;
         if (vehMountAt(vehicle, kind)->slot->maxSize < c->mountSize)
            unavail = true;
      }
   }
   }
   else if (k - 8 < 6)
   {
      if (id == 0)
      {
         have = true;
         shortTag = 0x1fc21;
         longTag = 0x1fc21;
         smallDisName = 0;
         largeDisName = 0;
         tech = 0;
         combat = 0;
         mass = 0;
         flags = 7;
         smallName = "no_weapon_s.bmp";
         size = 0;
         largeName = "no_weapon_l.bmp";
      }
      else
      {
         WeaponData *w = findWeaponData(id);
         if (w && getVehicleStock(w) != 0 && (w->id > 99 || w->id == mount->unk58) && (mount->type == 4 || w->loadName[0] != 0))
         {
            have = true;
            shortTag = w->shortNameTag;
            smallName = w->smallBmp;
            smallDisName = w->smDisabledBmp;
            longTag = w->longNameTag;
            largeName = w->largeBmp;
            largeDisName = w->lgDisabledBmp;
            tech = w->techLevel;
            combat = w->combatValue;
            mass = w->mass;
            spec = w->descriptionTag;
            flags = w->techBase;
            size = w->size;
            if (mount->level < w->size)
               unavail = true;
         }
      }
   }
   if (have)
   {
      Component *cell = new Component;
      cell->id = id;
      cell->techLevel = tech;
      cell->combatValue = combat;
      cell->mass = mass;
      cell->flags = flags;
      cell->size = size;
      cell->spec = spec;
      if (smallName && *smallName)
         cell->small = SimResource::loadByName(manager, smallName, true);
      if (smallDisName && *smallDisName)
         cell->smallDis = SimResource::loadByName(manager, smallDisName, true);
      if (largeName && *largeName)
         cell->large = SimResource::loadByName(manager, largeName, true);
      if (largeDisName && *largeDisName)
         cell->largeDis = SimResource::loadByName(manager, largeDisName, true);
      if ((bool) cell->large)
         cell->large->attribute |= 1;
      if ((bool) cell->largeDis)
         cell->largeDis->attribute |= 1;
      if (shortTag)
      {
         const char *str = SimTagDictionary::getString(shortTag);
         if (str)
            cell->label = stringTable.insert(str, true);
      }
      if (longTag)
      {
         const char *str = SimTagDictionary::getString(longTag);
         if (str)
            cell->name = stringTable.insert(str, true);
      }
      cell->unavailable = unavail;
      components.push_back(cell);
   }
   setNumCells(components.size());
}

};
