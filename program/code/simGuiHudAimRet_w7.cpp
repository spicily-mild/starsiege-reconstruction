// aimretw7 (parallel run 2026-12-05): working copy of simGuiHudAimRet.cpp for HudMtrAimReticle::drawMarkers/drawContacts/drawNavPoint/loadMode
// (retail 0x51c474-0x51f820); header aimRet_w7_p.h (own copy of simGuiHudAimRet.h: drawMarkers takes (sfc, cam, Point2I *at, Point3F *world)).
// FILE BOUNDS (evidence): one 1999 file 0x51aed8-0x51fab4 (ctor 0x51aed8 .. element ctor 0x51f95c, Responder thunks, inline block ending
// 0x51fab3; next file HudMtrWeapDisplay 0x51fab4); the brief's range 0x51c474-0x51f820 lies inside it. Swapped inside: 0x51b068/0x51b818
// (p1/p2), 0x51f0e0 (p3), 0x51f820 (twin), 0x51f84c (p5). No function of this working copy is exact yet: see recon/notes/reports/aimretw7_2026-12-05.md.
// Reconstruction (retail 1.000, Starsiege-only; the HudMtrAimReticle file, 0x51aed8-0x51fab4; work draft with the evidence). Names are GUESSES
// (confidence 0.2-0.3), see include/simGuiHudAimRet.h. Class run `aimret` of 2026-11-25.
// Bounds (evidence): the file starts with the HudMtrAimReticle constructor 0x51aed8 (vtable 0x6de51c, RTTI 836 B; previous file HudMtrShields ends
//  0x51aed8) and ends with the element constructor of the mode records 0x51f95c (20 B, a NEW function start: the `__vector_new_` call of the
// constructor passes it), nine Responder thunks 0x51f970-0x51f9b8 and the 244-byte block of inline functions 0x51f9c0-0x51fab3 (the same bytes
// as the blocks 0x51925c / 0x51addc of the neighbouring files); HudMtrWeapDisplay (0x51fab4) is the next file.
// Data: no statics of its own (the BSS byte 0x72b404 `aimReset` is the only global), the literals "%.0fm" "$Gui::DebugAI" "nav point" "%s (%i m)",
// the RTTI/vtable. The reticle's constants are doubles/floats in the code segment after the function that uses them.
#include <g_surfac.h>
#include <g_font.h>
#include "aimRet_w7_p.h"
#include "simTagDictionary.h"
#include "inspect.h"
#include "simResource.h"
#include "console.h"
#include "hudManager_p.h"
#include <math.h>
#include "m_trig.h"
#include <string.h>
#include <stdio.h>

// stand-in declaration of retail 0x4885a8 (esNavMarker.cpp, swapped): only the name matters for the link (GUESS 0.2)
class ESNavMarker { public: void sub_4885a8(bool on); };

