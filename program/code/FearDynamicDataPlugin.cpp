//----------------------------------------------------------------------------
// Description:   FEAR-specific dynamic data plugin
//
// $Workfile$     FearDynamicDataPlugin.cpp
// $Revision$     1.0
// $Author  $     Robert Mobbs (robertm@dynamix.com)
// $Modtime $     04/11/98
//
// Copyright (c) 1998 Dynamix Incorporated.  All rights reserved
//----------------------------------------------------------------------------
//
// reconstruction (retail 1.000, 0x54f25c-0x551b74): the Starsiege form of this file. It keeps the Tribes skeleton (data block
// classes registered with registerClassBegin / registerData / registerClassEnd into hashed field tables; declareDataBlock,
// getDataField, setDataField of CMDDataManager; the get/set data type statics) but:
//  - the class is DynamicDataPlugin (RTTI "DynamicDataPlugin", vtable 0x6e82ec, 40 B; init prints "DynamicDataPlugin");
//  - its classes are the Starsiege script blocks (ScanXEntry, EncyclopediaEntry, MissionBrief*, DropPoint, Pilot, Campaign,
//    TrainingMission, IRCChannel), and the blocks live in a registry of another file (datRegistry 0x74c064), not in a
//    DataBlockManager;
//  - the console commands are dynData*, scanX*, Encyclopedia*, MissionBrief*, Campaign*, Game*, FlushPilots; the Tribes commands
//    (setMaterialProperty, exportObjectToScript, setInstantGroup, flushExportText, addExportText), the mission script resource
//    types, beginObject/endObject and exportObject are not in retail 1.000;
//  - each field has a ranking (registration order), used to write and read a block's fields to a stream (dynData*Object/ClassType).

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

static void readObjectData(StreamIO &sio, DynDataObject *dat, bool owned);

//----------------------------------------------------------------------------

static const char *getDataTypeString(void *dptr);
static const char *getDataTypeInt(void *dptr);
static const char *getDataTypeFloat(void *dptr);
static const char *getDataTypeBool(void *dptr);
static const char *getDataTypePoint3F(void *dptr);
static const char *getDataTypeColorF(void *dptr);
static void setDataTypeString(void *dptr, int argc, const char **argv);
static void setDataTypeCaseString(void *dptr, int argc, const char **argv);
static void setDataTypeInt(void *dptr, int argc, const char **argv);
static void setDataTypeFloat(void *dptr, int argc, const char **argv);
static void setDataTypeBool(void *dptr, int argc, const char **argv);
static void setDataTypePoint3F(void *dptr, int argc, const char **argv);
static void setDataTypeColorF(void *dptr, int argc, const char **argv);

// reconstruction (retail 1.000, 0x6e74f0): the stream format version written by dynDataWriteClassType (2); name a guess (0.4).
static int dynDataVersion = 2;
static DynamicDataPlugin::DataBlockClass *classes = NULL;    // 0x6e74f4

//----------------------------------------------------------------------------

DynamicDataPlugin::DynamicDataPlugin()
{
   classes = NULL;
   curClass = NULL;
   curRanking = -1;
}

DynamicDataPlugin::~DynamicDataPlugin()
{
   while(classes)
   {
      DataBlockClass *next = classes->nextClass;
      delete [] classes->fieldTable;
      delete classes;
      classes = next;
   }
   classes = NULL;
   delete curClass;
}

