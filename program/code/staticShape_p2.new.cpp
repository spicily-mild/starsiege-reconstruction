// Reconstruction (Starsiege-only; draft of the middle of a 1999 StaticShape source, retail 1.000 0x4527d4-0x454b74: inspectRead, inspectWrite, the edit event, the render
// and collision queries, the SSRenderImage functions and three small helpers). Part 1 (0x44ff74-0x4527d4) is staticShape_p1*.cpp; packUpdate 0x454b74 onwards is a later run.
// All names are GUESSES, see staticShape_p.h. The exact runs are swapped as partial files staticShape_p2a.cpp (0x453da4-0x454200) and staticShape_p2b.cpp (0x454240-0x454a78),
// cut out of this file by recon/program/tools_sshape2/mkpart.py.
//
// Bounds (evidence): this is the middle of the file that starts at 0x44ff74 (part 1). 0x4527d4 is vtable slot 11 (inspectRead, 2549 B), 0x4531cc slot 12 (inspectWrite, 3032 B:
// Ghidra and the brief put a false start at 0x45323e, inside it: the function is one piece to 0x453da4, a `jne 0x45323d` of its own jumps into the inline strcpy there). The Inspect
// description ids are the 1999 script ids (IDITG_*, data/extract/pick_nov13/data1_files/scripts/Itag.Strings.cs; the shadow ones pick_dec11), see the enum in staticShape_p.h.
// The Tribes inline Inspect::read/write (inspect.h) give every body: read(des, 0, "IDDTS_EXP*", tagVal) copies into a writable literal (retail 0x6ba3da...), write(des, true, "IDDTS_EXP*", tag)
// copies the literal into the stack struct. The whole tail of the file (packUpdate 0x454b74, read 0x4553b0, write 0x456aa8, ... 0x457720) is a later run.
//
// Written (retail order): inspectRead, inspectWrite, onSimEditEvent, the render query (sub_453db8) and the collision query (sub_454064), SSRenderImage::SSRenderImage, setShadowDetails
// and render, hasTargetValue, findTarget, sub_454a78. Names sub_453db8/sub_454064/sub_454a78 are kept because part 1 (swapped p1e) calls them by those names.
// Verdicts: all exact (funcdiff "identical after normalisation") except sub_454a78 (stop rule: retail keeps the team parameter in edi and a BYTE copy of it in ebx, ours keeps it in edx;
// -S 98.2%). Not swappable although exact: inspectRead/inspectWrite (their literals start at 0x6ba3da, mid-dword: the part's data run would have to start there) and the
// SSRenderImage constructor (emits the vtables, C30).
//
// Compiler notes: (1) an inline Tribes body with by-value float parameters (ColorF::set(r,g,b), Light::setIntensity(r,g,b)) leaves the three argument temporaries on the stack like
// retail; `light->setIntensity(lc)` and a ColorF temporary do not. (2) A ColorF copy written member by member (`lc.red = x.red; ...`) takes the register order of retail, `lc = x` does not.
// (3) Reading a query through a cast of the parameter (`((SimRenderQueryImage *)q)->count`) instead of a typed local keeps the parameter in its own stack slot like retail.
// (4) A member byte read through `(bool &)member` passes the byte unchanged (no setne), as retail does for the 1999 byte members.
#include "staticShape_p.h"
#include <string.h>
#include <tString.h>
#include <g_surfac.h>

