// Reconstruction (partial file p5 of the HudMapView render group, Starsiege-only; retail 1.000 0x5102fc-0x510840: HudMapView::renderLayer1, FIRST DRAFT, GUESS 0.1;
// run hudbw15). Bounds (evidence): 0x5101bc onRender ends at 0x5102fc (constant 256.0 at 0x5102f8), 0x510840 starts renderLayer2. Reading: the grid. The colour comes
// from the local player's slot: the client world's table (SimGame::getWorld(CLIENT)+0x4110 -> +0x14) holds up to 16 slots of 0x428 B (count at +0x4284, id at
// +0x424 of the table + k * 0x428); retail walks them as an unrolled chain testing for id 0x7bb (the first slot is the default), takes slot->info (+0x40c)->+0xeb as
// the line colour and draws 1024 / (500 * 1/8192 * 1024 = 62.5) + 1 horizontal and as many vertical lines, spaced 500 * (1/8192) * 1024 * ppu apart, centred on the
// map (0x400 minus the span, halved). The 16 comparisons are an if/else chain as in retail (an original inline function or macro is possible; GUESS).
#include "hudBase_w15_p.h"
#include "simGame.h"
#include "simWorld.h"

struct HudSlotInfo { char pad0[0xeb]; unsigned char colour; };                  // GUESS 0.1
struct HudSlot { char pad0[0x40c]; HudSlotInfo *info; char pad410[0x420 - 0x410]; int id; char pad424[0x428 - 0x424]; };   // 0x428 B at table+4+k*0x428
struct HudSlotTable { int pad0; HudSlot slot[16]; int count; };                 // count at +0x4284
struct HudWorldView { char pad0[0x4110]; struct { char pad0[0x14]; HudSlotTable *table; } *owner; };

namespace SimGui
{

void HudMapView::renderLayer1(GFXSurface *sfc, Point2I offset)
{
   HudWorldView *world = reinterpret_cast<HudWorldView *>(SimGame::get()->getWorld(SimGame::WorldType(2)));
   HudSlotTable *table = world->owner->table;
   HudSlot *slot;
   if (table->count >= 1 && table->slot[0].id == 0x7bb)
      slot = &table->slot[0];
   else if (table->count >= 2 && table->slot[1].id == 0x7bb)
      slot = &table->slot[1];
   else if (table->count >= 3 && table->slot[2].id == 0x7bb)
      slot = &table->slot[2];
   else if (table->count >= 4 && table->slot[3].id == 0x7bb)
      slot = &table->slot[3];
   else if (table->count >= 5 && table->slot[4].id == 0x7bb)
      slot = &table->slot[4];
   else if (table->count >= 6 && table->slot[5].id == 0x7bb)
      slot = &table->slot[5];
   else if (table->count >= 7 && table->slot[6].id == 0x7bb)
      slot = &table->slot[6];
   else if (table->count >= 8 && table->slot[7].id == 0x7bb)
      slot = &table->slot[7];
   else if (table->count >= 9 && table->slot[8].id == 0x7bb)
      slot = &table->slot[8];
   else if (table->count >= 10 && table->slot[9].id == 0x7bb)
      slot = &table->slot[9];
   else if (table->count >= 11 && table->slot[10].id == 0x7bb)
      slot = &table->slot[10];
   else if (table->count >= 12 && table->slot[11].id == 0x7bb)
      slot = &table->slot[11];
   else if (table->count >= 13 && table->slot[12].id == 0x7bb)
      slot = &table->slot[12];
   else if (table->count >= 14 && table->slot[13].id == 0x7bb)
      slot = &table->slot[13];
   else if (table->count >= 15 && table->slot[14].id == 0x7bb)
      slot = &table->slot[14];
   else if (table->count >= 16 && table->slot[15].id == 0x7bb)
      slot = &table->slot[15];
   else
      slot = &table->slot[0];
   unsigned colour = slot->info->colour;
   float spacing = 0.00012207f * 1024.0f * 500.0f;
   int lines = (int)(1024.0f / spacing);
   int start = (0x400 - (int)(1024.0f / spacing)) / 2;
   lines = lines + 1;
   for (int i = 0; i < lines; i++)
   {
      float y = (float)start + (float)i * spacing;
      Point2I a = toScreen(Point2F(0.0f, y));
      Point2I b = toScreen(Point2F(1024.0f, y));
      a += offset;
      b += offset;
      sfc->drawLine2d(&a, &b, colour);
   }
   for (int j = 0; j < lines; j++)
   {
      float x = (float)start + (float)j * spacing;
      Point2I a = toScreen(Point2F(x, 0.0f));
      Point2I b = toScreen(Point2F(x, 1024.0f));
      a += offset;
      b += offset;
      sfc->drawLine2d(&a, &b, colour);
   }
}

}
