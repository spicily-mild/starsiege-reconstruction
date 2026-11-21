// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x451768-0x451aa8: queries 0x493-0x495, onAdd, onRemove, setDamageParent, clearDamageParent, acceptForwardedDamage). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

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