// 0x4527d4 (vtable slot 11, retail name StaticShape::inspectRead): the editor's values back into the object
void StaticShape::inspectRead(Inspect *insp)
{
   char buf1[512];
   char buf2[512];
   char cls[Inspect::MAX_STRING_LEN + 1];
   bool listDef;
   insp->read(IDITG_SHORTNAME, buf1);
   sub_4573e8(buf1);
   insp->read(IDITG_LONGNAME, buf2);
   sub_457480(buf2);
   queryId = sub_419748(insp);
   insp->read(IDCOMEDIT_ITG_CLASSNAME, cls);
   delete [] (char *)className;
   className = strnew(cls);
   insp->read(IDITG_VISIBLE, (bool &)queryOk2);
   insp->read(IDITG_SENSORABLE, (bool &)queryOk1);
   insp->readDivider();
   SimTSShape::inspectRead(insp);
   m_explosionTag = 0;
   insp->readDivider();
   insp->read(IDITG_SHAPECOLLFACES, (bool &)facesAlive);
   insp->read(IDITG_HULKFROM, (bool &)hasHulk);
   insp->read(IDITG_HULKCOLLFACES, (bool &)facesDestroyed);
   insp->read(IDITG_ISSHAPETRANSPARENT, (bool &)translucent);
   insp->read(IDITG_DISABLECOLLISIONS, (bool &)noCollide);
   bool targetable;
   insp->read(IDITG_TARGETABLE, targetable);
   insp->read(IDITG_TARGETPRIORITY, (Int32 &)i744);
   insp->readDivider();
   if (hasHulk)
      setHulkName(0);
   if (targetable)
      type.set(0x10000);
   else
      type.clear(0x10000);
   insp->read(IDITG_DRAWSHADOW, (bool &)flag670);
   insp->read(IDITG_SHADOWPERIOD, f66c);
   insp->readDivider();
   insp->read(IDITG_DODEBRIS, (bool &)smokeOn);
   insp->read(IDITG_FIREDAMAGETHRESH, damageLimit);
   insp->read(IDITG_FIREDAMAGERATE, selfDamage);
   insp->read(IDITG_FIRENOANIM, (bool &)flag67c);
   insp->readDivider();
   insp->read(IDITG_EXPLODEIMPULSE, debrisId);
   insp->read(IDITG_IMPULSEOFFSET, impulseOffset);
   insp->read(IDITG_DEBRISTIMEOUT, f720);
   insp->read(IDITG_DEBRISFALLTHRU, f724);
   insp->read(IDITG_DEBRIS_EXP_PROB, f728);
   insp->read(IDITG_DEBRIS_ELASTIC, f72c);
   insp->read(IDITG_DEBRIS_SINK, f730);
   insp->readDivider();
   insp->read(IDITG_BLAST, selfDestructDelay);
   insp->read(IDITG_SSP_EXPLOSIONTAG, &listDef, "IDDTS_EXP*", (Int32 &)effectId[0]);
   insp->read(IDITG_EXPOFFSET, effectOffset[0]);
   insp->read(IDITG_EXPTIME, effectTime[0]);
   insp->read(IDITG_SSP_EXPLOSIONTAG, &listDef, "IDDTS_EXP*", (Int32 &)effectId[1]);
   insp->read(IDITG_EXPOFFSET, effectOffset[1]);
   insp->read(IDITG_EXPTIME, effectTime[1]);
   insp->read(IDITG_SSP_EXPLOSIONTAG, &listDef, "IDDTS_EXP*", (Int32 &)effectId[2]);
   insp->read(IDITG_EXPOFFSET, effectOffset[2]);
   insp->read(IDITG_EXPTIME, effectTime[2]);
   insp->readDivider();
   insp->read(IDITG_FIRETAG, &listDef, "IDDTS_FLAME*", (Int32 &)explId[0]);
   insp->read(IDITG_FIREOFFSET, explPos[0]);
   insp->read(IDITG_FIREDURATION, (Int32 &)explTime[0]);
   insp->read(IDITG_FIRETAG, &listDef, "IDDTS_FLAME*", (Int32 &)explId[1]);
   insp->read(IDITG_FIREOFFSET, explPos[1]);
   insp->read(IDITG_FIREDURATION, (Int32 &)explTime[1]);
   insp->read(IDITG_FIRETIME, (Int32 &)explDelay[0]);
   insp->read(IDITG_FIRETAG, &listDef, "IDDTS_FLAME*", (Int32 &)explId[2]);
   insp->read(IDITG_FIREOFFSET, explPos[2]);
   insp->read(IDITG_FIREDURATION, (Int32 &)explTime[2]);
   insp->read(IDITG_FIRETIME, (Int32 &)explDelay[1]);
   setMaskBits(0x240);
   i744 = (i744 > 15 ? 15 : i744) < 0 ? 0 : (i744 > 15 ? 15 : i744);
   updateFaces();
   setupImage();
}


