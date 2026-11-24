// Reconstruction (partial file of FearDynamicDataPlugin.cpp; retail 1.000 0x551174-0x55173c: writeClassType, readClassType,
// the static readClassObjects and the data-type get/set statics). A contiguous run of the exact functions of
// FearDynamicDataPlugin.cpp (read that file for the bounds and the evidence). Its literals start on a dword (0x6e801c).
#include "FearDynamicDataPlugin_p.h"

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

const char *getDataTypeString(void *dptr)
{
   return *((const char **)(dptr));
}

// reconstruction (retail 1.000, 0x55146c): TypeString inserts case-sensitive too (Tribes: stringTable.insert(argv[0]))
void setDataTypeString(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((const char **) dptr) = stringTable.insert(argv[0], true);
   else
      Console->printf("Cannot set multiple args to a single string.");
}

void setDataTypeCaseString(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((const char **) dptr) = stringTable.insert(argv[0], true);
   else
      Console->printf("Cannot set multiple args to a single string.");
}

//----------------------------------------------------------------------------

const char *getDataTypeInt(void *dptr)
{
   sprintf(returnBuffer, "%d", *((int *) dptr) );
   return returnBuffer;
}

void setDataTypeInt(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((int *) dptr) = atoi(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single int.");
}

const char *getDataTypeFloat(void *dptr)
{
   sprintf(returnBuffer, "%g", *((float *) dptr) );
   return returnBuffer;
}

void setDataTypeFloat(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((float *) dptr) = atof(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single float.");
}

const char *getDataTypeBool(void *dptr)
{
   return *((bool *) dptr) ? "True" : "False";
}

void setDataTypeBool(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      *((bool *) dptr) = CMDConsole::getBool(argv[0]);
   else
      Console->printf("Cannot set multiple args to a single float.");
}

//----------------------------------------------------------------------------

const char *getDataTypePoint3F(void *dptr)
{
   Point3F *pt = (Point3F *) dptr;
   sprintf(returnBuffer, "%g %g %g", pt->x, pt->y, pt->z);
   return returnBuffer;
}

void setDataTypePoint3F(void *dptr, int argc, const char **argv)
{
   if(argc == 1)
      sscanf(argv[0], "%f %f %f", &((Point3F *) dptr)->x, &((Point3F *) dptr)->y, &((Point3F *) dptr)->z);
   else if(argc == 3)
      *((Point3F *) dptr) = Point3F(atof(argv[0]), atof(argv[1]), atof(argv[2]));
   else
      Console->printf("Point3F must be set as { x, y, z } or \"x y z\"");
}

//----------------------------------------------------------------------------

const char *getDataTypeColorF(void *dptr)
{
   ColorF *pt = (ColorF *) dptr;
   sprintf(returnBuffer, "%g %g %g", pt->red, pt->green, pt->blue);
   return returnBuffer;
}

void setDataTypeColorF(void *dptr, int argc, const char **argv)
{
   if(argc == 3)
      *((ColorF *) dptr) = ColorF(atof(argv[0]), atof(argv[1]), atof(argv[2]));
   else
      Console->printf("ColorF must be set as { red, green, blue }");
}