// init is called when the plugin is added to the game
void DynamicDataPlugin::init()
{
   Parent::init();
   console->printf("DynamicDataPlugin");
   console->addCommand(0, "dynDataWriteObject", this);
   console->addCommand(1, "dynDataReadObject", this);
   console->addCommand(2, "dynDataWriteClassType", this);
   console->addCommand(3, "dynDataReadClassType", this);
   console->addCommand(4, "scanXLoad", this);
   console->addCommand(5, "scanXWrite", this);
   console->addCommand(6, "scanXFlush", this);
   console->addCommand(7, "scanXEcho", this);
   console->addCommand(8, "EncyclopediaLoad", this);
   console->addCommand(9, "EncyclopediaWrite", this);
   console->addCommand(10, "EncyclopediaFlush", this);
   console->addCommand(11, "EncyclopediaEcho", this);
   console->addCommand(12, "MissionBriefLoad", this);
   console->addCommand(13, "MissionBriefFlush", this);
   console->addCommand(14, "MissionBriefEcho", this);
   // reconstruction (retail 1.000, 0x54f320): no command 15
   console->addCommand(16, "CampaignLoad", this);
   console->addCommand(17, "CampaignEcho", this);
   console->addCommand(18, "GameLoad", this);
   console->addCommand(19, "GameSave", this);
   console->addCommand(20, "GameSetSquadMate", this);
   console->addCommand(21, "GameSetVehicle", this);
   console->addCommand(22, "FlushPilots", this);
   Console->addDataManager(this);

   dataFieldManager.registerType(TypeString, sizeof(const char *), getDataTypeString, setDataTypeString);
   dataFieldManager.registerType(TypeCaseString, sizeof(const char *), getDataTypeString, setDataTypeCaseString);
   dataFieldManager.registerType(TypeInt, sizeof(int), getDataTypeInt,  setDataTypeInt);
   dataFieldManager.registerType(TypeFloat, sizeof(float), getDataTypeFloat,  setDataTypeFloat);
   dataFieldManager.registerType(TypeBool, sizeof(bool), getDataTypeBool,  setDataTypeBool);
   dataFieldManager.registerType(TypePoint3F, sizeof(Point3F), getDataTypePoint3F,  setDataTypePoint3F);
   dataFieldManager.registerType(TypeColorF, sizeof(ColorF), getDataTypeColorF,  setDataTypeColorF);
   Persistent::AbstractTaggedClass::initPersistFields();

   // reconstruction (retail 1.000, 0x54f5e7-0x5500bf): the field offsets as retail has them (the classes are declared in other
   // Starsiege-only files; dbm types 0-8 are the datRegistry lists)
   registerClassBegin("ScanXEntry", NULL, 0);
   registerData("shortTxt", 0, 0xc, 1);
   registerData("longTxt", 0, 0x10, 1);
   registerData("date", 2, 0x24, 1);
   registerData("type", 2, 0x28, 1);
   registerClassEnd();

   registerClassBegin("EncyclopediaEntry", NULL, 1);
   registerData("timeLineTxt", 0, 0xc, 1);
   registerData("eventRichTxt", 0, 0x20, 1);
   registerData("date", 2, 0x24, 1);
   registerClassEnd();

   registerClassBegin("MissionBriefObjective", NULL, 2);
   registerData("isPrimary", 4, 0x1c, 1);
   registerData("status", 0, 0x18, 1);
   registerData("shortTxt", 0, 0xc, 1);
   registerData("longTxt", 0, 0x10, 1);
   registerData("bmpName", 0, 0x14, 1);
   registerClassEnd();

   registerClassBegin("MissionBriefInfo", NULL, 3);
   registerData("campaign", 0, 0x18, 1);
   registerData("title", 0, 0xc, 1);
   registerData("planet", 0, 0x10, 1);
   registerData("location", 0, 0x14, 1);
   registerData("shortDesc", 0, 0x1c, 1);
   registerData("longDescRichText", 0, 0x20, 1);
   registerData("successDescRichText", 0, 0x24, 1);
   registerData("failDescRichText", 0, 0x28, 1);
   registerData("media", 0, 0x30, 1);
   registerData("successWavFile", 0, 0x2c, 1);
   registerData("nextMission", 0, 0x38, 1);
   registerData("endCinematicRec", 0, 0x40, 1);
   registerData("endCinematicSmk", 0, 0x44, 1);
   registerData("preDebriefRec", 0, 0x50, 1);
   registerData("dateOnMissionEnd", 2, 0x34, 1);
   registerData("soundVol", 0, 0x48, 1);
   registerData("scrambleNextMission", 4, 0x3c, 1);
   registerData("allowSalvage", 4, 0x4c, 1);
   registerClassEnd();

   registerClassBegin("DropPoint", NULL, 6);
   registerData("name", 0, 0xc, 1);
   registerData("desc", 0, 0x10, 1);
   registerClassEnd();

   registerClassBegin("Pilot", NULL, 4);
   registerData("id", 2, 0xc, 1);
   registerData("name", 0, 0x20, 1);
   registerData("headMedia", 0, 0x24, 1);
   registerData("race", 0, 0x28, 1);
   registerData("personality", 0, 0x1c, 1);
   registerData("bioRichText", 0, 0x2c, 1);
   registerData("combatDrops", 2, 0x14, 1);
   registerData("kills", 2, 0x18, 1);
   registerData("generic", 4, 0x30, 1);
   registerData("isGenericReservoir", 4, 0x31, 1);
   registerData("birthDate", 0, 0x118, 1);
   registerData("age", 0, 0x11c, 1);
   registerData("planetOfBirth", 0, 0x120, 1);
   registerData("assessment", 0, 0x124, 1);
   registerData("occupation", 0, 0x128, 1);
   registerData("affiliation", 0, 0x12c, 1);
   registerData("primaryRedactorConcern", 0, 0x130, 1);
   registerData("callsign", 0, 0x134, 1);
   registerData("skill", 3, 0xf0, 1);
   registerData("accuracy", 3, 0xf4, 1);
   registerData("aggressiveness", 3, 0xf8, 1);
   registerData("activateDist", 3, 0xfc, 1);
   registerData("deactivateBuff", 3, 0x100, 1);
   registerData("targetFreq", 3, 0x104, 1);
   registerData("trackFreq", 3, 0x108, 1);
   registerData("fireFreq", 3, 0x10c, 1);
   registerData("LOSFreq", 3, 0x110, 1);
   registerData("orderFreq", 3, 0x114, 1);
   registerData("soundVolName", 0, 0x34, 1);
   registerData("CR1", 0, 0x3c, 1);
   registerData("CR2", 0, 0x40, 1);
   registerData("GN1", 0, 0x44, 1);
   registerData("GN2", 0, 0x48, 1);
   registerData("GN3", 0, 0x4c, 1);
   registerData("GN4", 0, 0x50, 1);
   registerData("AT1", 0, 0x54, 1);
   registerData("AT2", 0, 0x58, 1);
   registerData("GD1", 0, 0x5c, 1);
   registerData("GD2", 0, 0x60, 1);
   registerData("FM1", 0, 0x64, 1);
   registerData("FM2", 0, 0x68, 1);
   registerData("RE1", 0, 0x6c, 1);
   registerData("RE2", 0, 0x70, 1);
   registerData("GO1", 0, 0x74, 1);
   registerData("GO2", 0, 0x78, 1);
   registerData("AW1", 0, 0x7c, 1);
   registerData("HF1", 0, 0x80, 1);
   registerData("FW1", 0, 0x84, 1);
   registerData("FW2", 0, 0x88, 1);
   registerData("SD1", 0, 0x8c, 1);
   registerData("SU1", 0, 0x90, 1);
   registerData("CC1", 0, 0x94, 1);
   registerData("CC2", 0, 0x98, 1);
   registerData("CC3", 0, 0x9c, 1);
   registerData("CC4", 0, 0xa0, 1);
   registerData("VB1", 0, 0xa4, 1);
   registerData("VB2", 0, 0xa8, 1);
   registerData("VD1", 0, 0xac, 1);
   registerData("VD2", 0, 0xb0, 1);
   registerData("HT1", 0, 0xb4, 1);
   registerData("TS1", 0, 0xb8, 1);
   registerData("TD1", 0, 0xbc, 1);
   registerData("TD2", 0, 0xc0, 1);
   registerData("FU1", 0, 0xc4, 1);
   registerData("FU2", 0, 0xc8, 1);
   registerData("WT1", 0, 0xcc, 1);
   registerData("GC1", 0, 0xd0, 1);
   registerData("GC2", 0, 0xd4, 1);
   registerData("GC3", 0, 0xd8, 1);
   registerData("GC4", 0, 0xdc, 1);
   registerData("AM1", 0, 0xe0, 1);
   registerData("AM2", 0, 0xe4, 1);
   registerData("VI1", 0, 0xe8, 1);
   registerData("DC1", 0, 0xec, 1);
   registerClassEnd();

   registerClassBegin("Campaign", NULL, 5);
   registerData("name", 0, 0x10, 1);
   registerData("usePlanetInv", 4, 0x14, 1);
   registerData("scanX", 0, 0x18, 1);
   registerData("encyclopedia", 0, 0x1c, 1);
   registerData("curMission", 0, 0x20, 1);
   registerData("curDate", 2, 0xfe78, 1);
   registerData("techLevel", 2, 0xfe7c, 1);
   registerData("playerTeam", 0, 0xfe88, 1);
   registerData("playerRace", 0, 0xfe8c, 1);
   registerData("cinematicRec", 0, 0x24, 1);
   registerData("cinematicSmk", 0, 0x28, 1);
   registerData("campaignEndSmk", 0, 0x2c, 1);
   registerClassEnd();

   registerClassBegin("TrainingMission", NULL, 7);
   registerData("desc", 0, 0x10, 1);
   registerData("name", 0, 0xc, 1);
   registerData("bmp", 0, 0x14, 1);
   registerData("playerVeh", 0, 0x18, 1);
   registerData("squadMate1", 0, 0x1c, 1);
   registerData("squadMateVeh1", 0, 0x28, 1);
   registerData("squadMate2", 0, 0x20, 1);
   registerData("squadMateVeh2", 0, 0x2c, 1);
   registerData("squadMate3", 0, 0x24, 1);
   registerData("squadMateVeh3", 0, 0x30, 1);
   registerClassEnd();

   registerClassBegin("IRCChannel", NULL, 8);
   registerData("name", 0, 0xc, 1);
   registerData("topic", 0, 0x10, 1);
   registerClassEnd();

}

