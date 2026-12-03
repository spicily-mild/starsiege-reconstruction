// Reconstruction (partial file q2 of projectile, Starsiege-only): retail 1.000 0x448ab0. See projectile.cpp and projectile_p.h.
// 152nd we_proj. Names are guesses (0.2): stopSound, projSoundObj.
#include "projectile_p.h"
#include "simGuiTSCtrl.h"

extern int projSoundObj;   // retail 0x6b9ccc (GUESS name 0.2; the id of the object the sound view showed, cleared here)

// 0x448ab0 (guess 0.3): ends the sound: when the view control (object 0x28b) exists, hands it the object with id projSoundObj
// (0 = clears) and forgets the id; clears b1fc. The dynamic_cast target is the TSControl type descriptor 0x40ba50 (as SimCameraEasy).
void Projectile::stopSound()
{
   SimGui::TSControl *ts = dynamic_cast<SimGui::TSControl *>(manager->findObject(0x28b));
   if (ts)
   {
      SimObject *o = manager->findObject(projSoundObj);
      if (o)
         ts->setObject(o, 0);
      projSoundObj = 0;
   }
   b1fc = false;
}
