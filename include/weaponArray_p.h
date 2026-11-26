// Reconstruction (private header of weaponArray*.cpp, weaparr run 2026-11-26; nothing else includes it). Views the shared Weapon.h
// does not declare yet; every name is a GUESS (0.2-0.3). Offsets read off retail 1.000 0x49797c (Weapon::processQuery).
#ifndef _WEAPONARRAY_P_H_
#define _WEAPONARRAY_P_H_
#include "Weapon.h"
#include <m_mul.h>
// WeaponData continues past shotCount (+0x144): +0x148 is a Point3F offset rotated by the mount's transform to place the light (GUESS 0.2).
struct WeaponDataMuzzle : public WeaponData { Point3F muzzle; };   // +0x148
// the light object at Weapon +0xa0: +0x04 a byte flag, +0xa4 its world position (Weapon +0x144; set by processQuery 0x403) (GUESS 0.2)
struct WeaponLightView { int pad0; bool flag4; char pad5[0xa4 - 5]; Point3F wpos; };
// the reply of the light query 0x403 (SimLightQuery, Tribes simLightGrp.h: count, ambient ColorF, up to five lights)
struct WeaponLightQuery : public SimQuery { int count; ColorF ambient; void *light[5]; };
inline void weaponLightReply(WeaponLightQuery *q, void *l) { q->count = 1; q->light[0] = l; q->ambient.set(); }
#endif