//----------------------------------------------------------------------------

const char *DynamicDataPlugin::consoleCallback(CMDConsole*,int id,int argc,const char *argv[])
{
   switch(id)
   {
      case 0:
         if(argc != 3)
         {
            console->printf("dynDataWriteObject(<objectName>, <fileName>);");
            return "False";
         }
         else
         {
            FileWStream sio(argv[2]);
            writeObject(sio, argv[1]);
            sio.close();
            return "True";
         }
      case 1:
         if(argc != 3)
         {
            console->printf("dynDataReadObject(<objectName>, <fileName>);");
            return "False";
         }
         else
         {
            FileRStream sio(argv[2]);
            readObject(sio, argv[1]);
            sio.close();
            return "True";
         }
      case 2:
         if(argc != 3)
         {
            console->printf("dynDataWriteClassType(className, <fileName>);");
            return "False";
         }
         else
         {
            DataBlockClass *walk = classes;
            while(walk)
            {
               if(!stricmp(walk->className, argv[1]))
                  break;
               walk = walk->nextClass;
            }
            if(!walk)
            {
               console->printf("could not find class type: %s", argv[1]);
               return "False";
            }
            FileWStream sio(argv[2]);
            writeClassType(sio, walk->dbmClass);
            sio.close();
            return "True";
         }
      case 3:
         if(argc != 2)
         {
            console->printf("dynDataReadClassType(<fileName>);");
            return "False";
         }
         else
         {
            FileRStream sio(argv[1]);
            readClassType(sio);
            sio.close();
            return "True";
         }
      case 4:
         if(argc != 2)
         {
            console->printf("scanXLoad(<filename>)");
            return "False";
         }
         scanXLoad(argv[1]);
         return "True";
      case 5:
         if(argc != 2)
         {
            console->printf("scanXWrite(<dest filename>");
            return "False";
         }
         scanXWrite(argv[1], 0x251df, 0x95, 0x10);
         return "True";
      case 6:
         if(argc != 1)
         {
            console->printf("scanXFlush()");
            return "False";
         }
         scanXFlush();
         return "True";
      case 7:
         if(argc != 1)
         {
            console->printf("scanXEcho()");
            return "False";
         }
         scanXEcho();
         return "True";
      case 8:
         if(argc != 2)
         {
            console->printf("EncyclopediaLoad(<filename>)");
            return "False";
         }
         encyclopediaLoad(argv[1]);
         return "True";
      case 9:
         if(argc != 2)
         {
            console->printf("encyclopediaWrite(<dest filename>");
            return "False";
         }
         encyclopediaWrite(argv[1], 0x251df, 0x85, 8);
         return "True";
      case 10:
         if(argc != 1)
         {
            console->printf("EncyclopediaFlush()");
            return "False";
         }
         encyclopediaFlush();
         return "True";
      case 11:
         if(argc != 1)
         {
            console->printf("EncyclopediaEcho()");
            return "False";
         }
         encyclopediaEcho();
         return "True";
      case 12:
         if(argc != 1)
         {
            console->printf("MissionBriefLoad()");
            return "False";
         }
         missionBriefLoad();
         return "True";
      case 13:
         if(argc != 1)
         {
            console->printf("MissionBriefFlush()");
            return "False";
         }
         missionBriefFlush();
         return "True";
      case 14:
         if(argc != 1)
         {
            console->printf("MissionBriefEcho()");
            return "False";
         }
         missionBriefEcho();
         return "True";
      case 16:
         if(argc != 3)
         {
            console->printf("CampaignLoad(<campaign>,<playerName>)");
            return "False";
         }
         gSaveGame.loadCampaign(argv[1], argv[2], "", "", "", false);
         return "True";
      case 17:
         if(argc != 1)
         {
            console->printf("CampaignEcho()");
            return "False";
         }
         gSaveGame.dump();
         return "True";
      // reconstruction (retail 1.000, 0x5505ac): GameSave (19) comes before GameLoad (18) in the source (its strings are first)
      case 19:
         if(argc != 2)
         {
            console->printf("gameSave(<filename>)");
            return "False";
         }
         if(!gSaveGame.saveToFile(argv[1]))
         {
            Console->printf("Could not save game.  Write protected?");
            return "False";
         }
         return "True";
      case 18:
         if(argc != 2)
         {
            console->printf("gameLoad(<filename>)");
            return "False";
         }
         if(!gSaveGame.loadFromFile(argv[1]))
         {
            Console->printf("Could not load game.");
            return "False";
         }
         if(!gSaveGame.installCampaign())
         {
            Console->printf("Could not install campaign.");
            return "False";
         }
         return "True";
      case 20:
         if(argc != 3)
         {
            console->printf("gameSetSquadMate(<1-3>, <name of pilot>)");
            return "False";
         }
         gSaveGame.selectPilotByName(atoi(argv[1]), argv[2]);
         return "True";
      case 21:
         if(argc != 3)
         {
            console->printf("gameSetVehicle(<0-3>, <*.fvh or *.veh>)");
            console->printf("  0 => player, 1-3 => squadmate");
            return "False";
         }
         gSaveGame.loadSlotFile(manager, atoi(argv[1]), argv[2]);
         return "True";
      case 22:
         if(argc != 1)
         {
            console->printf("FlushPilots()");
            return "False";
         }
         datRegistry.deleteList(4);
         return "True";
   }
   return "False";
}