// 0x4531cc (vtable slot 12, retail name StaticShape::inspectWrite; the brief's start at 0x45323e is inside it): the object's values for the editor
void StaticShape::inspectWrite(Inspect *insp)
{
   m_explosionTag = 0;
   if (tagVal1)
   {
      const char *s = SimTagDictionary::getDefineString(manager, tagVal1);
      if (!s)
         insp->write(IDITG_SHORTNAME, "");
      else
      {
         char tmp[512];
         strcpy(tmp, s);
         insp->write(IDITG_SHORTNAME, tmp);
      }
   }
   else
   {
      if (!tagName1)
         insp->write(IDITG_SHORTNAME, "");
      else
         insp->write(IDITG_SHORTNAME, tagName1);
   }
   if (tagVal2)
   {
      const char *s = SimTagDictionary::getDefineString(manager, tagVal2);
      char tmp[512];
      strcpy(tmp, s);
      insp->write(IDITG_LONGNAME, tmp);
   }
   else
   {
      if (!tagName2)
         insp->write(IDITG_LONGNAME, "");
      else
         insp->write(IDITG_LONGNAME, tagName2);
   }
   sub_4196e4(insp, (unsigned char)queryId);
   insp->write(IDCOMEDIT_ITG_CLASSNAME, (Inspect::IString)className);
   insp->write(IDITG_VISIBLE, (bool &)queryOk2);
   insp->write(IDITG_SENSORABLE, (bool &)queryOk1);
   insp->writeDivider();
   SimTSShape::inspectWrite(insp);
   bool targetable = (type & 0x10000) != 0;
   insp->writeDivider();
   insp->write(IDITG_SHAPECOLLFACES, (bool &)facesAlive);
   insp->write(IDITG_HULKFROM, (bool &)hasHulk);
   insp->write(IDITG_HULKCOLLFACES, (bool &)facesDestroyed);
   insp->write(IDITG_ISSHAPETRANSPARENT, (bool &)translucent);
   insp->write(IDITG_DISABLECOLLISIONS, (bool &)noCollide);
   insp->write(IDITG_TARGETABLE, targetable);
   insp->write(IDITG_TARGETPRIORITY, (Int32)i744);
   insp->writeDivider();
   insp->write(IDITG_DRAWSHADOW, (bool &)flag670);
   insp->write(IDITG_SHADOWPERIOD, f66c);
   insp->writeDivider();
   insp->write(IDITG_DODEBRIS, (bool &)smokeOn);
   insp->write(IDITG_FIREDAMAGETHRESH, damageLimit);
   insp->write(IDITG_FIREDAMAGERATE, selfDamage);
   insp->write(IDITG_FIRENOANIM, (bool &)flag67c);
   insp->writeDivider();
   insp->write(IDITG_EXPLODEIMPULSE, debrisId);
   insp->write(IDITG_IMPULSEOFFSET, impulseOffset);
   insp->write(IDITG_DEBRISTIMEOUT, f720);
   insp->write(IDITG_DEBRISFALLTHRU, f724);
   insp->write(IDITG_DEBRIS_EXP_PROB, f728);
   insp->write(IDITG_DEBRIS_ELASTIC, f72c);
   insp->write(IDITG_DEBRIS_SINK, f730);
   insp->writeDivider();
   insp->write(IDITG_BLAST, selfDestructDelay);
   insp->write(IDITG_SSP_EXPLOSIONTAG, true, "IDDTS_EXP*", effectId[0]);
   insp->write(IDITG_EXPOFFSET, effectOffset[0]);
   insp->write(IDITG_EXPTIME, effectTime[0]);
   insp->write(IDITG_SSP_EXPLOSIONTAG, true, "IDDTS_EXP*", effectId[1]);
   insp->write(IDITG_EXPOFFSET, effectOffset[1]);
   insp->write(IDITG_EXPTIME, effectTime[1]);
   insp->write(IDITG_SSP_EXPLOSIONTAG, true, "IDDTS_EXP*", effectId[2]);
   insp->write(IDITG_EXPOFFSET, effectOffset[2]);
   insp->write(IDITG_EXPTIME, effectTime[2]);
   insp->writeDivider();
   insp->write(IDITG_FIRETAG, true, "IDDTS_FLAME*", explId[0]);
   insp->write(IDITG_FIREOFFSET, explPos[0]);
   insp->write(IDITG_FIREDURATION, (Int32)explTime[0]);
   insp->write(IDITG_FIRETAG, true, "IDDTS_FLAME*", explId[1]);
   insp->write(IDITG_FIREOFFSET, explPos[1]);
   insp->write(IDITG_FIREDURATION, (Int32)explTime[1]);
   insp->write(IDITG_FIRETIME, (Int32)explDelay[0]);
   insp->write(IDITG_FIRETAG, true, "IDDTS_FLAME*", explId[2]);
   insp->write(IDITG_FIREOFFSET, explPos[2]);
   insp->write(IDITG_FIREDURATION, (Int32)explTime[2]);
   insp->write(IDITG_FIRETIME, (Int32)explDelay[1]);
}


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