namespace SimGui
{

// @@BSS-BEGIN
bool aimReset = false;                // retail 0x72b404 (BSS)
// @@BSS-END

// retail 0x51f0e0 compares through references (lea of two stack slots): a const T& minimum (GUESS 0.2: the 1999 headers' min template)
template <class T> inline const T &aimMin(const T &a, const T &b) { return b < a ? b : a; }
// retail 0x51d428: the larger of two values through references (a < b ? b : a)
template <class T> inline const T &aimMax(const T &a, const T &b) { return a < b ? b : a; }

// STAND-INS (GUESS 0.2) for members of retail classes that the recon headers keep as padding or unnamed. Requests in the report.
// retail 0x4690b8 returns the vehicle'"'"'s ESNavMarker (esNavMarker_p.h, a private header that clashes with vehicle_p.h): a stand-in with what the reticle reads
// (GUESS 0.2). ESNavMarker::sub_4885a8 is the real retail name (0x4885a8, esNavMarker.cpp); the class here only declares the call.
struct AimNavMarker { char pad0[0xbc]; Point3F pos; char padc8[0x1f0 - 0xc8]; const char *name; };
struct AimPing { char pad0[0x10]; int val10; };                   // the object +0x6c of the server manager (id 0x800), +0x10 a time in ms
struct AimServer { char pad0[0x6c]; AimPing *ping; char pad70[0x9bc - 0x70]; int base9bc; };   // id 0x800 object: +0x6c, +0x9bc
struct AimWeaponAim : public Weapon
{
   bool noProjectileFlag();                                                       // 0x497d80 (Weapon.h)
   bool aimPoint(Vehicle *v, Obj604 *t, int mode, float time, Point3F *out);   // 0x499204 (2312 B; vehicle_p.h has sub_499204 with another argument list: GUESS)
};
struct AimProjectile : public ProjectileData { float minRange; };   // +0x70 (ProjectileData of vehicle_p.h ends at +0x70)
struct AimContact : public Obj604 { Box3F getBox() { return boundingBox; } };   // retail +0x70/+0x7c: SimContainer::boundingBox is protected
struct AimTMat { int flags; Point3F row0, row1, row2, p; };   // TMat3F as retail lays it out (flags, three rows, translation): the camera's row 1 is the forward vector (GUESS 0.2)
struct AimVehFlag { char pad0[0x9b9]; char flag9b9; };   // Vehicle +0x9b9: the byte after unk9b8 (request: name it in vehicle_p.h)
struct AimVehicle : public Vehicle { char getFlag9b9(); int aimActive() { return obj0af8.sub_40df6c() && reinterpret_cast<AimVehFlag *>(this)->flag9b9; } };      // +0x9b9 of the vehicle (a byte after unk9b8)

// 0x51aed8
HudMtrAimReticle::HudMtrAimReticle()
{
   resourceSets[0].tag0 = 0x24a46;
   mode[0].tagB = 0x29816;
   mode[0].tagA = 0x29815;
   mode[0].lead.set(-11, -13);
   mode[0].c18 = 7;
   mode[0].c1c = 0xb;
   mode[0].c20 = 2;
   mode[0].c24.set(0xf, -19);
   mode[0].c2c = 1;
   mode[0].boxMin = 5;
   mode[0].c34 = 4;
   mode[0].c38 = 10;
   mode[0].c3c = 2;
   mode[0].c40 = 0;
   mode[0].c44 = 0xf;
   resourceSets[1].tag0 = 0x24a47;
   mode[1].tagB = 0x29814;
   mode[1].tagA = 0x29813;
   mode[1].lead.set(-23, -26);
   mode[1].c18 = 0xf;
   mode[1].c1c = 0x18;
   mode[1].c20 = 3;
   mode[1].c24.set(0x12, -32);
   mode[1].c2c = 2;
   mode[1].boxMin = 10;
   mode[1].c34 = 8;
   mode[1].c38 = 0x14;
   mode[1].c3c = 2;
   mode[1].c40 = 0;
   mode[1].c44 = 0x1e;
   lastTarget = 0;
}

// 0x51b068 (slot 65; GUESS 0.2: sizes the control like the HUD manager's: the manager's extent less one)
void HudMtrAimReticle::hudSlot65(int a)
{
   HudMtrCtrl::hudSlot65(a);
   Control *c = dynamic_cast<Control *>(manager->findObject(0x28b));
   Point2I e = c->extent;
   position.set(0, 0);
   extent.set(e.x - 1, e.y - 1);
}

// 0x51b0e0 (slot 30)
void HudMtrAimReticle::onRender(GFXSurface *sfc, Point2I offset, const Box2I &updateRect)
{
   if (hudSlot77())
   {
      if (mtrInt204 == 2)
         setVisible(false);
      mtrInt204 = 0;
      return;
   }
   if (!mtrFlag1e8 || !target || !extent.x || !extent.y)
      return;
   HudManager *hm = dynamic_cast<HudManager *>(manager->findObject(0x28b));
   if (!hm)
      return;
   AimTSView *ts = reinterpret_cast<AimTSView *>(hm);
   TS::Camera *cam = ts->camera;
   TMat3F ident(true);
   cam->lock();
   cam->pushTransform(ident);
   Point2I c;
   centre(&c);
   sfc->setZTest(0);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   sfc->setHazeSource(GFX_HAZE_NONE);
   sfc->setShadeSource(GFX_SHADE_NONE);
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setTransparency(0);
   sfc->setConstantAlpha(0.7f);
   AimQuery495 q;
   bool locked = false;
   Point2I lead;
   c.x += offset.x;
   c.y += offset.y;
   lead.x += offset.x;
   lead.y += offset.y;
   Obj604 *t = vehicle()->unk604;
   if (t)
   {
      bool have = false;
      if (t != lastTarget)
      {
         aimReset = true;
         lastTarget = t;
      }
      Point3F pos, world;
      BitSet32 type = t->getType();
      if (type & 0x200)
      {
         have = true;
         Point3F p;
         reinterpret_cast<Vehicle *>(t)->getMountPosition(2, &p);
         pos = t->getTransform().p;
         m_mul(p, t->getTransform(), &world);
      }
      else if (t->processQuery(&q))
      {
         have = true;
         pos = q.tmat.p;
         m_mul(q.pointAt50, q.tmat, &world);
      }
      if (have)
      {
         locked = drawLead(sfc, cam, ts->pointArray, &world, &pos, &lead);
         float box[4];
         TS::TransformedVertex tvx;
         if (targetBox(cam, &tvx, box))
            drawBox(sfc, cam, &tvx, box);
         drawMarkers(sfc, cam, &c, &world);
      }
   }
   Point2I bp;
   bp.x = c.x - (mode[hudMode].arrB->getBitmap(0)->width >> 1);
   bp.y = c.y - (mode[hudMode].arrB->getBitmap(0)->height >> 1);
   Vehicle *v = vehicle();
   Weapon *w = v->weapons ? v->weapons->getCurrentWeapon() : 0;
   if (w == 0 || w->data->hasCooldown == 0)
   {
      int i = (locked && abs(lead.x - c.x) <= 11 && abs(lead.y - c.y) <= 11) ? 1 : 0;
      sfc->drawBitmap2d(mode[hudMode].arrB->getBitmap(i), &bp, GFX_FLIP_NONE);
   }
   else
   {
      int i = v->sub_46f1bc() ? 2 : 0;
      sfc->drawBitmap2d(mode[hudMode].arrB->getBitmap(i), &bp, GFX_FLIP_NONE);
   }
   drawContacts(sfc, cam);
   drawNavPoint(sfc, cam, &offset);
   cam->popTransform();
   cam->unlock();
}

// 0x51b644 (GUESS 0.2: where the aim vector of the vehicle meets the view: the screen point of the reticle centre)
void HudMtrAimReticle::centre(Point2I *out)
{
   Vehicle *v = vehicle();
   Point2I dummy;
   const Point3F &ra = v->aimBlock.a;
   const Point3F &rb = v->aimVec;
   Point3F a = ra;
   Point3F b = rb;
   float t = tan(v->sub_471734());
   if (t == 0.0f)
   {
      out->set(extent.x >> 1, extent.y >> 1);
      return;
   }
   float u = tan(a.z - b.z) / t;
   out->x = (int)(-u * (extent.x >> 1));
   out->x += extent.x >> 1;
   float h = extent.y * t;
   if (h == 0.0f && extent.x == 0)
   {
      out->set(extent.x >> 1, extent.y >> 1);
      return;
   }
   float ang = m_atan((float)extent.x, h);
   float t2 = tan(ang);
   if (t2 == 0.0f)
   {
      out->set(extent.x >> 1, extent.y >> 1);
      return;
   }
   float w = tan(a.x - b.x) / t2;
   out->y = (int)(-w * (extent.y >> 1));
   out->y += extent.y >> 1;
}

// 0x51b818 (GUESS 0.2: is the point inside the control)
bool HudMtrAimReticle::onScreen(const Point2F *p)
{
   if (p->x < 0.0f || p->y < 0.0f || (float)extent.x <= p->x || (float)extent.y <= p->y)
      return false;
   return true;
}

// 0x51b85c (GUESS 0.2: the lead marker: where the current weapon's projectile meets the target)
bool HudMtrAimReticle::drawLead(GFXSurface *sfc, TS::Camera *cam, TS::PointArray *pa, Point3F *world, Point3F *pos, Point2I *out)
{
   Vehicle *v = vehicle();
   Weapon *w = v->weapons ? v->weapons->getCurrentWeapon() : 0;
   if (!w)
      return false;
   Point3F aim;
   if (static_cast<AimWeaponAim *>(w)->noProjectileFlag() && v->obj0af8.sub_40df28())
   {
      float t = 0;
      AimServer *srv = reinterpret_cast<AimServer *>(manager->findObject(0x800));
      if (srv && srv->ping)
         t = (float)((unsigned)(srv->base9bc + srv->ping->val10) / 2000);
      if (!static_cast<AimWeaponAim *>(w)->aimPoint(v, v->unk604, 2, t, &aim))
         return false;
   }
   else
   {
      aim = *world;
      aimReset = true;
   }
   Point3F d;
   d.x = aim.x - pos->x;
   d.y = aim.y - pos->y;
   d.z = aim.z - pos->z;
   Point3F dv = d;
   if (aimReset)
   {
      lead = dv;
      aimReset = false;
   }
   else
   {
      lead.x = 0.25f * dv.x + 0.75f * lead.x;
      lead.y = 0.25f * dv.y + 0.75f * lead.y;
      lead.z = 0.25f * dv.z + 0.75f * lead.z;
   }
   Point3F pt;
   pt.x = dv.x + pos->x;
   pt.y = dv.y + pos->y;
   pt.z = dv.z + pos->z;
   aim = pt;
   Point3F rel;
   rel.x = pos->x - v->getTransform().p.x;
   rel.y = pos->y - v->getTransform().p.y;
   rel.z = pos->z - v->getTransform().p.z;
   float dist = rel.len();
   float maxR = w->projData->range;
   float minR = static_cast<AimProjectile *>(w->projData)->minRange;
   bool inRange = !(dist > maxR || dist < minR);
   int i1 = pa->addPoint(*world);
   int i2 = pa->addPoint(pt);
   pa->drawLine(i1, i2, inRange ? 0xf6 : 0xf5);
   bool ret = false;
   TS::TransformedVertex tv;
   cam->transformProject(pt, &tv);
   if (tv.fStatus & TS::TransformedVertex::Projected)
   {
      out->x = (int)tv.fPoint.x;
      out->y = (int)tv.fPoint.y;
      ret = true;
      Point2I at;
      at.x = out->x + mode[hudMode].lead.x;
      at.y = out->y + mode[hudMode].lead.y;
      sfc->drawBitmap2d(mode[hudMode].arrA->getBitmap(inRange ? 1 : 0), &at, GFX_FLIP_NONE);
      float k = 1.9808277f / (maxR - minR);
      float ang = (dist - minR) * k;
      if (ang > 3.14159265358979)
         ang = 3.1415927f;
      float lo = 0.0 - (3.14159265358979 - 1.9808277);
      if (ang < lo)
         ang = lo;
      float cs = cos(ang);
      float sn = sin(ang);
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      int r = mode[hudMode].c18;
      int xa = mode[hudMode].c20;
      int xb = mode[hudMode].c1c;
      int ya = -xb;
      int xc = xa;
      int yc = xb;
      Point3F v0, v1, v2;
      v0.set((float)out->x + (float)r * cs + sn * 0.0f + 1.0f, (float)out->y + (float)r * sn + -cs * 0.0f, 1.0f);
      v1.set((float)out->x + (float)xa * cs + (float)ya * sn + 1.0f, (float)out->y + (float)xa * sn + (float)ya * -cs, 1.0f);
      v2.set((float)out->x + (float)xc * cs + (float)yc * sn + 1.0f, (float)out->y + (float)xc * sn + (float)yc * -cs, 1.0f);
      Point2F f0, f1, f2;
      f0.set(v0.x, v0.y);
      f1.set(v1.x, v1.y);
      f2.set(v2.x, v2.y);
      if (onScreen(&f0) && onScreen(&f1) && onScreen(&f2))
      {
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setFillColor(0xf8);
         sfc->addVertex(&v0);
         sfc->addVertex(&v2);
         sfc->addVertex(&v1);
         sfc->emitPoly();
      }
      sfc->setAlphaSource(GFX_ALPHA_NONE);
      char buf[100];
      sprintf(buf, "%.0fm", dist);
      Point2I tp;
      tp.x = out->x - resourceSets[hudMode].res0->getStrWidth(buf);
      tp.y = out->y;
      tp.x += mode[hudMode].c24.x;
      tp.y += mode[hudMode].c24.y;
      sfc->drawText_p(resourceSets[hudMode].res0, &tp, buf);
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
   }
   return ret;
}

// 0x51c474 (GUESS 0.2: an arrow at the control's centre pointing toward the world point when it is outside the view)
void HudMtrAimReticle::drawMarkers(GFXSurface *sfc, TS::Camera *cam, Point2I *at, Point3F *world)
{
   int x, y;
   TS::TransformedVertex tv;
   cam->transformProject(*world, &tv);
   if (tv.fStatus & TS::TransformedVertex::Projected)
      return;
   const TMat3F &toc = cam->getTOC();
   m_mul(*world, cam->getTOS(), reinterpret_cast<Point3F *>(&tv.fTransformedPoint));
   tv.fTransformedPoint.w = (world->z * toc.m[2][1] + world->y * toc.m[1][1] + world->x * toc.m[0][1] + toc.p.y) / cam->getNearDist();
   cam->project(&tv);
   x = (int)tv.fPoint.x;
   y = (int)tv.fPoint.y;
   x -= at->x;
   y -= at->y;
   if (tv.fTransformedPoint.z < 0.0f)
   {
      x = -x;
      y = -y;
      Point3F fwd;
   cam->getTCW().getRow(1, &fwd);       // RMat3F::getRow (m_mat3.h inline): the camera's row 1 (forward)
      Point3F dir = *world;
      dir.x = dir.x - cam->getTCW().p.x;
      dir.y = dir.y - cam->getTCW().p.y;
      dir.z = dir.z - cam->getTCW().p.z;
      dir.normalize();
      float d = m_dot(fwd, dir);
      d = d * 2.0f + 1.0f;
      y = (int)(y * d);
   }
   int radius = (int)(mode[hudMode].arrB->getBitmap(0)->width / 1.5);
   if (x == 0 && y == 0)
      y = 1;
   float fx = (float)x;
   float fy = (float)y;
   float ang = atan2(fy, fx) + 1.5707963267949;
   double a0 = ang;
   double sn, cs;
   m_AngleD_sincos(a0, &sn, &cs);
   int x0 = (int)(radius * cs);
   int y0 = (int)(radius * sn);
   double a1 = ang + 0.075;
   m_AngleD_sincos(a1, &sn, &cs);
   int x1 = (int)(radius * cs);
   int y1 = (int)(radius * sn);
   double a2 = ang - 0.075;
   m_AngleD_sincos(a2, &sn, &cs);
   int x2 = (int)(radius * cs);
   int y2 = (int)(radius * sn);
   x0 += at->x;
   y0 += at->y;
   x1 += at->x;
   y1 += at->y;
   x2 += at->x;
   y2 += at->y;
   Point3F v0, v1, v2;
   v0.set((float)x0, (float)y0, 1.0f);
   v1.set((float)x1, (float)y1, 1.0f);
   v2.set((float)x2, (float)y2, 1.0f);
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setFillColor(0xf8);
   sfc->addVertex(&v0);
   sfc->addVertex(&v1);
   sfc->addVertex(&v2);
   sfc->emitPoly();
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setConstantAlpha(0.7f);
}

// 0x51ca50 (GUESS 0.2: the sensor contacts: a coloured marker (and the name) over every contact that is near enough and on screen; with
// the console variable $Gui::DebugAI set every contact gets its name)
void HudMtrAimReticle::drawContacts(GFXSurface *sfc, TS::Camera *cam)
{
   Vector<Sensor::Blip> &contacts = reinterpret_cast<Vehicle *>(target)->sensor.contacts;    // retail 0x51ca5c: the list's address is taken first (v + 0xa88)
   Vehicle *v = reinterpret_cast<Vehicle *>(target);
   if (!static_cast<AimVehicle *>(v)->aimActive())     // retail materialises the && as a bool (0x51ca98..0x51caa1): an inline function
      return;
   // retail 0x51caa9 `mov byte [esp+8],3`: a byte of two flag bits that is tested at 0x51ce5f, 0x51cf10, 0x51cf52, 0x51cf6b, 0x51d377,
   // 0x51d386 (never cleared: the compiler keeps the tests). Bit 0 guards the name, bit 1 the marker and the text offsets. Reconstruction
   // (GUESS 0.2): a local bit-field aggregate; what the developers meant is unknown (two HUD options folded to constants?).
   unsigned char fl = 3;
   Point3F self = cam->getTCW().p;
   Point3F fwd;
   cam->getTCW().getRow(1, &fwd);       // RMat3F::getRow (m_mat3.h inline): the camera's row 1 (forward)   // retail 0x51cad3..0x51cb0b copies the camera's +0x80 row too (never read)     // (retail: the world position of the camera, +0x98..)
   Resource<GFXFont> &font = resourceSets[hudMode].res0;
   int size = font->getHeight();       // retail 0x51cb29: two fields of the font record (+0x24 * +0x3c) >> 16, inline (GFXFont::getHeight as the recon header has it)
   if (size % 2 == 1)
      size++;
   int lineH = font->getHeight() * 2;
   SimObject *pm = manager->findObject(0x273);
   if (!dynamic_cast<SimObject *>(pm))
      return;
   Point3F vp = v->getTransform().p;
   for (int i = 0; i < contacts.size(); i++)
   {
      Sensor::Blip *b = &contacts[i];
      SimMovement *o = static_cast<SimMovement *>(manager->findObject(b->id));
      if (!o || !(reinterpret_cast<Obj604 *>(o)->getType() & 0x200))
         continue;
      Box3F bx = static_cast<AimContact *>(reinterpret_cast<Obj604 *>(o))->getBox();       // retail +0x70 (min) and +0x7c (max): the world box of the contact (SimContainer::boundingBox)
      Point3F centre;
      centre.x = (bx.fMax.x + bx.fMin.x) * 0.5f;
      centre.y = (bx.fMax.y + bx.fMin.y) * 0.5f;
      centre.z = bx.fMax.z;
      Point3F d;
      d.x = centre.x - self.x;
      d.y = centre.y - self.y;
      d.z = centre.z - self.z;
      if (!(m_dot(d, d) > 0.0f))
         continue;
      TS::TransformedVertex tv;
      cam->transformProject(centre, &tv);
      if (!(tv.fStatus & TS::TransformedVertex::Projected))
         continue;
      int px = (int)tv.fPoint.x;
      int py = (int)tv.fPoint.y;
      int tx = px;
      if ((fl & 2))
         tx -= size >> 2;
      const char *nm = 0;
      Point3F dd;
      if (Console->getBoolVariable("$Gui::DebugAI", false) || (dd.x = vp.x - reinterpret_cast<Obj604 *>(o)->getTransform().p.x, dd.y = vp.y - reinterpret_cast<Obj604 *>(o)->getTransform().p.y, dd.z = vp.z - reinterpret_cast<Obj604 *>(o)->getTransform().p.z, dd.lenf() <= 250 && (fl & 1)))
      {
         nm = reinterpret_cast<const char *>(reinterpret_cast<Vehicle *>(o)->sub_46fca4(v->unk428));
         tx -= font->getStrWidth(nm) >> 1;
         if ((fl & 2))
            tx -= lineH >> 1;
      }
      else
         nm = 0;
      int col;
      switch (b->team)
      {
         case 0: col = 0xf9; break;
         case 1: col = 0xf0; break;
         case 2: col = 0xf1; break;
         case 4: col = 0xf2; break;
         case 8: col = 0xf3; break;
      }
      int half = size >> 1;
      if (!(b->type & 4))
      {
         Point3F p0, p1, p2;
         p0.set((float)tx, (float)py, 1.0f);
         p1.set((float)(tx + size), (float)py, 1.0f);
         p2.set((float)(half + tx), (float)(py + size), 1.0f);
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setFillColor(col);
         sfc->addVertex(&p0);
         sfc->addVertex(&p1);
         sfc->addVertex(&p2);
         sfc->emitPoly();
      }
      else
      {
         int cx = tx + half;
         int cy = half + py;
         Point3F p0, p1, p2;
         p0.set((float)(cx - size), (float)(cy - size), 1.0f);
         p1.set((float)(cx + size), (float)(cy - size), 1.0f);
         p2.set((float)cx, (float)(cy + size), 1.0f);
         sfc->setFillMode(GFX_FILL_CONSTANT);
         sfc->setFillColor(col);
         sfc->addVertex(&p0);
         sfc->addVertex(&p1);
         sfc->addVertex(&p2);
         sfc->emitPoly();
         sfc->setAlphaSource(GFX_ALPHA_NONE);
         drawPulse(sfc, b, hudMode, cy, cx, (float)(size / 2), manager->getCurrentTime());
         sfc->setAlphaSource(GFX_ALPHA_NONE);
      }
      tx = tx + size;
      if (nm)
      {
         tx = tx + lineH;
         Point2I tp(tx, py);
         sfc->drawText_p(font, &tp, nm);
      }
   }
}

// 0x51d428 (GUESS 0.2: the arrow to the vehicle's navigation point: the marker's name (or "nav point") with the distance, "%s (%i m)", at the
// screen edge when the point is outside the view). Written from the retail 1.000 decompile and asm (second pass, aimret2); the camera math
// (the view edge direction, the rotation about the vehicle's up vector) is a literal transcription: the intent is a point on the view's edge
// in the direction of the marker.
void HudMtrAimReticle::drawNavPoint(GFXSurface *sfc, TS::Camera *cam, Point2I *offset)
{
   AimNavMarker *nm = reinterpret_cast<AimNavMarker *>(vehicle()->sub_4690b8());
   if (!nm)
      return;
   int c34 = mode[hudMode].c34;
   int c38 = mode[hudMode].c38;
   int c3c = mode[hudMode].c3c;
   float c40 = mode[hudMode].c40;
   int c44 = mode[hudMode].c44;
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   sfc->setFillColor(0xf5);
   bool arrow = true;                       // retail local_31: false when the marker has to be pinned to a side
   Point3F pt(nm->pos.x, nm->pos.y, c40 + nm->pos.z);
   Point3F eye = cam->getTCW().p;
   Point3F d;
   d.x = pt.x - eye.x;
   d.y = pt.y - eye.y;
   d.z = pt.z - eye.z;
   int dist = (int)d.lenf();
   float lim = 0.75f * cam->getFarDist();
   if (lim < (float)dist)
   {
      float k = lim / (float)dist;
      d.x = k * d.x;
      d.y = k * d.y;
      d.z = k * d.z;
      pt.x = d.x + eye.x;
      pt.y = d.y + eye.y;
      pt.z = d.z + eye.z;
   }
   TS::TransformedVertex tv;
   cam->transformProject(pt, &tv);
   if (!(tv.fStatus & TS::TransformedVertex::Projected))
   {
      arrow = false;
      const TMat3F &tcw = cam->getTCW();
      Point3F right = *reinterpret_cast<const Point3F *>(&tcw.m[0][0]);
      Point3F up = *reinterpret_cast<const Point3F *>(&tcw.m[2][0]);
      Point3F fwd = *reinterpret_cast<const Point3F *>(&tcw.m[1][0]);
      const RectF vp = cam->getWorldViewport();
      const TMat3F &vt = vehicle()->getTransform();
      Point3F vup = *reinterpret_cast<const Point3F *>(&vt.m[2][0]);     // the vehicle's up vector (+0xb0)
      float side = m_dot(right, d);
      float nearD = cam->getNearDist();
      float half = (vp.upperL.x - vp.lowerR.x) * 0.495f;
      Point3F edge;
      edge.x = nearD * fwd.x;
      edge.y = nearD * fwd.y;
      edge.z = nearD * fwd.z;
      Point3F lateral;
      lateral.x = half * right.x;
      lateral.y = half * right.y;
      lateral.z = half * right.z;
      if (side <= 0.0f)
      {
         edge.x = edge.x + lateral.x;
         edge.y = edge.y + lateral.y;
         edge.z = edge.z + lateral.z;
      }
      else
      {
         edge.x = edge.x - lateral.x;
         edge.y = edge.y - lateral.y;
         edge.z = edge.z - lateral.z;
      }
      float inv = 1.0f / edge.len();
      edge.x = inv * edge.x;
      edge.y = inv * edge.y;
      edge.z = inv * edge.z;
      Point3F e2 = edge;
      float k2 = -m_dot(e2, vup);
      e2.x = e2.x + k2 * vup.x;
      e2.y = e2.y + k2 * vup.y;
      e2.z = e2.z + k2 * vup.z;
      inv = 1.0f / e2.len();
      e2.x = inv * e2.x;
      e2.y = inv * e2.y;
      e2.z = inv * e2.z;
      Point3F d2 = d;
      float k3 = -m_dot(d2, vup);
      d2.x = d2.x + k3 * vup.x;
      d2.y = d2.y + k3 * vup.y;
      d2.z = d2.z + k3 * vup.z;
      inv = 1.0f / d2.len();
      d2.x = inv * d2.x;
      d2.y = inv * d2.y;
      d2.z = inv * d2.z;
      float cosA = m_dot(e2, d2);
      if (cosA > 1.0f)
         cosA = 1.0f;
      else if (cosA < -1.0f)
         cosA = -1.0f;
      float ang = acos(cosA);
      if (side < 0.0f)
         ang = -ang;
      AngAxisF aa(vup, ang);
      RMat3F rm;
      aa.makeMatrix(&rm);
      Point3F r1, r2;
      m_mul(edge, rm, &r1);
      float a = m_dot(r1, d);
      m_mul(up, rm, &r2);
      float b = m_dot(r2, d);
      Point3F q;
      q.x = a * edge.x + b * up.x + eye.x;
      q.y = a * edge.y + b * up.y + eye.y;
      q.z = a * edge.z + b * up.z + eye.z;
      cam->transformProject(q, &tv);
      if (!(tv.fStatus & TS::TransformedVertex::Projected))
      {
         sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
         sfc->setConstantAlpha(0.7f);
         return;
      }
   }
   int px = (int)tv.fPoint.x;
   int py = (int)tv.fPoint.y;
   int sx = px;                             // retail local_28 (the x the marker is drawn at)
   int sy = py;                             // local_2c
   int top = py - c38;                      // local_24
   char text[1024];
   const char *label = nm->name;
   if (!label || !*label)
      label = "nav point";
   sprintf(text, "%s (%i m)", label, dist);
   Resource<GFXFont> &font = resourceSets[hudMode].res0;
   int prod = font->getHeight() * mode[hudMode].c18;      // retail: two fields of the font record multiplied (as drawContacts)
   int size = prod >> 16;
   int hw = text ? (font->getStrWidth(text) >> 1) : 0;
   int w = hw + c34;
   int margin = aimMax(w, c44) + 4;
   int half = prod >> 17;
   int bottom = c38 + size + half;          // retail local_12c (unused)
   (void)bottom;
   Point2I tl = *offset;
   Point2I br;
   br.x = tl.x + extent.x;
   br.y = tl.y + extent.y;
   if (sy < half + tl.y)
   {
      sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
      sfc->setConstantAlpha(0.7f);
      return;
   }
   if (sx < tl.x + margin)
   {
      sx = margin + tl.x;
      arrow = false;
   }
   else if (br.x - margin < sx)
   {
      sx = br.x - margin;
      arrow = false;
   }
   bool showText = !(top < tl.y);
   if (top < tl.y)
      top = tl.y;
   if (br.y - 1 < sy)
      sy = br.y - 1;
   Point3F v0, v1, v2, v3;
   if (!arrow)
   {
      float ax, ay, by;
      if (sx < br.x >> 1)
      {
         ax = (float)(sx - hw - 3);
         ay = (float)(top - size);
         by = (float)(top - half);
         v2.x = ax - (float)c34;
         v2.y = (ay + by) * 0.5f;
         v1.y = by;
      }
      else
      {
         ax = (float)(sx + hw + 3);
         ay = (float)(top - half);
         by = (float)(top - size);
         v2.x = (float)c34 + ax;
         v2.y = (ay + by) * 0.5f;
         v1.y = by;
      }
      v0.x = ax;
      v0.y = ay;
      v0.z = 1.0f;
      v1.x = ax;
      v1.z = 1.0f;
      v2.z = 1.0f;
      sfc->addVertex(&v0);
      sfc->addVertex(&v1);
      sfc->addVertex(&v2);
      sfc->emitPoly();
   }
   else
   {
      int hb = c3c >> 1;
      v0.x = (float)(sx - hb);
      v0.y = (float)top;
      v0.z = 1.0f;
      v1.x = (float)c3c + v0.x;
      v1.y = v0.y;
      v1.z = 1.0f;
      v2.x = (float)(hb + px);
      v2.y = (float)sy;
      v2.z = 1.0f;
      v3.x = v2.x - (float)c3c;
      v3.y = v2.y;
      v3.z = 1.0f;
      v0.y = v0.y;
      sfc->addVertex(&v0);
      sfc->addVertex(&v1);
      sfc->addVertex(&v2);
      sfc->emitPoly();
      sfc->addVertex(&v2);
      sfc->addVertex(&v3);
      sfc->addVertex(&v0);
      sfc->emitPoly();
      v0.y = v2.y;
      v1.y = v3.y;
      v0.x = v0.x - 1.0f;
      v1.x = 1.0f + v1.x;
      v2.x = 1.0f + v2.x;
      v2.y = 2.0f + v2.y;
      v3.x = v3.x - 1.0f;
      v3.y = 2.0f + v3.y;
      sfc->addVertex(&v0);
      sfc->addVertex(&v1);
      sfc->addVertex(&v2);
      sfc->emitPoly();
      sfc->addVertex(&v2);
      sfc->addVertex(&v3);
      sfc->addVertex(&v0);
      sfc->emitPoly();
   }
   sfc->setAlphaSource(GFX_ALPHA_NONE);
   if (showText)
   {
      Point2I tp;
      tp.x = sx - hw;
      tp.y = top - (size + half);
      sfc->drawText_p(font, &tp, text);
   }
   reinterpret_cast<ESNavMarker *>(nm)->sub_4885a8(dist < 125);
   sfc->setAlphaSource(GFX_ALPHA_CONSTANT);
   sfc->setConstantAlpha(0.7f);
}

// 0x51e8b0 (GUESS 0.2: asks the target for its shape box (query 0x494), projects the box' eight corners and returns in box[0..3] the extents
// in pixels (left, top, right, bottom) around the projected centre `vtx`; also stores the team mask of the answer in `side`)
bool HudMtrAimReticle::targetBox(TS::Camera *cam, TS::TransformedVertex *vtx, float *box)
{
   Obj604 *t = vehicle()->unk604;
   float ex, ey, ez;
   float tenv;
   float minY, minX, maxY, maxX;
   float limY, limX;
   AimQuery494 q;
   TMat3F m;
   Point3F ax, ay, az;
   float bx[6];
   Point3F c;
   Point3F ctr;
   if (!t->processQuery(&q))
      return false;
   side = q.d08;
   if (!q.box)
      return false;
   m_mul(t->getTransform(), cam->getTWC(), &m);
   ax.set(m.m[0][0], m.m[0][1], m.m[0][2]);
   ay.set(m.m[1][0], m.m[1][1], m.m[1][2]);
   az.set(m.m[2][0], m.m[2][1], m.m[2][2]);
   AimBox *ab = q.box;
   bx[0] = ab->min[0]; bx[1] = ab->min[1]; bx[2] = ab->min[2];
   bx[3] = ab->min[3]; bx[4] = ab->min[4]; bx[5] = ab->min[5];
   c.x = (bx[3] + bx[0]) * 0.5f;
   c.y = (bx[4] + bx[1]) * 0.5f;
   c.z = (bx[5] + bx[2]) * 0.5f;
   m_mul(c, m, &ctr);
   if (ctr.y < 0.001f)
      return false;
   ex = bx[3] - bx[0];
   ax.x *= ex; ax.y *= ex; ax.z *= ex;
   ey = bx[4] - bx[1];
   ay.x *= ey; ay.y *= ey; ay.z *= ey;
   ez = bx[5] - bx[2];
   az.x *= ez; az.y *= ez; az.z *= ez;
   tenv = 10.0f;
   Point2F pts[8];
   float cx = ctr.x + 0.5f * (az.x + ay.x + ax.x);
   float cy = ctr.y + 0.5f * (az.y + ay.y + ax.y);
   float cz = ctr.z + 0.5f * (az.z + ay.z + ax.z);
   pts[0].x = (cx * tenv) / cy;
   pts[0].y = (cz * tenv) / cy;
   cx -= az.x; cy -= az.y; cz -= az.z;
   pts[1].x = (cx * tenv) / cy;
   pts[1].y = (cz * tenv) / cy;
   cx -= ax.x; cy -= ax.y; cz -= ax.z;
   pts[2].x = (cx * tenv) / cy;
   pts[2].y = (cz * tenv) / cy;
   cx += az.x; cy += az.y; cz += az.z;
   pts[3].x = (cx * tenv) / cy;
   pts[3].y = (cz * tenv) / cy;
   cx -= ay.x; cy -= ay.y; cz -= ay.z;
   pts[4].x = (cx * tenv) / cy;
   pts[4].y = (cz * tenv) / cy;
   cx -= az.x; cy -= az.y; cz -= az.z;
   pts[5].x = (cx * tenv) / cy;
   pts[5].y = (cz * tenv) / cy;
   cx += ax.x; cy += ax.y; cz += ax.z;
   pts[6].x = (cx * tenv) / cy;
   pts[6].y = (cz * tenv) / cy;
   pts[7].x = ((az.x + cx) * tenv) / (az.y + cy);
   pts[7].y = ((az.z + cz) * tenv) / (az.y + cy);
   maxX = pts[0].x; maxY = pts[0].y; minX = pts[0].x; minY = pts[0].y;
   for (int i = 1; i < 8; i++)
   {
      if (pts[i].x < minX) minX = pts[i].x;
      if (pts[i].y < minY) minY = pts[i].y;
      if (maxX < pts[i].x) maxX = pts[i].x;
      if (maxY < pts[i].y) maxY = pts[i].y;
   }
   float px = (ctr.x * tenv) / ctr.y;
   float py = (ctr.z * tenv) / ctr.y;
   ctr.y = tenv;
   box[0] = cam->projectRadius(tenv, px - minX);
   box[2] = cam->projectRadius(tenv, maxX - px);
   box[1] = cam->projectRadius(tenv, py - minY);
   box[3] = cam->projectRadius(tenv, maxY - py);
   const RectI &vp = cam->getScreenViewport();
   limX = 0.375f * (float)(vp.lowerR.x - vp.upperL.x);
   limY = 0.375f * (float)(vp.lowerR.y - vp.upperL.y);
   if (limX < box[0]) box[0] = limX;
   if (limY < box[1]) box[1] = limY;
   if (limX < box[2]) box[2] = limX;
   if (limY < box[3]) box[3] = limY;
   ctr.x = px;
   ctr.z = py;
   m_mul(ctr, cam->getTCS(), &vtx->fPoint);
   vtx->fTransformedPoint.w = tenv / cam->getNearDist();
   cam->project(vtx);
   return true;
}

// 0x51f0e0 (GUESS 0.2: draws the target box as four corner brackets in the colour of the target's team `side`; returns whether any was drawn)
bool HudMtrAimReticle::drawBox(GFXSurface *sfc, TS::Camera *cam, TS::TransformedVertex *vtx, float *box)
{
   int col;
   switch (side)
   {
      case 1: col = 0xf0; break;
      case 2: col = 0xf1; break;
      case 4: col = 0xf2; break;
      case 8: col = 0xf3; break;
      case 0: col = 0xf9; break;
   }
   bool drew = false;
   int thick = mode[hudMode].c2c;
   int minLen = mode[hudMode].boxMin;
   int hLen = aimMin((int)(box[3] + box[1]), minLen);
   int wLen = aimMin((int)(box[2] + box[0]), minLen);
   RectI r;
   vtx->fPoint.x -= box[0];
   vtx->fPoint.y = box[3] + vtx->fPoint.y;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y - hLen));
      r.lowerR.set((int)(thick + vtx->fPoint.x), (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y - thick));
      r.lowerR.set((int)(wLen + vtx->fPoint.x), (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.y = vtx->fPoint.y - (box[1] + box[3]);
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      r.lowerR.set((int)(thick + vtx->fPoint.x), (int)(vtx->fPoint.y + hLen));
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      r.lowerR.set((int)(wLen + vtx->fPoint.x), (int)(thick + vtx->fPoint.y));
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.x = box[0] + box[2] + vtx->fPoint.x;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)(vtx->fPoint.x - thick), (int)vtx->fPoint.y);
      r.lowerR.set((int)vtx->fPoint.x, (int)(vtx->fPoint.y + hLen));
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)(vtx->fPoint.x - wLen), (int)vtx->fPoint.y);
      r.lowerR.set((int)vtx->fPoint.x, (int)(thick + vtx->fPoint.y));
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   vtx->fPoint.y = box[1] + box[3] + vtx->fPoint.y;
   if (vtx->fPoint.x > 0 && vtx->fPoint.x < cam->getScreenViewport().lowerR.x && vtx->fPoint.y > 0 && vtx->fPoint.y < cam->getScreenViewport().lowerR.y)
   {
      r.upperL.set((int)(vtx->fPoint.x - thick), (int)(vtx->fPoint.y - hLen));
      r.lowerR.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      r.upperL.set((int)(vtx->fPoint.x - wLen), (int)(vtx->fPoint.y - thick));
      r.lowerR.set((int)vtx->fPoint.x, (int)vtx->fPoint.y);
      sfc->drawRect2d_f(&r, col);
      drew = true;
   }
   return drew;
}

