// Reconstruction (private header of Weapon_w14*.cpp, weaponw14 run 2026-12-05; nothing else includes it). Retail 1.000 0x499204-0x499ff4. Names are GUESSES.
#ifndef WEAPON_W14_P_H
#define WEAPON_W14_P_H
#include "vehicle_p.h"
#include "simTerrain.h"
#include "aimRet_w7_p.h"   // AimQuery495 (the 0x495 query: transform at +4, velocity at +0x38, point at +0x50)
#include <m_base.h>
#include <m_dot.h>
#include <m_mul.h>
#include <m_point.h>
#include <math.h>
// 0x499b0c (1,256 B; GUESS name 0.3): the aim point for a target that moves in a ballistic arc (called by Weapon::sub_499204 when the vehicle's definition
// has the byte +0x110 set): solves the shot speed against the gravity of the terrain container (findObject(8), virtual 0xc8 = getContainerProperties).
// Retail calls it with the Weapon in eax, the vehicle in edx, the target in ecx and the out pointer on the stack: a free function (Weapon.h cannot be edited).
bool weaponBallisticAim(Weapon *w, Vehicle *v, Obj604 *target, Point3F *out);
#endif