// 0x454200 SSRenderImage::SSRenderImage (64 B): the BaseShadowRenderImage constructor, then the two vtables (SSRenderImage and its SimShapeImageDet base), owner = 0, itype = Normal.
// Written for the record and not swapped: a constructor emits the class vtables (C30), and the destructor 0x45772c and the thunks at 0x457720/0x457728 are in the tail of the file.
SSRenderImage::SSRenderImage()
{
   owner = 0;
   itype = SimRenderImage::Normal;
}

// 0x454240 (virtual of BaseShadowRenderImage, retail name SSRenderImage::setShadowDetails): the base choice, but never a shorter update period than the object's shadow period
void SSRenderImage::setShadowDetails(TS::RenderContext &rc)
{
   BaseShadowRenderImage::setShadowDetails(rc);
   if (shadowSettings.updateDelta < owner->f66c)
      shadowSettings.updateDelta = owner->f66c;
   shadowSettings.useFloor = true;
}

// 0x454274 (retail name SSRenderImage::render): BaseShadowRenderImage::render with the scene's ambient and first light scaled by lightScale,
// the AimObj helpers when ssAimMode is set, and the bounding box of the owner drawn when SimShape::getDrawShapeBBox() is on
void SSRenderImage::render(TS::RenderContext &rc)
{
   TS::SceneLighting *lights = rc.getLights();
   ColorF ambient = lights->getAmbientIntensity();
   ColorF scaled = ambient;
   scaled *= lightScale;
   lights->setAmbientIntensity(scaled);
   ColorF lightColor;
   ColorF lc;
   if (lights->size() > 0)
   {
      TS::Light *light = (*lights)[0];
      lightColor.set(light->fLight.fRed, light->fLight.fGreen, light->fLight.fBlue);
      lc.red = lightColor.red;
      lc.green = lightColor.green;
      lc.blue = lightColor.blue;
      lc *= lightScale;
      light->setIntensity(lc.red, lc.green, lc.blue);
   }
   transform.flags |= TMat3F::Matrix_HasTranslation;
   rc.getCamera()->pushTransform(transform);
   if (ssAimMode)
   {
      owner->shapeInst->pushCollisionDetail();
      owner->shapeInst->useAltMats(true);
   }
   else
   {
      int detail;
      if (owner->shapeInst == shape)
         detail = owner->shapeInst->selectDetailAll(rc, -1, -1);
      else
         detail = shape->selectDetail(rc, -1, -1);
      if (detail == -1)
      {
         rc.getCamera()->popTransform();
         lights->setAmbientIntensity(ambient);
         if (lights->size() > 0)
            (*lights)[0]->setIntensity(lightColor);
         return;
      }
   }
   shape->setPerspectiveScale(ssPerspective);
   shape->animate();
   shape->render(rc);
   rc.getCamera()->popTransform();
   lights->setAmbientIntensity(ambient);
   if (lights->size() > 0)
      (*lights)[0]->setIntensity(lightColor);
   if (castShadow && !IsEqual(shadowDetailScale, 0.0f))
      drawShadow(rc);
   if (ssAimMode)
   {
      owner->shapeInst->popCollisionDetail();
      owner->shapeInst->useCurrentMats();
   }
   if (SimShape::getDrawShapeBBox() == true)
   {
      TS::PointArray *pArray = rc.getPointArray();
      Point3F bboxPts[8];
      Box3F bbox = owner->getBoundingBox();
      bboxPts[0].set(bbox.fMin.x, bbox.fMin.y, bbox.fMin.z);
      bboxPts[1].set(bbox.fMin.x, bbox.fMax.y, bbox.fMin.z);
      bboxPts[2].set(bbox.fMin.x, bbox.fMax.y, bbox.fMax.z);
      bboxPts[3].set(bbox.fMin.x, bbox.fMin.y, bbox.fMax.z);
      bboxPts[4].set(bbox.fMax.x, bbox.fMin.y, bbox.fMin.z);
      bboxPts[5].set(bbox.fMax.x, bbox.fMax.y, bbox.fMin.z);
      bboxPts[6].set(bbox.fMax.x, bbox.fMax.y, bbox.fMax.z);
      bboxPts[7].set(bbox.fMax.x, bbox.fMin.y, bbox.fMax.z);
      pArray->reset();
      int start = pArray->addPoints(8, bboxPts);
      rc.getSurface()->setFillColor(244, (DWORD)-1);
      pArray->drawLine(start + 0, start + 1, 244);
      pArray->drawLine(start + 1, start + 2, 244);
      pArray->drawLine(start + 2, start + 3, 244);
      pArray->drawLine(start + 3, start + 0, 244);
      pArray->drawLine(start + 4, start + 5, 244);
      pArray->drawLine(start + 5, start + 6, 244);
      pArray->drawLine(start + 6, start + 7, 244);
      pArray->drawLine(start + 7, start + 4, 244);
      pArray->drawLine(start + 0, start + 4, 244);
      pArray->drawLine(start + 1, start + 5, 244);
      pArray->drawLine(start + 2, start + 6, 244);
      pArray->drawLine(start + 3, start + 7, 244);
   }
}

