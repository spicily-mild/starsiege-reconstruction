// Reconstruction (Starsiege-only; partial file p5 of the SimCameraEasy source, retail 1.000 0x40b26c-0x40b41c: keepAboveGround, setAims, startMode1-3; no string literals).
// The class is declared in simCameraEasy_p.h (names are GUESSES, see there); bounds and evidence of the whole file: simCameraEasy.cpp.
#include <grdBlock.h>
#include <grdFile.h>
#include "simCameraEasy_p.h"

// 0x40b26c (GUESS name 0.2): lifts the camera (tmat.p.z at +0x80) to the terrain height under it plus 2 (the constant 2.0 at 0x40b2a8)
void SimCameraEasy::keepAboveGround()
{
   float h;
   if (groundZ(&tmat.p, &h) && tmat.p.z <= h + 2.0f)
      tmat.p.z = h + 2.0f;
}

// 0x40b2ac (GUESS name 0.3): the two aim objects are kept valid by deleteNotify
void SimCameraEasy::setAims(SimObject *a, SimObject *b)
{
   if (aim.obj1)
      clearNotify(aim.obj1);
   aim.obj1 = a;
   if (aim.obj1)
      deleteNotify(aim.obj1);
   if (aim.obj2)
      clearNotify(aim.obj2);
   aim.obj2 = b;
   if (aim.obj2)
      deleteNotify(aim.obj2);
}

// 0x40b30c (GUESS name 0.3): mode 1; e8 is an angle step (the constant 0.0174533 = one degree at 0x40b368)
void SimCameraEasy::startMode1(SimObject *a, SimObject *b, float e8, int e4)
{
   unloadSae();
   if (e8 > 0.017453292f && a != 0 && b != 0)
   {
      mode = 1;
      setAims(a, b);
      aim.unke8 = e8;
      aim.unke4 = e4;
      recordStart();
   }
}

// 0x40b36c (GUESS name 0.3)
void SimCameraEasy::startMode2(SimObject *a, SimObject *b, Point3F *p)
{
   unloadSae();
   if (a != 0 && b != 0)
   {
      mode = 2;
      setAims(a, b);
      aim.pa = *p;
      recordStart();
   }
}

// 0x40b3c4 (GUESS name 0.3)
void SimCameraEasy::startMode3(SimObject *a, SimObject *b, Point3F *p)
{
   unloadSae();
   if (a != 0 && b != 0)
   {
      mode = 3;
      setAims(a, b);
      aim.pa = *p;
      recordStart();
   }
}
