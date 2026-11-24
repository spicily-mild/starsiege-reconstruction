// Reconstruction (partial file of the StaticShape middle, Starsiege-only; retail 1.000 0x4527d4-0x453da4: inspectRead, inspectWrite). Exact functions of staticShape_p2.cpp (see there; names are GUESSES, see staticShape_p.h). Their _DATA run starts mid-dword at 0x6ba3da (harness: mid-dword _DATA, docs/HARNESS.md).
#include "staticShape_p.h"
#include <string.h>
#include <stdarg.h>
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
