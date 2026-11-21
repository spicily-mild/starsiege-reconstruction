// Reconstruction (part c of the Vehicle file A between 0x4701c4 and 0x4728fc, Starsiege-only; retail 1.000 0x4721e4-0x472394: the bounding box of a part and the part off/on switches (sub_4721e4, sub_47233c, sub_472368); matcher veh7). A copy of the functions of vehicle_m2.cpp (draft, which holds the
// evidence and the other functions of the range). All names are GUESSES, see vehicle_p.h, vehicle_m.h and vehicle_m2.h.
#include "vehicle_m2.h"
#include <string.h>
#include <stdlib.h>
#include "console.h"
#include <m_base.h>
#include "simTagDictionary.h"
#include <stdarg.h>
#include <memstrm.h>
#include <stdio.h>
#include <m_trig.h>
#include <m_quat.h>
#include <m_euler.h>
#include "simAction.h"
#include "netGhostManager.h"
#include "simTerrain.h"
#include "simDamageEv.h"
#include <m_dot.h>
#include <m_mul.h>
#include <m_mat3.h>

// 0x4721e4 (GUESS 0.3): the bounding box of the part's first object (unit box when there is none)
void Vehicle::sub_4721e4(int part, Box3F *out)
{
   if (def->f180 != 0)
   {
      AimObj *si;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         si = sub518.img48->shape48;
      else
         si = image->unk234;
      ((TS::ShapeInstance *)si)->animateDetail(si->numDetails);
      TS::ShapeInstance::NodeInstance *node = sub_4688fc(part, -1);
      if (node == 0 || node->fObjectList.empty())
      {
         out->fMin.set(-1.0f, -1.0f, -1.0f);
         out->fMax.set(1.0f, 1.0f, 1.0f);
      }
      else
      {
         TS::ShapeInstance::ShapeObjectInstance *so = dynamic_cast<TS::ShapeInstance::ShapeObjectInstance *>(node->fObjectList[0]);
         if (so)
            so->getBox((TS::ShapeInstance *)si, *out);
         else
         {
            TS::ShapeInstance::PluginObjectInstance *po = dynamic_cast<TS::ShapeInstance::PluginObjectInstance *>(node->fObjectList[0]);
            if (po)
            {
               TS::ShapeInstance *item = (TS::ShapeInstance *)po->fpItem;
               item->getNode(0)->fObjectList[0]->getBox(item, *out);
            }
            else
            {
               out->fMin.set(-1.0f, -1.0f, -1.0f);
               out->fMax.set(1.0f, 1.0f, 1.0f);
            }
         }
      }
   }
}

// 0x47233c (veh6 name: called by 0x473b44; GUESS 0.2: the part is taken off the shape)
void Vehicle::sub_47233c(int part)
{
   if (def->f180 != 0 && mode == 0)
   {
      TS::ShapeInstance::NodeInstance *n = sub_4688fc(part, -1);
      TS::PartInstance::pullOff(n, false);
   }
}

// 0x472368 (veh6 name: called by 0x473f88; GUESS 0.2: the part is put back on the shape)
void Vehicle::sub_472368(int part)
{
   if (def->f180 != 0 && mode == 0)
   {
      TS::ShapeInstance::NodeInstance *n = sub_4688fc(part, -1);
      TS::PartInstance::putOn(n, false);
   }
}
