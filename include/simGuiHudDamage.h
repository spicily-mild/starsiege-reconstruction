// Private declarations of the HudMtrDamage file (retail 1.000 0x520e40-0x523438; class run dmg1, 2026-11-25). Only simGuiHudDamage*.cpp include it.
#ifndef _SIMGUIHUDDAMAGE_H_
#define _SIMGUIHUDDAMAGE_H_

namespace TS { class SceneLighting; class Light; }

// The two file-level pointers of the damage figure's scene (retail _DATA 0x6de864 and 0x6de868, both zero at start; renderShape 0x521794 news them
// on its first call, shutdownE 0x521764 deletes the lights). Names GUESSES (0.3): sources.py hudLights showed nothing.
extern TS::SceneLighting *hudLights;    // 0x6de864
extern TS::Light *hudLight;             // 0x6de868

#endif
