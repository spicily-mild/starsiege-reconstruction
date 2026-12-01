// Reconstruction (Starsiege-only, draft: run smokepuff, 2026-12-01). Retail 1.000 0x44f340-0x44fa18 (whole file candidate). Bounds
// evidence: 0x44f340 is the first user of the vtables of SmokePuff, fxRenderImage, SimRenderImage and TS::RenderItem (the SmokePuff
// constructor); 0x44f2f4/0x44f2fc are the TaggedClass<Projectile> leftovers of projectile.cpp; the file ends with the static
// initialiser of the Random 0x71e644 (0x44f9a4) and the type descriptor block 0x44f9b4; 0x44fa18 opens the next file (helperSet_44fa18.cpp,
// then ShapeGroupRep). Names GUESSES, see smokePuff_p.h. Model: Tribes SimSmoke (simSmoke.cpp).
#include "smokePuff_p.h"
#include <SimTagDictionary.h>
#include <g_surfac.h>
#include <d_caps.h>
#include "simTimerGrp.h"
#include "simPreLoadManager.h"
#include "simExplosion.h"

static const float smokeDuration = 1.0f;
static const float minDistance = 10.0f;   // 0x6b9ed4 (GUESS 0.3: puffs closer than this to the camera are not drawn)
Random smokePuffRand;                // 0x71e644 (static initialiser 0x44f9a4: seed 0x8377 = the default)

SmokePuff::SmokePuff(const Point3F &_pos, const Point3F &_vel)
 : pos(_pos), vel(_vel)
{
   type |= 0x40000000;
   image.shape = 0;
   image.thread = 0;
   image.itype = SimRenderImage::Translucent;
   renderedYet = false;
}

SmokePuff::~SmokePuff()
{
   if (image.translucentShape)
      delete image.translucentShape;
   if (image.nonTranslucentShape)
      delete image.nonTranslucentShape;
}

void SmokePuff::tick()
{
   float dt = manager->getCurrentTime() - lastTime;
   setTimeSlice(dt);
   TMat3F mat;
   updateMovement(&mat);
   setPosition(mat, true);
   if (renderedYet)
      image.thread->AdvanceTime(dt);
   lastTime = manager->getCurrentTime();
}

void SmokePuff::buildContainerBox(const TMat3F &mat, Box3F *box)
{
   box->fMin = mat.p;
   box->fMax = mat.p;
   box->fMin -= Point3F(1.0f, 1.0f, 1.0f);
   box->fMax += Point3F(1.0f, 1.0f, 1.0f);
}

void SmokePuff::getShape(int shapeTag, TSShapeInstance **ppShape, TSShapeInstance::Thread **ppThread)
{
   ResourceManager *rm = SimResource::get(manager);
   const char *shapeName = SimTagDictionary::getString(manager, shapeTag);
   hShape = rm->load(shapeName, true);
   (*ppShape) = new TS::ShapeInstance(hShape, *rm);
   (*ppThread) = (*ppShape)->CreateThread();
   (*ppThread)->setTimeScale((*ppThread)->getSequence().fDuration / smokeDuration);
   (*ppThread)->SetPosition(0);
   (*ppShape)->animateRoot();
}

bool SmokePuff::onAdd()
{
   if (!Parent::onAdd())
      return false;
   addToSet(SimTimerSetId);
   SimContainer *root = NULL;
   root = findObject(manager, SimRootContainerId, root);
   root->addObject(this);
   startTime = manager->getCurrentTime();
   lastTime = manager->getCurrentTime();
   setMass(0.001f);
   TMat3F mat;
   EulerF euler(0, 0, 0);
   const Point3F &pr = pos;
   mat.p = pr;
   euler.makeMatrix(&mat);
   mat.flags |= TMat3F::Matrix_HasTranslation;
   setPosition(mat, true);
   setLinearVelocity(vel);
   addForce(1, Point3F(0, 0, 4.905f));
   image.setAxisSpin(smokePuffRand.getInt() * 2.3283064e-10f * 6.2831855f);
   return true;
}

bool SmokePuff::onRenderQuery(SimRenderQueryImage *q)
{
   TSRenderContext *rc = q->renderContext;
   GFXSurface *srf = rc->getSurface();
   bool translucent = (srf->getCaps() & GFX_DEVCAP_SUPPORTS_CONST_ALPHA) || SimExplosion::SoftwareTranslucency;
   if (!renderedYet || translucent != image.drawTranslucent)
   {
      if (translucent && !image.translucentShape)
         getShape(0x55c51, &image.translucentShape, &image.translucentThread);
      else if (!translucent && !image.nonTranslucentShape)
         getShape(0x55c47, &image.nonTranslucentShape, &image.nonTranslucentThread);
      image.setTranslucent(translucent);
      renderedYet = true;
   }
   image.transform.p = getLinearPosition();
   image.faceCamera(*rc, true);
   image.setSortValue(rc->getCamera());
   if (image.findCameraDistance(rc->getCamera()) < minDistance)
      return false;
   q->image[q->count++] = &image;
   return true;
}

void SmokePuff::preLoad(SimPreLoadManager *pm)
{
   pm->preLoadTSShape(SimTagDictionary::getString(0x55c47), false);
   pm->preLoadTSShape(SimTagDictionary::getString(0x55c51), false);
}

bool SmokePuff::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
      case SimTimerEventType:
      {
         float elapsed = manager->getCurrentTime() - startTime;
         if (elapsed >= smokeDuration)
            deleteObject();
         else
            tick();
         break;
      }
      default:
         return Parent::processEvent(event);
   }
   return true;
}

bool SmokePuff::processQuery(SimQuery *query)
{
   switch (query->type)
   {
      case SimRenderQueryImageType:
         return onRenderQuery(static_cast<SimRenderQueryImage *>(query));
   }
   return Parent::processQuery(query);
}
