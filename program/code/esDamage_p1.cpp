// Reconstruction (retail 1.000), Starsiege-only, PART 1 (retail 0x462268-0x4624e0, data 0x6c4f74-0x6c5a60). Second of two 1999 files in 0x461748-0x464974 (the first is ssTimerSet.cpp, 0x461748-0x462268):
// Damage and ESDamage, retail 0x462268-0x464974, data 0x6c4f74-0x6c5af0.
// Bounds (evidence): 0x462268 is the first function that reads the name table 0x6c4f74 (data of this file; the SSTimerSet vtables end at
// 0x6c4f74) and nothing between the SSTimerSet type descriptors and it belongs to Damage. The file ends with the static constructor 0x46492c
// (the Random generator 0x71ef08 and the four TS::Material statics at 0x71f304) and its destructor 0x464958, then the Vector<Damage::
// CollisionImageProfile> dtor/ctor/resize triple 0x464b60/0x464b90/0x464bac is the tail (type descriptors of TS::Shape::Mesh etc. between
// 0x464974 and 0x464b60 belong to the next file, ESShapeInstance). Damage and ESDamage are ONE file: the startup entry 0x46492c covers
// the statics of both (tables/startup_anchors.csv). The ESDamage vtable 0x6b9aa8 is a communal, ESDamage's constructor and destructor are
// inline elsewhere (Vehicle's constructor 0x4670f8 calls the Damage constructor 0x462f60 for the ESDamage at +0x234).
// File name esDamage.cpp and every name are GUESSES (confidence 0.3), see esDamage.h. Several argument lists and offsets of foreign objects
// (DamageHit, DamageSource, DamageShapeOwner) are stand-ins with the retail offsets, named by use only.
#include <sim.h>
#include <grdBlock.h>
#include <grdFile.h>
#include <simAction.h>
#include <simev.h>
#include <console.h>
#include <string.h>
#include <simTagDictionary.h>
#include <math.h>
#include <ts_CelAnimMesh.h>
#include <ts_material.h>
#include "esDamage.h"

struct DamageName { int id; const char *name; };

// generated from retail 0x6c4f74 (56 pairs) and 0x6c5138 (55 rows of 32 bytes)
DamageName damageNames[56] = {
   { 0, "head" },
   { 1, "pelvis" },
   { 2, "leftPod" },
   { 3, "rightPod" },
   { 4, "leftThigh" },
   { 5, "rightThigh" },
   { 6, "leftLeg" },
   { 7, "rightLeg" },
   { 8, "leftCalf" },
   { 9, "rightCalf" },
   { 10, "leftFoot" },
   { 11, "rightFoot" },
   { 12, "topPod" },
   { 54, "weapon" },
   { 13, "tankHead" },
   { 14, "body" },
   { 15, "leftTread" },
   { 16, "leftTreadB" },
   { 17, "rightTread" },
   { 18, "rightTreadB" },
   { 19, "rearTread" },
   { 20, "centerTread" },
   { 21, "bumper" },
   { 22, "cargoA" },
   { 23, "cargoB" },
   { 26, "tankLeftPod" },
   { 27, "tankRightPod" },
   { 28, "tankLeftPod2" },
   { 29, "tankRightPod2" },
   { 24, "topPodA" },
   { 25, "topPodB" },
   { 30, "leftLegA" },
   { 31, "leftLegB" },
   { 32, "leftLegC" },
   { 33, "rightLegA" },
   { 34, "rightLegB" },
   { 35, "rightLegC" },
   { 36, "flyerHead" },
   { 37, "flyerBody" },
   { 38, "leftWing1" },
   { 39, "leftWing2" },
   { 40, "rightWing1" },
   { 41, "rightWing2" },
   { 42, "leftEngine1" },
   { 43, "leftEngine2" },
   { 44, "rightEngine1" },
   { 45, "rightEngine2" },
   { 46, "flyerLeftFoot1" },
   { 47, "flyerLeftFoot2" },
   { 48, "flyerRightFoot1" },
   { 49, "flyerRightFoot2" },
   { 50, "tail" },
   { 64, "armor" },
   { 65, "leftServos" },
   { 66, "rightServos" },
   { 67, "pilot" },
};
int damageNameCount = 56;
char partNodeNames[0x37][32] = {
   "head",
   "Pelvis",
   "Left_Pod1",
   "Right_Pod1",
   "Left_Thigh",
   "Right_Thigh",
   "Left_Leg",
   "Right_Leg",
   "Left_Calf",
   "Right_Calf",
   "Left_Foot",
   "Right_Foot",
   "Top_Pod",
   "head",
   "Body",
   "Left_Tread",
   "Left_TreadB",
   "Right_Tread",
   "Right_TreadB",
   "Rear_Tread",
   "Tread",
   "Bumper",
   "cargoA",
   "cargoB",
   "Top_PodA",
   "Top_PodB",
   "Left_Pod1",
   "Right_Pod1",
   "Left_Pod2",
   "Right_Pod2",
   "Left_LegA",
   "Left_LegB",
   "Left_LegC",
   "Right_LegA",
   "Right_LegB",
   "Right_LegC",
   "head",
   "Body",
   "Left_WingA",
   "Left_WingB",
   "Right_WingA",
   "Right_WingB",
   "Left_PodA",
   "Left_PodB",
   "Right_PodA",
   "Right_PodB",
   "Left_FootA",
   "Left_FootB",
   "Right_FootA",
   "Right_FootB",
   "Tail",
   "coll0",
   "coll1",
   "",
   "Weapon",
};


