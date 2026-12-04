// Reconstruction (Starsiege-only; draft of the head of a 1999 StaticShape source, retail 1.000 0x44ff74-0x4527d4; the exact runs are swapped as partial
// files staticShape_p1a.cpp ... staticShape_p1g.cpp, cut out of this file by recon/program/tools_sshape1/mkpart.py). All names are GUESSES, see staticShape_p.h.
//
// File bounds (evidence). Start: 0x44ff74 (StaticShape vtable slot 5, returns the address 0x6ba164 of the file's static table) and 0x44ff7c (the constructor:
// first vtable store 0x6ba520, first user of the StaticShape vtable); 0x450344 is the destructor (slot 7). Before it, 0x44fdc8-0x44ff74 is the TaggedClass
// end block of the ShapeGroupRep file (recon/twins/int/code/ShapeGroupRep_44fb18.cpp is swapped at 0x44fb18). The file runs on past 0x4527d4 (a later run:
// inspectRead/inspectWrite/SSRenderImage 0x4527d4-0x454b74, packUpdate/read/write/persist to 0x457720). The file's data (0x6ba164: a zero table of 0x98 B,
// the SimDebrisPartInfo-like table used at 0x6ba20c, the default-argument literals .dtb/.dtf/.sae at 0x6ba26d, then the literals in function order:
// "hulk"/"debris" (constructor), "::" (0x4504cc), "structure::..." (0x4506d0), the three "...sequence %i not in range" (0x4508a4-0x450948), "coll0" x3
// (0x4509b4), "hulk0" (0x451100, patched in place), "debris0" (0x451aa8)) is shared with the later functions: a part can own no literal (it would have to
// start on a dword, and each literal run starts mid-dword), so only the literal-free runs are swapped.
//
// Written (retail address order): onDeleteNotify, setupImage, fnLookup (twin job01), fnResolve (slot 65), callFn (cdecl varargs), initNode, playAnimSequence,
// stopAnimSequence, setAnimSequence, initCollision, shapeFlagsChanged (slot 56), unloadingResources (61), loadedResources (62), setupHulk, animationParamsChanged
// (63), playingAnimationsChanged (64), updateFaces, processEvent (8), onTargeteurChangedEvent, onSimMessageEvent, onScanEvent, onDamageEvent, event 0x420,
// processQuery (9), queries 0x493/0x494/0x495, onAdd (13), onRemove (14), setDamageParent (57), clearDamageParent (58), acceptForwardedDamage (59),
// playExplosion, startDestruction, postSelfDestruct, spawnDebrisBurst.
// Not written: 0x44ff74 (returns the address of the static table), 0x44ff7c constructor and 0x450344 destructor (they emit the vtable: C30), 0x450b0c
// buildContainerBox (slot 49: the first object instance's box of the shape instance (a BoundsObject getBox, virtual slot 14), m_mul by the transform, then
// the Starsiege-only extra "shadow box" merge through BaseShadowRenderImage::getShadowBox when manager->findObject(8) is absent), 0x451aa8 spawnExplosion
// (slot 55: up to three SimExplosion objects from effectId[0..2], posts message -1 to the three fire objects, then builds a SimPartDebrisCloud from the
// shape instance's "debris<n>" detail and tunes each SimPartDebris with f720/f724/f728/f72c/f730; floats at 0x6b4/0x6b8 are the explosion detonation times).
//
// Stop rule reached: initNode (retail keeps the slot parameter in esi and the node index in edi; ours the reverse; one attempt with a `src`/`idx` local pair,
// one with an inline helper), shapeFlagsChanged (99.7%: retail tests the damage parent twice through edx and reloads the member; the rest matches),
// setupHulk (72%: retail takes the shape pointer in ecx, ours eax), animationParamsChanged (retail indexes the sequence array with an extra add: 84%),
// playingAnimationsChanged (86%: register allocation of the changed-bit test), onTargeteurChangedEvent (97.7% after the permuter's swap_decls: retail keeps
// the event pointer in a stack slot, an extra 4-byte local). Not swappable now although exact: fnLookup/fnResolve/play/stop/setAnimSequence/initCollision own
// literals (see above); processQuery 0x45171c was called by the swapped Turret twin (recon/twins/int/code/Turret_443a4c.cpp) under the placeholder name
// Turret__parentProcessQuery; since 2026-11-21 the twin uses the real name and processQuery is in part p1e.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