//----------------------------------------------------------------------------

// reconstruction (retail 1.000, 0x550760): no AssertFatal; curRanking reset to -1 and raised to the superclass's highest ranking.
void DynamicDataPlugin::registerClassBegin(const char *className, const char *superClassName, int dbmType)
{
   curClass = new DataBlockClass;
   curClass->className = stringTable.insert(className);
   curClass->dbmClass = dbmType;
   curRanking = -1;
   if(superClassName)
   {
      superClassName = stringTable.insert(superClassName);
      DataBlockClass *walk = classes;
      while(walk)
      {
         if(walk->className == superClassName)
            break;
         walk = walk->nextClass;
      }
      int i;
      for(i = 0; i < walk->fieldTableSize; i++)
      {
         if(walk->fieldTable[i].fieldName)
         {
            tempFields.push_back(walk->fieldTable[i]);
            if(walk->fieldTable[i].ranking > curRanking)
               curRanking = walk->fieldTable[i].ranking;
         }
      }
   }
}

void DynamicDataPlugin::registerClassEnd()
{
   curClass->nextClass = classes;
   classes = curClass;

   int size = tempFields.size() * 2 + 1;
   curClass->fieldTable = new Field[size];
   int i;
   curClass->fieldTableSize = size;
   for(i = 0; i < size; i++)
   {
      curClass->fieldTable[i].fieldName = NULL;
      curClass->fieldTable[i].ranking = -1;
   }
   for(i = 0; i < tempFields.size(); i++) {
      int startIndex = (((DWORD) tempFields[i].fieldName) >> 2) % size;
      while(curClass->fieldTable[startIndex].fieldName) {
         startIndex++;
         if(startIndex >= size)
            startIndex = 0;
      }
      curClass->fieldTable[startIndex] = tempFields[i];
   }
   curClass = NULL;
   tempFields.setSize(0);
}

