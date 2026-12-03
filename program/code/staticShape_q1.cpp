// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x4508a4-0x450b0c: playAnimSequence, stopAnimSequence, setAnimSequence, initCollision). Exact functions of staticShape_p1.cpp (bounds and evidence there; names are GUESSES, see staticShape_p.h).
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>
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