// 0x450408 (vtable slot 18): forget the explosion object that was deleted
void StaticShape::onDeleteNotify(SimObject *obj)
{
   if (obj == explObj[0])
      explObj[0] = 0;
   else if (obj == explObj[1])
      explObj[1] = 0;
   else if (obj == explObj[2])
      explObj[2] = 0;
   SimTSShape::onDeleteNotify(obj);
}

// 0x450448 (GUESS name 0.2): points the render image at the live or the destroyed shape and copies the transform
void StaticShape::setupImage()
{
   image.owner = this;
   bool dead = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!dead)
   {
      image.shape = shapeInst;
      if (translucent == 1)
         image.itype = SimRenderImage::Translucent;
      else
         image.itype = SimRenderImage::Normal;
   }
   else
      image.shape = hulkInst;
   if (image.shape)
      image.transform = getTransform();
   image.resetShadow();
}

// 0x4504cc (twin job01): looks a script function up as "<name>::fn", "<className>::fn", then "fn"
void StaticShape::fnLookup(const char *fn, const char *name, char **result)
{
   *result = 0;
   char function[256];
   if (name)
   {
      strcpy(function, name);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result && className)
   {
      strcpy(function, className);
      strcat(function, "::");
      strcat(function, fn);
      if (Console->isFunction(function))
         *result = strnew(function);
   }
   if (!*result)
   {
      if (Console->isFunction(fn))
         *result = strnew(fn);
   }
}

// 0x4506d0 (slot 65, GUESS name 0.3): looks the six "structure::on..." script functions up again
void StaticShape::fnResolve()
{
   if (resolveFns)
   {
      delete [] fn[0];
      delete [] fn[1];
      delete [] fn[2];
      delete [] fn[3];
      delete [] fn[4];
      delete [] fn[5];
      const char *n = getName();
      fnLookup("structure::onAdd", n, &fn[0]);
      fnLookup("structure::onAttacked", n, &fn[1]);
      fnLookup("structure::onEnabled", n, &fn[2]);
      fnLookup("structure::onDisabled", n, &fn[3]);
      fnLookup("structure::onDestroyed", n, &fn[4]);
      fnLookup("structure::onScan", n, &fn[5]);
      resolveFns = 0;
   }
}

// 0x4507bc (GUESS name 0.3, cdecl with a variable argument list: `this` is the first stack argument): runs a script function on the server
// with `argc` arguments (the function name `*fnp` first); false when the name is not found
const char *StaticShape::callFn(int argc, char **fnp, ...)
{
   if (!manager->isServer())
      return 0;
   va_list ap;
   va_start(ap, fnp);
   fnResolve();
   const char *argv[16];
   const char *f = *fnp;
   if (!f)
      return 0;
   argv[0] = f;
   for (int i = 1; i < argc; i++)
      argv[i] = va_arg(ap, const char *);
   return Console->execute(argc, argv, 0);
}

extern bool ssMatsReady;                    // 0x6c581c (GUESS 0.2: the static material table below is built)
void initDamageMaterials();                  // 0x4639d8 (was the stand-in ssMatsInit, 2026-12-04; esDamage_uk1.cpp)
extern TS::Material ssMats[];               // 0x71f304 (GUESS 0.2: 0x4c-byte entries)

inline TS::Material &ssMat(int slot)       // GUESS (0.2): the table builds itself on first use
{
   if (!ssMatsReady)
      initDamageMaterials();
   return ssMats[slot];
}

