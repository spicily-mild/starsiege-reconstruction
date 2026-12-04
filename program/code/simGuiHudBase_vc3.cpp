// Reconstruction (DRAFT vc3 of the HudMapView file, Starsiege-only; retail 1.000 0x50e8ec-0x50f804, 3864 B: rebuild the map's icon list every frame (probably the
// map's collect/update member; 161st run bf_hudbase_a). GUESS name collectIconsAll 0.2. NOT cut into a part: not matched (DIFF), the helpers 0x50d438/0x50dc4c/
// 0x54d6ac/0x54d938/0x54d8fc/0x488bd0/0x419534 are free stand-ins; the box and the sensor/orders sections are rough.
// Shape (from the retail decompile): $Gui::MapCheat read into 0x6dd775; the SimGame manager (type 1 or 2) gives the container (findObject 7)
// and a list (slot 0x68 with the names "playerSquad"... of the table 0x6dd7e0, four entries); every squad entry that has a vehicle gets an icon (0x50d438 fills,
// 0x50dc4c asks whether the id is known, 0x50dc80 removes it, 0x54d6ac/0x54d938 refresh the sensor); the icon is pushed on the Vector at +0x1ac (0x60 B, copied by rep movsd);
// then a container query (mask 0xa0000) over a box around the map centre lists the remaining objects: each one that is visible adds an icon the same way
// (0x50e500 for the range and the name); finally nearestEnemy 0x50e648 (outside the multiplayer case), the draw order sort (0x55ced4 with the comparator 0x50d2b8),
// restore of the selection (0x512348), collectIconPtrs 0x50ff34, mergeIcons 0x50fbbc, placeAllLabels 0x50fc7c and 0x50f804.
#include "code/hudHover_p.h"
#include "vehicle_p.h"
#include "simContainer.h"
#include "console.h"
#include <stdlib.h>

namespace SimGui
{

char iconFill(HudMapView *map, HudMapIcon *icon, SimObject *obj, int kind);      // 0x50d438
int  iconKnown(HudMapView *map, Int32 id);                                       // 0x50dc4c
void iconRange(HudMapView *map, HudMapIcon *icon, SimObject *obj, unsigned char team);   // 0x50e500 (vc1)
void nearestEnemy(HudMapView *map, Vehicle *self);                               // 0x50e648 (vc2)
void collectIcons(HudMapView *map, Vector<HudMapIcon> &out);                     // 0x50fec0
void collectIconPtrs(HudMapView *map, Vector<HudMapIcon *> &out);                // 0x50ff34
void mergeIcons(HudMapView *map, Vector<HudMapIcon> &list);                      // 0x50fbbc
void placeAllLabels(HudMapView *map);                                            // 0x50fc7c
void drawIcon(HudMapView *map, HudMapIcon *icon);                                // 0x50d6a4
void placeLabels(HudMapView *map);                                                // 0x50f804 (simGuiHudBase_w1.cpp; was finishMap (stand-in), 2026-12-04)
Vehicle *playerVehicle(SimObject *from);                                         // 0x6a9464 (the dynamic_cast helper, as a function: stand-in)
int __cdecl hudMapIconCompare(const HudMapIcon *a, const HudMapIcon *b);          // 0x50d2b8 (simGuiHudBase_x1.cpp; was iconCompare(const void *, const void *) (stand-in), 2026-12-04)

static bool mapCheat;                         // 0x6dd775
static float lastTime;                        // 0x6dd7f0
static const char *squadNames[4];             // 0x6dd7e0 ("playerSquad", ...)

struct MapAccess2 : public HudMapView { SimManager *mgr() { return manager; } };

void collectIconsAll(HudMapView *map)
{
   mapCheat = Console->getBoolVariable("$Gui::MapCheat", false);
   SimManager *mgr = static_cast<MapAccess2 *>(map)->mgr();
   SimContainer *root = static_cast<SimContainer *>(mgr->findObject(7));
   map->flag1cc = false;
   map->iconPtrs.setSize(0);
   Vector<HudMapIcon> old(5);
   collectIcons(map, old);
   bool hadSel = map->selIcon != 0;
   HudMapIcon selCopy;
   if (hadSel)
      selCopy = *map->selIcon;
   map->icons.setSize(0);
   unsigned char team = 0;
   Vehicle *player = playerVehicle(0);
   for (int k = 0; k < 4; k++)
   {
      HudMapIcon ic;
      Vehicle *v = playerVehicle(0);
      if (iconFill(map, &ic, v, k))
      {
         if (iconKnown(map, ic.id))
            map->removeIcon(ic.id);
         map->icons.push_back(ic);
      }
   }
   SimContainerQuery q;
   SimContainerList list;
   q.id = 0;
   q.type = -1;
   q.mask = 0xa0000;
   q.detail = 0;
   root->findIntersections(q, &list);
   for (int i = 0; i < list.size(); i++)
   {
      HudMapIcon ic;
      if (iconFill(map, &ic, list[i], 5))
      {
         iconRange(map, &ic, list[i], team);
         map->icons.push_back(ic);
      }
   }
   if (!mapCheat)
      nearestEnemy(map, player);
   for (int j = 0; j < map->icons.size(); j++)
      drawIcon(map, &map->icons[j]);
   qsort(&map->icons[0], map->icons.size(), sizeof(HudMapIcon), (int (__cdecl *)(const void *, const void *)) hudMapIconCompare);
   if (hadSel)
      map->selectById(0, 0, selCopy.id);
   collectIconPtrs(map, map->iconPtrs);
   mergeIcons(map, old);
   placeAllLabels(map);
   placeLabels(map);
}

}
