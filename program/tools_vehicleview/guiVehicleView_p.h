// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiVehicleView, the GuiShapeView that shows a Vehicle (RTTI 0x4c8ca8, 716 B = 0x2cc,
// base SimGui::GuiShapeView@0, vtable 0x6d8c5c with 63 slots, Responder vtable at +0x6c). Private header of recon/program/code/simGuiVehicleView*.cpp
// (nothing else includes it). Sources read first (sources.py GuiVehicleView, GuiShapeView): no Tribes relative; guiVehIcon_p.h and vehCustController_p.h
// declared the class before (stand-ins; guiVehIcon_p.h is the GuiVehIcon file's own private copy of this declaration). All names are GUESSES (0.2-0.3).
// Layout evidence (0x4edddc-0x4ee03f): +0x2c4 bool ownsVehicle (setVehicle clears it, showFile/loadVehicle set it after a load: the view deletes
// the vehicle it loaded itself), +0x2c8 Vehicle *vehicle.
#ifndef _GUIVEHICLEVIEW_P_H_
#define _GUIVEHICLEVIEW_P_H_

#include "guiShapeView_p.h"
#include "vehicle_p.h"

// helpers of another file (as SaveGame.h / PlayerManager_p.h: retail 0x467dc8 guessed name, 0x467da0 retail name)
SimObject *findFvhObject(const char *name, SimManager *manager);
Vehicle *loadVehicleFromMemory(int size, const void *data);

namespace SimGui
{

// the answer of the object query 0x494 (+0 type, +8 flag byte, +0x10/+0x14 zeroed, +0x18 the shape instance, +0x1c its thread); as DamageShapeQuery
// in simGuiHudDamage.h
struct VehicleShapeQuery : public SimQuery
{
   int d04;
   unsigned char flag08;
   int pad0c;
   int d10, d14;
   ESShapeInstance *shape;              // +0x18 (answer)
   TSShapeInstance::Thread *thread;     // +0x1c (answer)
   VehicleShapeQuery() { type = 0x494; flag08 = 0; d10 = 0; d14 = 0; }
};

class GuiVehicleView : public GuiShapeView
{
private:
   typedef GuiShapeView Parent;
public:
   bool ownsVehicle;                    // +0x2c4
   char pad2c5[3];
   Vehicle *vehicle;                    // +0x2c8

   virtual void onRemove();                              // slot 14, 0x4edddc
   virtual void onDeleteNotify(SimObject *object);       // slot 18, 0x4ede24
   void showFile(const char *name);                      // 0x4ede44 (GUESS 0.2)
   void loadVehicle(int size, const char *data);         // 0x4ede84 (GUESS 0.2)
   void setVehicle(Vehicle *v);                          // 0x4edecc (GUESS 0.2)
};

};

#endif //_GUIVEHICLEVIEW_P_H_