// 0x454a20 (GUESS name 0.3): does any entry of the target vector carry this value (the entry's second dword)?
bool StaticShape::hasTargetValue(int value)
{
   for (Vector<TargetEntry>::iterator e = targets.begin(); e != targets.end(); e++)
      if (value == (*e).value)
         return true;
   return false;
}

// 0x454a54 (GUESS name 0.3): index of the target entry with this object id, -1 when absent
int StaticShape::findTarget(int id)
{
   for (int i = 0; i < targets.size(); i++)
      if (targets[i].id == id)
         return i;
   return -1;
}

// 0x454a78 (GUESS name 0.3, kept as sub_454a78 because part 1 calls it): the display name of the object for the viewer team `team` (-1: any viewer): the long name
// (string or tag) when the viewer's team may see it, else the short name (string or tag), else a default by the object's own team
// retail 0x454a78 (sshape2fix 2026-12-03): the hostile test is an inline helper taking BYTE parameters (keeps the int team in edi); the switch runs on a char local (al, not cl). GUESS name.
static inline bool hostileHelper(BYTE viewer, BYTE mine, const BYTE *mask)
{
   return (viewer == 0 || mine == 0) ? false : (mask[sub_4194c4(viewer)] & mine) == 0;
}
const char *StaticShape::sub_454a78(int team)
{
   if (team != -1)
   {
      if (!hostileHelper(team, queryId, hostileMask) && flag363 == 0)
         goto shortName;
   }
   if (tagName2)
      return tagName2;
   if (tagVal2 > 0)
      return SimTagDictionary::getString(tagVal2);
shortName:
   const char *name = tagName1;
   if (!name)
   {
      if (tagVal1 > 0)
         name = SimTagDictionary::getString(tagVal1);
      else if ((BitSet32(type) & 0x800000) != 0)
      {
         char qid = queryId;
         switch (qid)
         {
         case 1:
            name = SimTagDictionary::getString(0x1ff37);
            break;
         case 2:
            name = SimTagDictionary::getString(0x1ff39);
            break;
         case 4:
            name = SimTagDictionary::getString(0x1ff38);
            break;
         case 8:
            name = SimTagDictionary::getString(0x1ff3a);
            break;
         default:
            name = SimTagDictionary::getString(0x1fede);
         }
      }
      else
         name = 0;
   }
   return name;
}
