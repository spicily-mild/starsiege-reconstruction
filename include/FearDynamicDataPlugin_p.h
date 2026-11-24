// reconstruction (shared by FearDynamicDataPlugin_p1.cpp and _p2.cpp, the partial files of FearDynamicDataPlugin.cpp, which
// stays the whole reconstruction and holds the evidence). The file statics the two parts share are external here; in the
// 1999 file they were static (one object). Retail 1.000 0x54f25c-0x55173c.
#ifndef _FEARDYNAMICDATAPLUGIN_P_H_
#define _FEARDYNAMICDATAPLUGIN_P_H_

#include <simConsolePlugin.h>
#include <console.h>
#include <persist.h>
#include <stringTable.h>
#include <tVector.h>
#include <filstrm.h>
#include <ml.h>
#include <g_pal.h>
#include "SaveGame.h"
// reconstruction (retail 1.000, 0x6e74f8): the file's _DATA has the default-argument texts ".dtb" (grdBlock.h), ".dtf" (grdFile.h)
// and ".sae" (simAction.h) before its own strings, so the 1999 file included those headers (directly or through another header).
#include <grdFile.h>
#include <simAction.h>

//----------------------------------------------------------------------------
// reconstruction (retail 1.000): the class declaration (the Tribes header feardynamicdataplugin.h is not in the tree).
// Layout from the constructor 0x54f25c: +0 SimConsolePlugin, +0xc CMDDataManager, +0x10 tempFields (Vector, block size 5),
// +0x20 curClass, +0x24 curRanking (set to -1; names of the members after the Tribes source, curRanking a guess 0.5).
// The class list is a file static (0x6e74f4), not a member.

class DynamicDataPlugin : public SimConsolePlugin, public CMDDataManager
{
  public:
   struct Field
   {
      StringTableEntry fieldName;
      int type;
      int elementCount;
      int offset;
      int ranking;            // reconstruction (retail 1.000, 0x550930): registration order (guess 0.5)
   };
   struct DataBlockClass
   {
      StringTableEntry className;
      int dbmClass;
      int fieldTableSize;
      Field *fieldTable;
      DataBlockClass *nextClass;
   };
  private:
   typedef SimConsolePlugin Parent;
   Vector<Field> tempFields;
   DataBlockClass *curClass;
   int curRanking;

  public:
   DynamicDataPlugin();
   ~DynamicDataPlugin();
   void init();
   const char *consoleCallback(CMDConsole*,int id,int argc,const char *argv[]);

   void registerClassBegin(const char *className, const char *superClassName, int dbmType);
   void registerClassEnd();
   void registerData(const char *fieldName, int type, int offset, int elementCount);

   virtual void declareDataBlock(StringTableEntry className, StringTableEntry objectName);
   virtual const char *getDataField(StringTableEntry objectName, StringTableEntry slotName, const char *array);
   virtual void setDataField(StringTableEntry objectName, StringTableEntry slotName, const char *array, int argc, const char **argv);

   void writeObject(StreamIO &sio, const char *objectName);
   void readObject(StreamIO &sio, const char *objectName);
   void writeClassType(StreamIO &sio, int type);
   void readClassType(StreamIO &sio);
};

//----------------------------------------------------------------------------
// reconstruction (retail 1.000): the objects of datRegistry (0x74c064, SaveGame.h) that hold the data blocks:
// +0 a flag (set by setDataField and by the stream reader), +4 the type (dbmClass), +8 the plugin class. Names are guesses (0.4).
struct DynDataObject
{
   bool owned;
   int type;
   DynamicDataPlugin::DataBlockClass *pluginClass;
};
// datRegistry members called by address (another file; names are guesses, 0.4; SaveGame.h DatRegistry lacks them):
DynDataObject *datRegistry_find(DatRegistry *reg, const char *name);                                   // 0x551e00
void datRegistry_createBlock(DatRegistry *reg, const char *name, int type, void *cls);                 // 0x551d5c
DynDataObject *datRegistry_newObject(DatRegistry *reg, int type);                                      // 0x551b74

// The script commands of other Starsiege-only files (called by address; names are guesses, 0.5, from the command names):
void scanXLoad(const char *fileName);                                    // 0x52c550
void scanXWrite(const char *fileName, int a, int b, int c);              // 0x52c86c
void scanXFlush();                                                       // 0x52cb48
void scanXEcho();                                                        // 0x52cb8c
void encyclopediaLoad(const char *fileName);                             // 0x55204c
void encyclopediaWrite(const char *fileName, int a, int b, int c);       // 0x55234c
void encyclopediaFlush();                                                // 0x552608
void encyclopediaEcho();                                                 // 0x55264c
void missionBriefLoad();                                                 // 0x5529fc
void missionBriefFlush();                                                // 0x552b34
void missionBriefEcho();                                                 // 0x552c48

// file statics of the 1999 file (retail 1.000): readObjectData 0x550f8c (in the delinked readObject span), the data-type
// get/set functions 0x551468-0x55173b (in _p2), dynDataVersion 0x6e74f0 and classes 0x6e74f4 (in _p1's _DATA).
void readObjectData(StreamIO &sio, DynDataObject *dat, bool owned);
const char *getDataTypeString(void *dptr);
const char *getDataTypeInt(void *dptr);
const char *getDataTypeFloat(void *dptr);
const char *getDataTypeBool(void *dptr);
const char *getDataTypePoint3F(void *dptr);
const char *getDataTypeColorF(void *dptr);
void setDataTypeString(void *dptr, int argc, const char **argv);
void setDataTypeCaseString(void *dptr, int argc, const char **argv);
void setDataTypeInt(void *dptr, int argc, const char **argv);
void setDataTypeFloat(void *dptr, int argc, const char **argv);
void setDataTypeBool(void *dptr, int argc, const char **argv);
void setDataTypePoint3F(void *dptr, int argc, const char **argv);
void setDataTypeColorF(void *dptr, int argc, const char **argv);
extern int dynDataVersion;
extern DynamicDataPlugin::DataBlockClass *classes;

#endif
