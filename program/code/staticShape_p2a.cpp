// Reconstruction (partial file of the StaticShape middle, Starsiege-only; retail 1.000 0x453da4-0x454200: onSimEditEvent, the render query 0x453db8 and the collision query 0x454064). Exact functions of staticShape_p2.cpp (see there; names are GUESSES, see staticShape_p.h). No literals (the float constants sit in the code).
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>
#include <g_surfac.h>

// 0x453da4 (called from processEvent for SimEditEventType): the editor switched; the byte is the event's state
bool StaticShape::onSimEditEvent(const SimEvent *ev)
{
   flag608 = ((const SimEditEvent *)ev)->state;
   resolveFns = true;
   return true;
}

// 0x453db8 (processQuery case 0x402, SimRenderQueryImageType; GUESS name sub_453db8 kept because part 1 calls it): hand out the render image
bool StaticShape::sub_453db8(SimQuery *q)
{
   if (!queryOk2)
      return false;
   if (image.shape)
   {
      ((SimRenderQueryImage *)q)->image[((SimRenderQueryImage *)q)->count++] = &image;
      image.transform = getTransform();
      SimContainer *cnt = getContainer();
      if (cnt)
         image.hazeValue = cnt->getHazeValue(*((SimRenderQueryImage *)q)->renderContext, image.transform.p);
      bool destroyed = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!destroyed && getCurrNumAnimations() > 0 && getPlayingAnimations() != 0 && (!exploding || !flag67c))
      {
         float now = manager->getCurrentTime();
         for (int i = 0; i < getCurrNumAnimations(); i++)
         {
            AnimSlot &a = anim[i];
            bool running = ((1 << i) & getPlayingAnimations()) != 0;
            if (running == true)
            {
               if (a.autoStart)
                  a.thread->AdvanceTime(now - a.startTime);
               else
                  a.thread->AdvanceTime(a.startTime - now);
               a.startTime = now;
            }
         }
      }
      shapeInst->setDetailScaleAll(ssAimTime);
      if (SimPlanet::shadows && flag670 && !IsEqual(ssShadowScale, 0.0f))
      {
         if (!image.shadowSettings.cacheProjection)
         {
            image.shadowSettings.cacheProjection = true;
            image.shadowSettings.recacheProjection = true;
         }
         image.castShadow = true;
         image.shadowDetailScale = ssShadowScale;
         image.lightDirection = SimPlanet::shadowDirection;
         image.itype = SimRenderImage::Translucent;
         if (!image.root)
            image.root = findObject(manager, 7, image.root);
         image.preRenderShadow(*((SimRenderQueryImage *)q)->renderContext, manager->getCurrentTime());
      }
      else
         image.castShadow = false;
      TS::Camera *camera = ((SimRenderQueryImage *)q)->renderContext->getCamera();
      float nd = camera->getNearDist();
      Point3F pt;
      m_mul(image.transform.p, camera->getTWC(), &pt);
      image.sortValue = (pt.y <= nd) ? 0.99f : nd / pt.y;
   }
   return true;
}

// 0x454064 (processQuery case 0x407, SimCollisionImageQueryType; GUESS name kept): hand out the collision image
bool StaticShape::sub_454064(SimQuery *q)
{
   if (!(((!queryOk2 || noCollide) && !flag608) || !collImage.shapeInst))
   {
      ((SimCollisionImageQuery *)q)->count = 1;
      ((SimCollisionImageQuery *)q)->image[0] = &collImage;
      if (((SimCollisionImageQuery *)q)->detail == 3 || collImage.shapeInst == shapeInst)
         collImage.collisionLevel = SimCollisionTS3Image::CollideFaces;
      else
         collImage.collisionLevel = SimCollisionTS3Image::CollideBBox;
      collImage.bbox = getBoundingBox();
      collImage.transform = getTransform();
      bool destroyed = (getShapeFlags() & SFIsDestroyed) != 0;
      if (!destroyed && getCurrNumAnimations() > 0 && getPlayingAnimations() != 0 && (!exploding || !flag67c))
      {
         float now = manager->getCurrentTime();
         for (int i = 0; i < getCurrNumAnimations(); i++)
         {
            AnimSlot &a = anim[i];
            bool running = ((1 << i) & getPlayingAnimations()) != 0;
            if (running == true)
            {
               if (a.autoStart)
                  a.thread->AdvanceTime(now - a.startTime);
               else
                  a.thread->AdvanceTime(a.startTime - now);
               a.startTime = now;
            }
         }
      }
      collImage.shapeInst->animateDetail(collImage.collisionDetail);
   }
   else
   {
      ((SimCollisionImageQuery *)q)->count = 0;
      ((SimCollisionImageQuery *)q)->image[0] = 0;
      return false;
   }
   return true;
}
