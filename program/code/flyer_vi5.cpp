// Reconstruction (partial file of the Flyer, Starsiege-only; retail 1.000 0x4421d4: setVehicleType, 1,092 B). Copied from the draft flyer_p4b.cpp (its first function), against flyer_vi.h. Names GUESSES (see flyer_vi.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_vi.h"
#include "console.h"

// the id tables setVehicleType passes to Damage::hasPart/getPart (retail 0x6b9704 and 0x6b9714; values read from the retail data; GUESS names)
static const int podPartIds[4] = { 0x2a, 0x2c, 0x2b, 0x2d };
static const int bodyPartIds[4] = { 0x2e, 0x30, 0x2f, 0x31 };

inline ResourceManager *getResourceManager(SimManager *m)
{
   ResHolder *holder = (ResHolder *)m->findObject(2);
   return holder ? holder->rm : 0;
}

// 0x4421d4 (vtable slot 64, retail name Flyer::setVehicleType): as Tank's, then looks up the damage parts and the four pod nodes
void Flyer::setVehicleType(int id)
{
   vehicleId = id;
   def = findDef(id);
   ResourceManager *rm = getResourceManager(manager);
   hdr590 = rm->load(def->shapeName, true);
   obj594 = new ESShapeInstance(hdr590, *rm);
   if (image)
      image->unk234 = obj594;
   flag20a = true;
   weapons->configure(&def->numBytes);
   obj234.addProfile(0, (DamageShapeOwner *)obj594);
   obj234.sub_463b08(SimGame::get()->getManager(SimGame::SERVER) == manager, flags5d8.test(1), def->list138, def->list148);
   sub_477cc0();
   thread = obj594->CreateThread();
   thread->SetSequence(1, 0.0f, true);
   podPart[0] = 0;
   podPart[1] = 0;
   podPart[2] = 0;
   podPart[3] = 0;
   partD84 = 0;
   const int *tbl = bodyPartIds;
   int *dst = partD88;
   int i;
   for (i = 0; i < 4; i++, dst++, tbl++)
   {
      if (obj234.hasPart(*tbl))
         *dst = (int)obj234.getPart(*tbl);
      else
         *dst = 0;
   }
   if (obj234.hasPart(0x32))
      partD84 = (int)obj234.getPart(0x32);
   const int *tp = podPartIds;
   TS::ShapeInstance::Thread **zp = podThr;
   Point3F *pp = podPos;
   for (i = 0; ((FlyerDef *)def)->numPods > i; i++, tp++, zp++, pp++)
   {
      *zp = 0;
      if (obj234.hasPart(*tp))
         podPart[i] = (FlyerPartRef *)obj234.getPart(*tp);
      int idx;
      switch (i)
      {
      case 0: idx = obj594->getShape().findNode("Left_PodA0"); break;
      case 1: idx = obj594->getShape().findNode("Right_PodA0"); break;
      case 2: idx = obj594->getShape().findNode("Left_PodB0"); break;
      case 3: idx = obj594->getShape().findNode("Right_PodB0"); break;
      default: idx = -1; break;
      }
      TS::ShapeInstance::NodeInstance *n = obj594->getNode(idx);
      if (n->fObjectList.size() == 0)
         *pp = n->fpTransform->p;
      else
      {
         Box3F box;
         n->fObjectList[0]->getBox(obj594, box);
         Point3F c(box.fMin.x + box.fMax.x, box.fMin.y + box.fMax.y, box.fMin.z + box.fMax.z);
         c *= 0.5f;
         c += ((FlyerDef *)def)->podOffset[i];
         m_mul(c, *n->fpTransform, pp);
      }
   }
   flagD68 = 0;
   initialize();
}