// statics of later functions that sit in _DATA between the name rows and the literals in retail (0x6c5818, 0x6c581c); defined here so that
// this part's _DATA covers them (GUESS names)
float damageLastRepairRest = 0.0f;   // 0x6c5818: what the last repair left over
bool damageMaterialsReady = false;   // 0x6c581c
// retail 0x462268: a float read through the first member (GUESS: a source-profile reference class; 0 when unset)
struct DamageSourceRef
{
   DamageSource *source;
   float getScale();
};
float DamageSourceRef::getScale()
{
   if (source)
      return *(float *)((char *)source + 0x154);   // DamageSource +0x154 (GUESS name scale)
   return 0.0f;
}

// 0x462280: part id for a part name (-1 when unknown)
int damagePartId(const char *name)
{
   for (int i = 0; i < damageNameCount; i++)
      if (stricmp(damageNames[i].name, name) == 0)
         return damageNames[i].id;
   return -1;
}

// 0x4622b8: part name for a part id ("none" when unknown)
const char *damagePartName(int id)
{
   for (int i = 0; i < damageNameCount; i++)
      if (id == damageNames[i].id)
         return damageNames[i].name;
   return "none";
}

// 0x4622dc
float Damage::getHealthFraction(int id)
{
   Component *c = getPart(id);
   if (c)
      return c->health / c->maxHealth;
   return 0.0f;
}

// 0x4622f8: ids of the main parts (id above 0x3f)
void Damage::collectMainIds(Vector<int> *out)
{
   out->clear();
   for (int i = 0; i < parts.size(); i++)
   {
      int id = parts[i]->id;
      if (id > 0x3f)
         out->push_back(id);
   }
}

// 0x462348
bool Damage::hasPart(int id)
{
   if (lookupDirty)
   {
      memset(lookup, -1, sizeof(lookup));
      for (int i = 0; i < parts.size(); i++)
         lookup[parts[i]->id] = i;
      lookupDirty = false;
   }
   return (int)lookup[id] != -1;
}

// 0x462398
Damage::Component *Damage::getPart(int id)
{
   if (lookupDirty)
   {
      memset(lookup, -1, sizeof(lookup));
      for (int i = 0; i < parts.size(); i++)
         lookup[parts[i]->id] = i;
      lookupDirty = false;
   }
   int index = lookup[id];
   return index == -1 ? 0 : parts[index];
}

// 0x4623f8: ids of the destroyed parts whose id lies in lo..hi
void Damage::collectIds(int lo, int hi, Vector<int> *out)
{
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      if (c->id >= lo && c->id <= hi && c->destroyed)
         out->push_back(parts[i]->id);
   }
}

// 0x462478 (slot 0): resolves the key of each part from its profile and the index of the part it is linked to
void Damage::resolve()
{
   for (int i = 0; i < parts.size(); i++)
   {
      Component *c = parts[i];
      if (c->profileIndex != -1)
         c->key = profiles[c->profileIndex].key;
      if (c->linkedId != -1)
      {
         c->linkedIndex = -1;
         for (int j = 0; j < parts.size(); j++)
            if (parts[j]->id == c->linkedId)
            {
               c->linkedIndex = j;
               break;
            }
      }
   }
   needsLink = false;
}

