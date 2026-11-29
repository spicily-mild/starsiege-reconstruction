// Reconstruction (partial file 2 of the DatPlugin file, retail 1.000 0x4188d4-0x41922c): ~DatPlugin (clears the global definition lists),
// ~VehicleDefinition and the Flyer/Tank/Herc destructors, the Vector<T> template instances they use, and the inline startFrame/endFrame.
// All names GUESSES unless a string gives them. See DatPlugin_p.h for the list declarations and the layout evidence.
#include "DatPlugin_p.h"

typedef Vector<HardPointDefinition> VecB;

// 0x4188d4 (slot 1): empties every definition list the data scripts filled
DatPlugin::~DatPlugin()
{
   VectorPtr<VehicleDefinition *> *vehicleDefsP = &vehicleDefs;
   for (int i = 0; i < vehicleDefsP->size(); i++)
      delete (*vehicleDefsP)[i];
   vehicleDefsP->clear();
   vehicleDefsP->compact();
   VectorPtr<WeaponDefinition *> *weaponDefsP = &weaponDefs;
   for (int i = 0; i < weaponDefsP->size(); i++)
      delete (*weaponDefsP)[i];
   weaponDefsP->clear();
   weaponDefsP->compact();
   VectorPtr<ProjDef *> *projDefsP = &projDefs;
   for (int i = 0; i < projDefsP->size(); i++)
      delete (*projDefsP)[i];
   projDefsP->clear();
   projDefsP->compact();
   VectorPtr<TurretDefinition *> *turretDefsP = &turretDefs;
   for (int i = 0; i < turretDefsP->size(); i++)
   {
      TurretDefinition *t = (*turretDefsP)[i];
      if (t)
      {
         delete[] t->name8;
         delete[] t->nameC;
         delete[] t->name24;
         t->v30.~VecB();
         operator delete(t);
      }
   }
   turretDefsP->clear();
   turretDefsP->compact();
   VectorPtr<ComponentDefinition *> *componentDefsP = &componentDefs;
   for (int i = 0; i < componentDefsP->size(); i++)
      delete (*componentDefsP)[i];
   componentDefsP->clear();
   componentDefsP->compact();
   shieldDefinitions.clear();
   shieldDefinitions.compact();
   shieldModulatorDefinitions.clear();
   shieldModulatorDefinitions.compact();
   shieldAmplifierDefinitions.clear();
   shieldAmplifierDefinitions.compact();
   partRecs.clear();
   partRecs.compact();
   aeRecs.clear();
   aeRecs.compact();
   toggleRecs.clear();
   toggleRecs.compact();
   list74bc4c.clear();
   list74bc4c.compact();
   list74b830.clear();
   list74b830.compact();
   list74b840.clear();
   list74b840.compact();
   engineRecs.clear();
   engineRecs.compact();
   cloakRecs.clear();
   cloakRecs.compact();
   ecmRecords.clear();
   ecmRecords.compact();
   toggledRecords.clear();
   toggledRecords.compact();
   armorRecs.clear();
   armorRecs.compact();
}

// 0x418b7c (slot 0 of the VehicleDefinition vtable 0x6b7008)
VehicleDefinition::~VehicleDefinition()
{
   if (listA)
   {
      for (int i = 0; i < listA->size(); i++)
         delete (*listA)[i];
      delete listA;
   }
   if (listB)
   {
      for (int i = 0; i < listB->size(); i++)
         delete (*listB)[i];
      delete listB;
   }
}