//----------------------------------------------------------------------------

void DynamicDataPlugin::registerData(const char *fieldName, int type, int offset, int elementCount)
{
   Field temp;
   temp.fieldName = stringTable.insert(fieldName);
   temp.type = type;
   temp.elementCount = elementCount;
   temp.offset = offset;
   temp.ranking = ++curRanking;
   tempFields.push_back(temp);
}

//----------------------------------------------------------------------------

// reconstruction (retail 1.000, 0x5509a0): no DataBlockManager lookup; the block is created in datRegistry.
void DynamicDataPlugin::declareDataBlock(StringTableEntry className, StringTableEntry objectName)
{
   DataBlockClass *temp = classes;
   while(temp) {
      if(temp->className == className)
         break;
      temp = temp->nextClass;
   }
   if(!temp) {
      Console->printf("Unknown class %s", className);
      return;
   }

   datRegistry_createBlock(&datRegistry, objectName, temp->dbmClass, (void *) temp);
}

// reconstruction (retail 1.000, 0x5509e0): the array name is built first (512 B buffer, Tribes a static 256 B one), the object is
// only looked up for a non-NULL name, and a missing block or field prints a message.
const char *DynamicDataPlugin::getDataField(StringTableEntry objectName, StringTableEntry slotName, const char *array)
{
   const char *field;
   if(!array)
      field = slotName;
   else
   {
      char buf[512];
      strcpy(buf, slotName);
      strcat(buf, array);
      field = stringTable.insert(buf);
   }
   if(objectName)
   {
      SimObject *obj = manager->findObject(objectName);
      if(obj)
         return obj->getFieldValue(field);
   }
   DynDataObject *dat = datRegistry_find(&datRegistry, objectName);
   if(!dat)
   {
      Console->printf("Could not locate object: %s", objectName);
      return "False";
   }
   DataBlockClass *cls = dat->pluginClass;
   if(!cls)
      return "False";
   int startIndex = (((DWORD) slotName) >> 2) % cls->fieldTableSize;
   while(cls->fieldTable[startIndex].fieldName != slotName)
   {
      if(!cls->fieldTable[startIndex].fieldName) {
         Console->printf("object: \"%s\" does not have a field: \"%s\"", objectName, slotName);
         return "False"; // no such field
      }
      startIndex++;
      if(startIndex >= cls->fieldTableSize)
         startIndex = 0;
   }
   int array1 = array ? atoi(array) : -1;
   Field &fld = cls->fieldTable[startIndex];
   if(array1 == -1 && fld.elementCount == 1)
      return dataFieldManager.getData(fld.type, (void *) (DWORD(dat) + fld.offset), 0);
   if(array1 >= 0 && array1 < fld.elementCount)
      return dataFieldManager.getData(fld.type, (void *) (DWORD(dat) + fld.offset), array1);
   return "False";
}