// 0x45082c (GUESS name 0.2): puts material `slot` of the static table into the shape instance's material list at the node index
void StaticShape::initNode(int slot)
{
   if (shapeInst && nodeIndex >= 0)
   {
      int idx = nodeIndex;
      if (!ssMatsReady)
         initDamageMaterials();
      TS::MaterialList &ml = shapeInst->altMats;
      const TS::Material &src = ssMats[slot];
      ml.setMaterial(idx, src);
   }
}

// 0x4508a4 (strings "StaticShape::playAnimSequence:  sequence %i not in range")
void StaticShape::playAnimSequence(int seq, char flag)
{
   if (seq < 0 || seq > 7 || !anim[seq].thread)
   {
      Console->printf("StaticShape::playAnimSequence:  sequence %i not in range", seq);
      return;
   }
   setAnimation(seq, true);
   if (anim[seq].autoStart != flag)
   {
      anim[seq].autoStart = flag;
      setMaskBits(0x10);
   }
}

// 0x450914
void StaticShape::stopAnimSequence(int seq)
{
   if (seq < 0 || seq > 7 || !anim[seq].thread)
   {
      Console->printf("StaticShape::stopAnimSequence:  sequence %i not in range", seq);
      return;
   }
   setAnimation(seq, false);
}

// 0x450948
void StaticShape::setAnimSequence(int seq, float pos)
{
   if (seq < 0 || seq > 7 || !anim[seq].thread)
   {
      Console->printf("StaticShape::setAnimSequence:  sequence %i not in range", seq);
      return;
   }
   anim[seq].thread->SetPosition(pos);
   setMaskBits(0x800 << seq);
   setAnimation(seq, false);
}

// 0x4509b4 (GUESS name 0.2): sets up the collision image (live shape: its coll0 detail; destroyed: the hulk's), copies the transform and
// finds the coll0 node
void StaticShape::initCollision()
{
   bool dead = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!dead)
   {
      collImage.shapeInst = shapeInst;
      if (bool(m_resShape) == true)
      {
         collImage.collisionDetail = m_resShape->findDetail("coll0");
         if (collImage.collisionDetail == -1)
            collImage.collisionDetail = 0;
      }
   }
   else
   {
      collImage.shapeInst = hulkInst;
      if (!hasHulk && bool(m_resHulk) == true)
      {
         collImage.collisionDetail = m_resHulk->findDetail("coll0");
         if (collImage.collisionDetail == -1)
            collImage.collisionDetail = 0;
      }
      else
         collImage.collisionDetail = 0;
   }
   collImage.transform = getTransform();
   collImage.transform.flags = 3;
   if (shapeInst)
   {
      int node = shapeInst->getShape().findNode("coll0");
      nodeIndex = ssNodeIndex(&shapeInst->getShape(), node);
      initNode(0);
      const TS::Shape &sh = shapeInst->getShape();
      nodeOffset = sh.fCenter;
   }
   updateFaces();
}

// 0x4513a8 (GUESS name 0.2)
void StaticShape::updateFaces()
{
   bool dead = (getShapeFlags() & SFIsDestroyed) != 0;
   if (!dead)
      collImage.collisionLevel = facesAlive == 1 ? SimCollisionTS3Image::CollideFaces : SimCollisionTS3Image::CollideBBox;
   else
      collImage.collisionLevel = facesDestroyed == 1 ? SimCollisionTS3Image::CollideFaces : SimCollisionTS3Image::CollideBBox;
}

// 0x450fbc (slot 61): the shape resources are going away
void StaticShape::unloadingResources()
{
   image.shape = 0;
   collImage.shapeInst = 0;
   if (shapeInst)
   {
      for (int i = 0; i < getMaxAnimations(); i++)
      {
         if (anim[i].thread)
         {
            shapeInst->DestroyThread(anim[i].thread);
            anim[i].thread = 0;
         }
         anim[i].startTime = -1.0f;
      }
   }
   delete shapeInst;
   delete hulkInst;
   shapeInst = 0;
   hulkInst = 0;
}

