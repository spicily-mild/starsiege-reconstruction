// Reconstruction (partial file p4 of the HudMapView render group, Starsiege-only; retail 1.000 0x510fb8-0x5112b0: HudMapView::renderLayer3, FIRST DRAFT, GUESS 0.1;
// run hudbw15). Bounds (evidence): 0x510df4-0x510fb8 is renderLayer4 (p2), 0x5112b4 is drawAllIcons (draft w2q_drawall.cpp, not this run's); the function's own float
// constant (0.125) follows it in retail's code stream. Reading: when the debug flag 0x74d85c is set, for every icon of kind other than 0 and 5 look up its object
// in the client manager (SimGame::getManager(1), vcall 0x68 = findObject), read the last order of the object's order list (Vehicle::orders at +0x754) and draw a
// line from the icon to the order's target in the map: type 2 (target object, colour 0xf2), type 4 (a position or an object: 0xff; 0xf1 for a StaticShape
// target) and type 8 (target object, 0xf1). The cast of the target's SimMovement to StaticShape pushes descriptors 0x4075e8 -> 0x447380 (checked by funcdiff xt).
#include "hudBase_w15_p.h"
#include "simGame.h"
#include "simMovement.h"
#include "vehicle_p.h"

class StaticShape : public SimMovement { public: int findTarget(int id); };   // stand-in (esShapeInstance_p.h line 55 holds the same declaration; retail RTTI 1896 B)

namespace SimGui
{

extern bool mapShowOrders;   // 0x74d85c (GUESS 0.1: a debug flag; BSS of another file)

static inline Point2F mapDelta(Point2F p, Point2F o)   // GUESS 0.1, as p2
{
   Point2F r;
   r.x = p.x - o.x;
   r.y = o.y - p.y;
   return r;
}

struct HudOrderPos { char pad0[0x10]; float x, y; };   // the order's +0x10/+0x14 (OrderRetreat/OrderAttack have other fields there; GUESS 0.2)

void HudMapView::renderLayer3(GFXSurface *sfc, Point2I offset)
{
   if (mapShowOrders)
   {
      SimManager *mgr = SimGame::get()->getManager(SimGame::WorldType(1));
      for (int i = 0; i < icons.size(); i++)
      {
         if (icons[i].int4c != 5 && icons[i].int4c != 0)
         {
            Vehicle *veh = static_cast<Vehicle *>(mgr->findObject(icons[i].id));
            if (veh->orders.size() != 0)
            {
               Vehicle::Order *order = veh->orders.last();
               bool have = false;
               unsigned char colour;
               Point3F wp;
               switch (order->type)
               {
                  case 2:
                     have = true;
                     colour = 0xf2;
                     wp = reinterpret_cast<HudNavMarkerView *>(mgr->findObject(order->target))->pos;
                     break;
                  case 4:
                     {
                        Vehicle::Order *o4 = order;
                        if (o4->target != 0)
                        {
                           have = true;
                           SimObject *target = mgr->findObject(o4->target);
                           wp = reinterpret_cast<HudNavMarkerView *>(target)->pos;
                           if (dynamic_cast<StaticShape *>(static_cast<SimMovement *>(target)))
                              colour = 0xff;
                           else
                              colour = 0xf1;
                        }
                        else if (veh->nav->unkA4 != 0)
                        {
                           have = true;
                           wp.x = reinterpret_cast<HudOrderPos *>(o4)->x;
                           wp.y = reinterpret_cast<HudOrderPos *>(o4)->y;
                           colour = 0xff;
                        }
                     }
                     break;
                  case 8:
                     have = true;
                     colour = 0xf1;
                     wp = reinterpret_cast<HudNavMarkerView *>(mgr->findObject(order->target))->pos;
                     break;
               }
               if (have)
               {
                  Point2F a(wp.x, wp.y);
                  Point2F d = mapDelta(a, mapViewOffset);
                  d.x = 0.125f * d.x;
                  d.y = 0.125f * d.y;
                  Point2I e((int)(d.x * pixelsPerUnit), (int)(d.y * pixelsPerUnit));
                  Point2I from(icons[i].screen.x + offset.x, icons[i].screen.y + offset.y);
                  Point2I to(e.x + offset.x, e.y + offset.y);
                  sfc->drawLine2d(&from, &to, colour);
               }
            }
         }
      }
   }
}

}