void DynamicDataPlugin::setDataField(StringTableEntry objectName, StringTableEntry slotName, const char *array, int argc, const char **argv)
{
   const char *field;
   if(!array)
      field = slotName;
   else
   {
      char buf[512];
      strcpy(buf, slotName);
      strcat(buf, array);
      field = stringTable.insert(buf);
   }
   if(objectName)
   {
      SimObject *obj = manager->findObject(objectName);
      if(obj)
      {
         obj->setFieldValue(field, argv[0]);
         return;
      }
   }
   DynDataObject *dat = datRegistry_find(&datRegistry, objectName);
   if(!dat)
   {
      Console->printf("Could not locate object: %s", objectName);
      return;
   }
   DataBlockClass *cls = dat->pluginClass;
   if(!cls)
      return;
   int startIndex = (((DWORD) slotName) >> 2) % cls->fieldTableSize;
   while(cls->fieldTable[startIndex].fieldName != slotName)
   {
      if(!cls->fieldTable[startIndex].fieldName) {
         Console->printf("object: \"%s\" does not have a field: \"%s\"", objectName, slotName);
         return; // no such field
      }
      startIndex++;
      if(startIndex >= cls->fieldTableSize)
         startIndex = 0;
   }
   dat->owned = false;      // reconstruction (retail 1.000, 0x550cb2): a set clears the byte at +0 of the block
   Field *fld = &cls->fieldTable[startIndex];
   int array1 = array ? atoi(array) : -1;

   if(array1 == -1 && fld->elementCount == 1)
      dataFieldManager.setData(fld->type, (void *) (DWORD(dat) + fld->offset), 0, argc, argv);
   else if(array1 >= 0 && array1 < fld->elementCount && fld->elementCount > 1)
      dataFieldManager.setData(fld->type, (void *) (DWORD(dat) + fld->offset), array1, argc, argv);
   else if(array1 == -1 && fld->elementCount == argc)
   {
      int i;
      for(i = 0; i < argc;i++)
         dataFieldManager.setData(fld->type, (void *) (DWORD(dat) + fld->offset), i, 1, argv + i);
   }
   else
      Console->printf("setDataField: array set access out of range.");
}

//----------------------------------------------------------------------------
// reconstruction (retail 1.000, 0x550d94-0x551468): writing and reading data blocks to a stream, field by field in ranking order.