// (inline in retail, GUESS 0.2) the resource manager held by the sim object with id 2
static inline ResourceManager *ssResMan(SimManager *m)
{
   ResHolder *rh = (ResHolder *)m->findObject(2);
   return rh ? rh->rm : 0;
}

// 0x45104c (slot 62): the shape resources were (re)loaded
void StaticShape::loadedResources()
{
   ResourceManager *rm = ssResMan(manager);
   if (bool(m_resShape) == true)
      shapeInst = new ESShapeInstance(m_resShape, *rm);
   if (bool(m_resHulk) != true && hasHulk)
      setupHulk(rm);
   setupImage();
   initCollision();
}

// (inline in retail, GUESS 0.2) two floats are about equal
static inline bool ssNear(float a, float b)
{
   float d = a - b;
   return d * d < 1e-12f;
}

// 0x451100 (GUESS name 0.3): builds the part instance of the destroyed shape from the live shape's details "hulk0", "hulk1", ...
void StaticShape::setupHulk(ResourceManager *rm)
{
   if (shapeInst)
   {
      int n = 0;
      const TS::Shape &sh = shapeInst->getShape();
      const Vector<TS::Shape::Detail> &dv = sh.fDetails;
      for (const float *sz = &dv[0].fSize; n < dv.size() && !ssNear(*sz, 0.0f); sz += 2)
         n++;
      TS::PartInstance *part = new TS::PartInstance(shapeInst, *rm);
      TS::ShapeInstance::NodeInstance *node = 0;
      char *nm = "hulk0";
      for (int i = 0; i < n; i++)
      {
         nm[4] = (char)('0' + i);
         int detail = shapeInst->getShape().findDetail(nm);
         if (detail < 0 && i == 0)
         {
            delete part;
            return;
         }
         if (detail >= 0)
         {
            node = shapeInst->getDetail(detail);
            shapeInst->animateDetail(detail);
         }
         part->addDetail(shapeInst, node, *rm);
      }
      part->setBox();
      hulkInst = part;
   }
}

// 0x451244 (slot 63): the animation parameters changed: rebuild the threads
void StaticShape::animationParamsChanged()
{
   for (int i = 0; i < getMaxAnimations(); i++)
   {
      if (anim[i].thread)
      {
         shapeInst->DestroyThread(anim[i].thread);
         anim[i].thread = 0;
      }
      anim[i].startTime = -1.0f;
   }
   if (shapeInst)
   {
      for (int i = 0; i < getCurrNumAnimations(); i++)
      {
         AnimSlot *s = &anim[i];
         const AnimationParams *p = &m_animParams[i];
         s->thread = shapeInst->CreateThread();
         s->startTime = manager->getCurrentTime();
         s->thread->SetSequence(p->seqIndex);
         s->thread->setTimeScale(shapeInst->getShape().fSequences[p->seqIndex].fDuration / p->animDuration);
         s->thread->SetTime(0.0f);
      }
   }
}

// 0x451324 (slot 64): remembers when each animation started playing
void StaticShape::playingAnimationsChanged(const UInt8 oldPlaying)
{
   UInt8 changed = getPlayingAnimations() ^ oldPlaying;
   if (changed)
   {
      for (int i = 0; i < getCurrNumAnimations(); i++)
      {
         UInt32 bit = 1 << i;
         if (((bit & changed) != 0) == true && ((bit & getPlayingAnimations()) != 0) == true)
         {
            AnimSlot *s = &anim[i];
            s->startTime = manager->getCurrentTime();
         }
      }
      setMaskBits(0x10);
   }
}

// 0x4513ec (slot 8)
bool StaticShape::processEvent(const SimEvent *event)
{
   switch (event->type)
   {
   case SimEditEventType:
      return onSimEditEvent(event);
   case 0x433:
      return onDamageEvent((const SimDamageEvent *)event);
   case 0x452:
      return onTargeteurChangedEvent(event);
   case 0x420:
      return onEvent420(event);
   case SimMessageEventType:
      return onSimMessageEvent((const SimMessageEvent *)event);
   case 0x469:
      return onScanEvent(event);
   }
   return SimTSShape::processEvent(event);
}

