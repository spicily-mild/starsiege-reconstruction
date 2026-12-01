// PART p1 of simGuiVehicleView.cpp (identical code; 5 functions 0x4edddc-0x4ee03c, the swapped part). The constructor 0x4eddb0 and the thunks 0x4ee040-0x4ee08f wait (C30).
// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehicleView (layout: guiVehicleView_p.h; all names GUESSES 0.2-0.3).
// Bounds of the 1999 file (evidence, vehicleview run 2026-12-01): it starts at 0x4edc10 (the previous file, GuiShapeView, ends with its ten Responder thunks
// 0x4edbc0-0x4edc0f, see simGuiShapeView.cpp; 0x4edc10-0x4eddaf is the helper set of small inline TS functions again, 0x4edcbc-0x4eddb0 swapped as
// helperSet_4edcbc.cpp). First vtable user: the constructor 0x4eddb0 (mov [ebx],0x6d8c5c at 0x4eddba, 44 B, not written here: outside this run's
// limits). My range 0x4edddc-0x4ee03f: onRemove, onDeleteNotify, showFile, loadVehicle, setVehicle. The file ends with the ten 8-byte Responder thunks
// 0x4ee040-0x4ee08f (add eax,-0x6c; jmp): compiler output that comes with the constructor (C30), so not written; 0x4ee090 starts the helper set of the next
// file (helperSet_4ee090.cpp, swapped). Data: none of its own in the range (vtable 0x6d8c5c belongs to the constructor).
#include "guiVehicleView_p.h"

namespace SimGui
{

// 0x4edddc (slot 14)
void GuiVehicleView::onRemove()
{
   if (vehicle)
   {
      clearNotify(vehicle);
      if (ownsVehicle)
         manager->deleteObject(vehicle);
   }
   vehicle = 0;
   instance = 0;
   Parent::onRemove();
}

// 0x4ede24 (slot 18)
void GuiVehicleView::onDeleteNotify(SimObject *object)
{
   if (object == vehicle)
   {
      vehicle = 0;
      instance = 0;
   }
   Parent::onDeleteNotify(object);
}

// 0x4ede44: a vehicle from a .fvh file, owned by the view
void GuiVehicleView::showFile(const char *name)
{
   Vehicle *v = (Vehicle *)findFvhObject(name, manager);
   if (v)
   {
      v->disabled = true;
      v->unk9b8 = 1;
      manager->addObject(v);
      setVehicle(v);
      ownsVehicle = true;
   }
}

// 0x4ede84: a vehicle from a memory blob, owned by the view
void GuiVehicleView::loadVehicle(int size, const char *data)
{
   if (size && data)
   {
      Vehicle *v = loadVehicleFromMemory(size, data);
      if (v)
      {
         v->disabled = true;
         v->unk9b8 = 1;
         manager->addObject(v);
         setVehicle(v);
         ownsVehicle = true;
      }
   }
}

// 0x4edecc
void GuiVehicleView::setVehicle(Vehicle *v)
{
   if (vehicle)
   {
      clearNotify(vehicle);
      if (ownsVehicle)
         manager->deleteObject(vehicle);
   }
   ownsVehicle = false;
   instance = 0;
   if ((vehicle = v) != 0)
   {
      deleteNotify(vehicle);
      VehicleShapeQuery q;
      vehicle->processQuery(&q);
      instance = q.shape;
      if (instance)
      {
         instance->setDetailLevel(0);
         TSShapeInstance::Thread *thread = q.thread;
         if (thread)
         {
            thread->SetSequence(0, 0.0f, true);
            thread->SetPosition(0.0f);
         }
         instance->updateDetail();
         HercImage *img = vehicle->image;
         if (img)
         {
            if (img->cockpitNodes.size())
               instance->resetObjectAnim(img->cockpitNodes[0], img->unk2e0, 0.0f);
            if (img->headNodes.size())
               instance->resetObjectAnim(img->headNodes[0], img->unk2e0, 0.0f);
         }
         pitch = 0.27f;
         yaw = 3.68f;
         center = instance->getShape().fCenter;
         autoRun = true;
         lastTime = manager->getCurrentTime();
      }
   }
}

};