void DynamicDataPlugin::writeObject(StreamIO &sio, const char *objectName)
{
   DynDataObject *dat = datRegistry_find(&datRegistry, objectName);
   if(!dat)
   {
      Console->printf("Could not locate object: %s", objectName);
      return;
   }
   DataBlockClass *cls = dat->pluginClass;
   if(!cls)
      return;
   int ranking = 0;
   for(;;)
   {
      int i;
      for(i = 0; i < cls->fieldTableSize; i++)
         if(cls->fieldTable[i].ranking == ranking)
            break;
      if(i == cls->fieldTableSize)
         break;
      ranking++;
      switch(cls->fieldTable[i].type)
      {
         case TypeString:
         case TypeCaseString:
         {
            const char **str = (const char **) (DWORD(dat) + cls->fieldTable[i].offset);
            if(*str)
            {
               int len = strlen(*str) + 1;
               sio.write(sizeof(int), &len);
               sio.write(len, *str);
            }
            else
               sio.write(sizeof(int), NULL);
            break;
         }
         case TypeInt:
            sio.write(sizeof(int), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeFloat:
            sio.write(sizeof(float), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeBool:
            sio.write(sizeof(bool), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypePoint3F:
            sio.write(sizeof(Point3F), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeColorF:
            sio.write(sizeof(ColorF), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
      }
   }
}

void DynamicDataPlugin::readObject(StreamIO &sio, const char *objectName)
{
   DynDataObject *dat = datRegistry_find(&datRegistry, objectName);
   if(!dat)
   {
      Console->printf("Could not locate object: %s", objectName);
      return;
   }
   readObjectData(sio, dat, false);
}

// reconstruction (retail 1.000, 0x550f8c): a file static (stream in eax, object in edx, flag in cl); name a guess (0.4).
// Still differs from retail in register choice only (548 B, same size): retail keeps str in ebx and buf in edi, this copy the
// other way round; declaration order, scopes, a void* temporary (that one gave the right size) and pointer types were tried.
static void readObjectData(StreamIO &sio, DynDataObject *dat, bool owned)
{
   DynamicDataPlugin::DataBlockClass *cls = dat->pluginClass;
   if(!cls)
      return;
   dat->owned = owned;
   int ranking = 0;
   for(;;)
   {
      int i;
      for(i = 0; i < cls->fieldTableSize; i++)
         if(cls->fieldTable[i].ranking == ranking)
            break;
      if(i == cls->fieldTableSize)
         break;
      ranking++;
      switch(cls->fieldTable[i].type)
      {
         case TypeString:
         case TypeCaseString:
         {
            int len;
            sio.read(sizeof(int), &len);
            char *buf;
            void *dptr = (void *) (DWORD(dat) + cls->fieldTable[i].offset);
            const char **str = (const char **) dptr;
            if(len)
            {
               buf = new char[len];
               sio.read(len, buf);
               if(owned)
                  *str = buf;
               else
               {
                  *str = stringTable.insert(buf);
                  delete [] buf;
               }
            }
            else if(owned)
            {
               buf = new char[1];
               *str = buf;
               buf[0] = 0;
            }
            else
               *str = stringTable.insert("");
            break;
         }
         case TypeInt:
            sio.read(sizeof(int), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeFloat:
            sio.read(sizeof(float), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeBool:
            sio.read(sizeof(bool), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypePoint3F:
            sio.read(sizeof(Point3F), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
         case TypeColorF:
            sio.read(sizeof(ColorF), (void *) (DWORD(dat) + cls->fieldTable[i].offset));
            break;
      }
   }
}

void DynamicDataPlugin::writeClassType(StreamIO &sio, int type)
{
   Vector<DatEntry> &list = datRegistry.lists[type];
   sio.write(dynDataVersion);
   sio.write(type);
   sio.write(list.size());
   for(int i = 0; i < list.size(); i++)
   {
      sio.writeString((const char *) list[i].id);
      writeObject(sio, (const char *) list[i].id);
   }
}

void DynamicDataPlugin::readClassType(StreamIO &sio)
{
   int version;
   sio.read(&version);
   if(version != dynDataVersion)
   {
      Console->printf("Stopping dynDataReadClassType: file has invalid version");
      return;
   }
   int type;
   sio.read(&type);
   DataBlockClass *walk = classes;
   while(walk)
   {
      if(walk->dbmClass == type)
         break;
      walk = walk->nextClass;
   }
   if(!walk)
   {
      Console->printf("stopping dynDataReadClassType, unknown type");
      return;
   }
   int count;
   sio.read(&count);
   for(int i = 0; i < count; i++)
   {
      char name[260];   // reconstruction (retail 1.000, 0x551203/0x55133c): frame 4 B larger than char[256]; size a guess (or one more unused local)
      sio.readString(name);
      StringTableEntry objectName = stringTable.insert(name);
      DynDataObject *dat = datRegistry_find(&datRegistry, objectName);
      if(dat && dat->type != type)
      {
         console->printf("stopping dynDataReadClassType: could not load %s, object of different type already exists", objectName);
         return;
      }
      if(!dat)
         datRegistry_createBlock(&datRegistry, objectName, type, walk);
      readObject(sio, objectName);
   }
}

// reconstruction (retail 1.000, 0x551338): a reader of a whole class-type stream into new objects (owned strings), appended to a
// list; nothing in retail calls it (name a guess, 0.3).
static bool readClassObjects(StreamIO &sio, Vector<DynDataObject *> &list)
{
   int version;
   sio.read(&version);
   if(version != dynDataVersion)
   {
      Console->printf("Stopping dynDataReadClassType: file has invalid version");
      return false;
   }
   int type;
   sio.read(&type);
   DynamicDataPlugin::DataBlockClass *walk = classes;
   while(walk)
   {
      if(walk->dbmClass == type)
         break;
      walk = walk->nextClass;
   }
   if(!walk)
   {
      Console->printf("stopping dynDataReadClassType, unknown type");
      return false;
   }
   int count;
   sio.read(&count);
   for(int i = 0; i < count; i++)
   {
      char name[260];   // reconstruction (retail 1.000, 0x551203/0x55133c): frame 4 B larger than char[256]; size a guess (or one more unused local)
      sio.readString(name);
      DynDataObject *dat = datRegistry_newObject(&datRegistry, type);
      if(!dat)
      {
         Console->printf("stopping dynDataReadClassType: could not create data block type");
         return false;
      }
      dat->pluginClass = walk;
      dat->type = type;
      readObjectData(sio, dat, true);
      list.push_back(dat);
   }
   return true;
}

//----------------------------------------------------------------------------

// reconstruction (retail 1.000, 0x74bc64): 1024 bytes (Tribes: 4096)
static char returnBuffer[1024];

static const char *getDataTypeString(void *dptr)
{
   return *((const char **)(dptr));
}

// reconstruction (retail 1.000, 0x55146c): TypeString inserts case-sensitive too (Tribes: stringTable.insert(argv[0]))
static void setDataTypeString(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((const char **) dptr) = stringTable.insert(argv[0], true);
   else
      Console->printf("Cannot set multiple args to a single string.");
}

static void setDataTypeCaseString(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((const char **) dptr) = stringTable.insert(argv[0], true);
   else
      Console->printf("Cannot set multiple args to a single string.");
}

//----------------------------------------------------------------------------

static const char *getDataTypeInt(void *dptr)
{
   sprintf(returnBuffer, "%d", *((int *) dptr) );
   return returnBuffer;
}

static void setDataTypeInt(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((int *) dptr) = atoi(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single int.");
}

static const char *getDataTypeFloat(void *dptr)
{
   sprintf(returnBuffer, "%g", *((float *) dptr) );
   return returnBuffer;
}

static void setDataTypeFloat(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((float *) dptr) = atof(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single float.");
}

static const char *getDataTypeBool(void *dptr)
{
   return *((bool *) dptr) ? "True" : "False";
}

static void setDataTypeBool(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((bool *) dptr) = CMDConsole::getBool(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single float.");
}

//----------------------------------------------------------------------------

static const char *getDataTypePoint3F(void *dptr)
{
   Point3F *pt = (Point3F *) dptr;
   sprintf(returnBuffer, "%g %g %g", pt->x, pt->y, pt->z);
   return returnBuffer;
}

static void setDataTypePoint3F(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      sscanf(argv[0], "%f %f %f", &((Point3F *) dptr)->x, &((Point3F *) dptr)->y, &((Point3F *) dptr)->z);
   else if(argc == 3)
      *((Point3F *) dptr) = Point3F(atof(argv[0]), atof(argv[1]), atof(argv[2]));
   else
      Console->printf("Point3F must be set as { x, y, z } or \"x y z\"");
}

//----------------------------------------------------------------------------

static const char *getDataTypeColorF(void *dptr)
{
   ColorF *pt = (ColorF *) dptr;
   sprintf(returnBuffer, "%g %g %g", pt->red, pt->green, pt->blue);
   return returnBuffer;
}

static void setDataTypeColorF(void *dptr, int argc, const char **argv)
{
   if(argc == 3)
      *((ColorF *) dptr) = ColorF(atof(argv[0]), atof(argv[1]), atof(argv[2]));
   else
      Console->printf("ColorF must be set as { red, green, blue }");
}