// 0x451448 (event 0x452: a "Targeteur" object appeared (flag set) or went away; GUESS)
bool StaticShape::onTargeteurChangedEvent(const SimEvent *ev)
{
   if (((const TargetEvent *)ev)->added)
   {
      TargetEntry e;
      e.id = ((const TargetEvent *)ev)->object->getId();
      e.value = ((const TargetEvent *)ev)->object->targetValue;
      targets.push_back(e);
      setMaskBits(0x80);
   }
   else
   {
      TargetEntry *p = targets.begin();
      int id = ((const TargetEvent *)ev)->object->getId();
      while (p != targets.end())
      {
         if (p->id == id)
            targets.erase(p);
         else
            p++;
      }
   }
   return true;
}

// 0x45152c (event 0x401)
bool StaticShape::onSimMessageEvent(const SimMessageEvent *ev)
{
   switch (ev->message)
   {
   case 0:
      setShapeFlag(SFIsDestroyed);
      break;
   case 0x82:
      playExplosion(2);
      break;
   case 0x83:
      playExplosion(3);
      break;
   case 0x84:
      setPosition(getTransform(), true);
      break;
   default:
      return SimMovingShape::onSimMessageEvent(ev);
   }
   return true;
}

// 0x4515b8 (event 0x469: scanned; GUESS)
bool StaticShape::onScanEvent(const SimEvent *ev)
{
   char buf[8];
   itoa(((const ScanEvent *)ev)->scanner->getId(), buf, 10);
   callFn(4, &fn[5], idString, buf, sub_454a78(-1));
   return true;
}

// 0x451604 (event 0x433)
bool StaticShape::onDamageEvent(const SimDamageEvent *ev)
{
   float before = m_currentDamage;
   if (ev->origin && (ev->damageType == 0 || ev->damageType == 1))
      lastDamager = ev->origin;
   SimShape::onSimDamageEvent(ev);
   m_currentDamage = (m_currentDamage < m_sustainableDamage) ? m_currentDamage : m_sustainableDamage;
   if (before != m_currentDamage)
      setMaskBits(0x80);
   if (lastDamager)
   {
      char buf[8];
      itoa(lastDamager, buf, 10);
      callFn(3, &fn[1], idString, buf);
   }
   if (ev->damageType == 2 && exploding)
   {
      if (m_currentDamage < m_sustainableDamage)
         postSelfDestruct();
   }
   return true;
}

// 0x4516e4 (event 0x420; GUESS)
bool StaticShape::onEvent420(const SimEvent *ev)
{
   const Event420 *e = (const Event420 *)ev;
   if (e->kind != 3)
      return false;
   if (e->value < 0.0f)
      acceptForwardedDamage(-e->value);
   return true;
}

// 0x45171c (slot 9)
bool StaticShape::processQuery(SimQuery *query)
{
   switch (query->type)
   {
   case 0x402:
      return sub_453db8(query);
   case 0x407:
      return sub_454064(query);
   case 0x493:
      return onQuery493(query);
   case 0x494:
      return onQuery494(query);
   case 0x495:
      return onQuery495(query);
   }
   return SimShape::processQuery(query);
}

// 0x451768 (query 0x493; GUESS)
bool StaticShape::onQuery493(SimQuery *query)
{
   if (!queryOk1 || !queryOk2)
      return false;
   Query493 *q = (Query493 *)query;
   BitSet32 t = type;
   q->typeMask = t;
   q->id = queryId;
   q->f = 2.0f;
   q->g18 = 0;
   return true;
}

// 0x4517a8 (query 0x494; GUESS)
bool StaticShape::onQuery494(SimQuery *query)
{
   if (!queryOk1 || !queryOk2)
      return false;
   Query494 *q = (Query494 *)query;
   BitSet32 t = type;
   q->typeMask = t;
   q->id = queryId;
   q->val = tagVal1;
   if (tagName1)
      q->name = tagName1;
   q->shape = shapeInst;
   q->g1c = 0;
   return true;
}