// 0x51f69c (GUESS 0.2: loads the two bitmap arrays of one size mode)
void HudMtrAimReticle::loadMode(int m)
{
   if (manager)
   {
      ResourceManager *rm = SimResource::get(manager);
      if (rm)
      {
         const char *name = SimTagDictionary::getString(manager, mode[m].tagA);
         mode[m].arrA = rm->load(name, true);
         for (int i = 0; i < 2; i++)
            mode[m].arrA->getBitmap(i)->attribute |= 1;
         name = SimTagDictionary::getString(manager, mode[m].tagB);
         mode[m].arrB = rm->load(name, true);
         for (int i = 0; i < 3; i++)
            mode[m].arrB->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x51f820 (slot 13)
bool HudMtrAimReticle::onAdd()
{
   if (!HudMtrCtrl::onAdd())
      return false;
   loadMode(0);
   loadMode(1);
   return true;
}

// 0x51f84c (GUESS 0.2: a pulsing triangle around a contact)
void drawPulse(GFXSurface *sfc, Sensor::Blip *b, int unused, int y, int x, float size, float time)
{
   int col = ((unsigned)b->type >> 0x1b & 3) + 0xf0;
   int k = (int)(time * 10.0f) % 6;
   if (k > 3)
      k = 6 - k;
   size = (float)k + size;
   Point3F p0, p1, p2;
   int *pu = &unused, *px = &x, *py = &y;
   p0.set((float)x - size, (float)y - size, 1.0f);
   p1.set((float)x + size, (float)y - size, 1.0f);
   p2.set((float)x, (float)y + size, 1.0f);
   sfc->setFillMode(GFX_FILL_CONSTANT);
   sfc->setFillColor(col);
   sfc->addVertex(&p0);
   sfc->addVertex(&p1);
   sfc->addVertex(&p2);
   sfc->emitPoly();
}

}; // namespace SimGui
