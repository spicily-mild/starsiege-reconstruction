// Reconstruction (partial file p25, Starsiege-only). Retail 1.000 0x49a1b4-0x49a310: Weapon::setEffectList, WeaponEffectList::init (Weapon file B, Weapon_c.cpp; file bounds in Weapon_p1.cpp). All names are GUESSES (0.3). The twin
// WeaponArrayMountEvent_49a170.cpp (pack, 0x49a170) lies in front of this part, CMDConsole_g_49a5f0.cpp (0x49a5f0) behind it.
// update (0x49a310) is Weapon_p27.cpp (registers-only difference, not swappable). WeaponEffectList (Weapon.h) is a small random-walk generator: four offsets (jitter) move with four velocities (drift); when the
// time passes nextTime, new random velocities are drawn, one axis may be forced to +-1 (getInt(0, 5), six cases), the velocities are made
// relative to the offsets and scaled by 1/length, and nextTime moves on by the length (x 4/3). The Random is file B's private global
// at 0x7204c4 (initialised by the static init 0x49a6b8). The weapons that follow it are in weapons (+4, a Vector, 0x49a5f0 adds one).
#include "Weapon.h"
#include <m_random.h>
#include <m_base.h>

extern Random weaponEffectRng;   // 0x7204c4 (GUESS name 0.3)

// 0x49a5f0 is swapped as the twin CMDConsole_g::addConsumer (Vector<Weapon*>::push_back of the list at +4); this part calls it by that name.
struct CMDConsumer_g;
struct CMDConsole_g
{
   void addConsumer(CMDConsumer_g *consumer);
};

// 0x49a1b4: moves the weapon to another list (null leaves it without one)
void Weapon::setEffectList(WeaponEffectList *l)
{
   if (effects)
      effects->remove(this);
   effects = l;
   if (effects)
      ((CMDConsole_g *) effects)->addConsumer((CMDConsumer_g *) this);
}

// 0x49a1e4
void WeaponEffectList::init(SimManager *m, float arg)
{
   manager = m;
   calm = arg;
   nextTime = -1.0f;
   lastTime = -1.0f;
   jitter[0] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
   jitter[1] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
   jitter[2] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
   jitter[3] = (1.0f - calm) * weaponEffectRng.getFloat(-1.0f, 1.0f);
   drift[1] = drift[2] = drift[3] = drift[0] = 0.0f;
}