// 0x451800 (query 0x495; GUESS)
bool StaticShape::onQuery495(SimQuery *query)
{
   Query495 *q = (Query495 *)query;
   q->xform = getTransform();
   q->p1.set(0, 0, 0);
   q->p2.set(0, 0, 0);
   q->offset = nodeOffset;
   return true;
}

// 0x451858 (slot 13)
bool StaticShape::onAdd()
{
   if (!SimTSShape::onAdd())
      return false;
   SimContainer *root = 0;
   root = findObject(manager, SimRootContainerId, root);
   root->addObject(this);
   if (m_pDamageParent)
      type &= ~0x20000;
   else
      type |= 0x20000;
   if (manager->isServer())
   {
      resolveFns = true;
      itoa(id, idString, 10);
      callFn(2, &fn[0], idString);
      callFn(2, &fn[2], idString);
   }
   if ((SimGame::get()->getManager(SimGame::SERVER) == manager && m_sustainableDamage - m_currentDamage < damageLimit) ||
       (SimGame::get()->getManager(SimGame::SERVER) != manager && testShapeFlag(0x10)))
      startDestruction();
   if (SimGame::get()->getManager(SimGame::SERVER) == manager)
   {
      if (tagName1 != 0 && tagVal1 == 0)
      {
         tagVal1 = SimTagDictionary::getDefine(manager, tagName1);
         if (tagVal1)
         {
            delete [] tagName1;
            tagName1 = 0;
         }
      }
      if (tagName2 != 0 && tagVal2 == 0)
      {
         tagVal2 = SimTagDictionary::getDefine(manager, tagName2);
         if (tagVal2)
         {
            delete [] tagName2;
            tagName2 = 0;
         }
      }
   }
   return true;
}

// 0x4519e4 (slot 14)
void StaticShape::onRemove()
{
   if (explObj[0])
      clearNotify(explObj[0]);
   if (explObj[1])
      clearNotify(explObj[1]);
   if (explObj[2])
      clearNotify(explObj[2]);
   unloadingResources();
   SimTSShape::onRemove();
}

// 0x451a34 (slot 57)
void StaticShape::setDamageParent(SimShapeGroupRep *parent)
{
   SimShape::setDamageParent(parent);
   if (m_pDamageParent)
      type &= ~0x20000;
   else
      type |= 0x20000;
}

// 0x451a5c (slot 58)
void StaticShape::clearDamageParent()
{
   SimShape::clearDamageParent();
   type |= 0x20000;
}

// 0x451a70 (slot 59)
void StaticShape::acceptForwardedDamage(const double d)
{
   SimShape::acceptForwardedDamage(d);
   if (m_sustainableDamage - m_currentDamage < damageLimit)
      startDestruction();
}

// 0x450d9c (slot 56): the shape flags changed (destroyed or restored)
void StaticShape::shapeFlagsChanged()
{
   if (manager && !testShapeFlag(SFIsDestroyed) && destroyedNotified)
   {
      unloadingResources();
      loadedResources();
      animationParamsChanged();
      destroyedNotified = false;
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
         clearShapeFlag(0x10);
      exploding = false;
   }
   setupImage();
   initCollision();
   if (m_pDamageParent)
      (m_pDamageParent ? (ShapeGroupRep *)m_pDamageParent : (ShapeGroupRep *)0)->resetUpdateRegions();
   setPosition(getTransform(), true);
   SimShape::shapeFlagsChanged();
   if (manager && testShapeFlag(SFIsDestroyed) && !destroyedNotified)
   {
      type &= ~0x30000;
      char buf[8];
      itoa(lastDamager, buf, 10);
      callFn(3, &fn[4], idString, buf);
      spawnExplosion();
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         exploding = false;
         clearShapeFlag(0x10);
         spawnDebrisBurst();
         if (hudExtra)
            reporter.report(manager, lastDamager, this);
      }
   }
   if (manager && testShapeFlag(0x10))
      startDestruction();
   SimManager *m = manager;
   if (m && m != SimGame::get()->getManager(SimGame::SERVER))
   {
      bool dead = testShapeFlag(SFIsDestroyed);
      if (explObj[0])
         ((SimFire *)explObj[0])->setLight(dead);
      if (explObj[1])
         ((SimFire *)explObj[1])->setLight(dead);
      if (explObj[2])
         ((SimFire *)explObj[2])->setLight(dead);
   }
}

