// Reconstruction (partial file of the StaticShape head, Starsiege-only; retail 1.000 0x45152c-0x451768: onSimMessageEvent, onScanEvent, onDamageEvent, event 0x420, processQuery). Exact functions of staticShape_p1.cpp (see there; names are GUESSES, see staticShape_p.h). No literals. processQuery (0x45171c) joined 2026-11-21 once the Turret twin (Turret_443a4c) called it by its real name.
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
#include <tString.h>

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
