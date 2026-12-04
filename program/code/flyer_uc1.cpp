// Reconstruction (partial file of the Flyer; retail 1.000 0x43f9d0). Names are GUESSES (see flyer_rc.h / flyer_uc.h).
#include "grdBlock.h"
#include "grdFile.h"
#include "code/flyer_uc.h"

// retail data of the file at 0x6b961c: three floats (1, 2, 4) then int rows of four at 0x6b9628 (GUESS 0.1: per-type scale and per-level values)
static float tabScale[3] = {1.0f, 2.0f, 4.0f};
static int   tabLevel[][4] = {{-5, -10, -25, -50}, {-10, -20, -50, -100}, {-10, -20, -50, -100}};

// 0x43f9d0 (GUESS 0.1: throttle from a level looked up by type 0x740 and a 0..3 clamp of fC90 * 0.02)
void Flyer::sub_43f9d0()
{
   sub_43f4f4();
   int n = (int)(0.02L * fC90);
   if (n < 2) n = 2;
   else if (n > 3) n = 3;
   // STAND-IN: Vehicle +0x740 sits inside Vehicle pad72a (request: a named int member)
   int type = *(int *)((char *)this + 0x740);
   sub_43f948(tabLevel[type][n] * tabScale[type]);
}