// 0x4522a4 (GUESS name 0.3): starts explosion fire 1, 2 or 3 on this shape
void StaticShape::playExplosion(int which)
{
   if (manager)
   {
      int t;
      int fireId;
      Point3F pos;
      switch (which)
      {
      case 1:
         fireId = explId[0];
         t = explTime[0];
         pos = explPos[0];
         break;
      case 2:
         fireId = explId[1];
         t = explTime[1];
         pos = explPos[1];
         break;
      case 3:
         fireId = explId[2];
         t = explTime[2];
         pos = explPos[2];
         break;
      default:
         return;
      }
      if ((float)t < 0.05f)
      {
         if (destroyedNotified)
            return;
         t = 36000;
      }
      const SimFireRecord *rec = SimFireTable::lookup(fireId, manager);
      if (rec)
      {
         SimFire *f = new SimFire(rec, (float)t);
         f->setObject(this, pos);
         Point3F smokeVel(0, 0, 15.0f);
         f->setSmokeVel(smokeVel);
         manager->addObject(f);
         deleteNotify(f);
         switch (which)
         {
         case 1:
            explObj[0] = f;
            break;
         case 2:
            explObj[1] = f;
            break;
         case 3:
            explObj[2] = f;
            break;
         }
      }
   }
}

// 0x452428 (GUESS name 0.3): the shape is about to be destroyed: schedules the explosion fires and tells the script
void StaticShape::startDestruction()
{
   if (!exploding && manager)
   {
      exploding = true;
      setShapeFlag(0x10);
      if (SimGame::get()->getManager(SimGame::SERVER) == manager)
      {
         if (m_currentDamage < m_sustainableDamage)
            postSelfDestruct();
      }
      else
      {
         if (SimGame::get()->getManager(SimGame::SERVER) != manager)
         {
            if (explId[0])
               playExplosion(1);
            if (explId[1])
               SimMessageEvent::post(this, (float)explDelay[0] + manager->getCurrentTime(), 0x82);
            if (explId[2])
               SimMessageEvent::post(this, (float)explDelay[1] + manager->getCurrentTime(), 0x83);
         }
         callFn(2, &fn[3], idString);
      }
   }
}

// retail's SimManager::postEvent(SimObject *, SimEvent *) inline (Tribes' header calls the non-virtual one; retail goes through the vtable, slot 20)
inline void StaticShape::postToManager(SimEvent *ev)
{
   ev->address.set(this);
   ((SimObject *)manager)->postEvent(ev, false);
}

// 0x4525ec (GUESS name 0.3): posts the self-destruct damage event (type 2) to this shape one second from now
void StaticShape::postSelfDestruct()
{
   SimDamageEvent *ev = new SimDamageEvent;
   ev->damageType = 2;
   ev->damageValue = selfDamage;
   ev->collisionInfo = 0;
   ev->origin = id;
   ev->mv = Point3F(0, 0, 0);
   ev->time = manager->getTargetTime() + 1.0f;
   postToManager(ev);
}

// 0x4526e4 (GUESS name 0.3): radius damage around the wreck when the destruction delay is long enough
void StaticShape::spawnDebrisBurst()
{
   if (selfDestructDelay >= 1.0f)
   {
      SimDamageEvent ev;
      ev.origin = -1;
      ev.damageType = 2;
      ev.damageValue = selfDestructDelay;
      ssRadiusDamage(&getTransform().p, Point3F(0, 0, 0), ssDamageTable, shapeInst->getShape().fRadius * 1.5f, 1000.0f, &ev, -1, manager);
   }
}
