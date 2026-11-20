// Reconstruction (partial file p2, Starsiege-only). Retail 1.000 0x554bc4-0x555574: SaveGame::Campaign (7 functions).
// File bounds: the 1999 SaveGame file (see SaveGame_p1.cpp); this part has no string literal of its own.
// The part ends at 0x555574, the SaveGame constructor, for two reasons. (1) That constructor calls the Vector<T> constructors
// (0x5573ec, 0x5574d0): Borland emits those template instances at the end of the 1999 file's code, so an object that contains
// them makes the delinker take the whole range up to them (0x554bc4-0x5574e9) as swapped. (2) The functions after it use literals,
// and those cannot be cut cleanly: the literal run 0x6e8691-0x6e8867 of 0x555634-0x555c40 starts one byte past a dword
// (0x6e8690 ends the strings ".dtb" ... "%08d." that the code before 0x553718 uses), and the initialised table at 0x6e864c (used by
// Campaign::clear) is separated from the others by those strings. The table stays in the delinked data (an extern here).
// All names are guesses (see SaveGame.h). 0x555574-0x555cb8 are in SaveGame_p2b.cpp (compiled and compared, not swapped).
#include "SaveGame.h"
#include <string.h>

// 0x554bc4: the base (header), the array of ten inventories and the two extra ones are constructed by the compiler.
Campaign::Campaign()
{
   clear();
}

// 0x554c18
void Campaign::clear()
{
   str0c = 0;
   str10 = 0;
   flag14 = false;
   str18 = 0;
   str1c = 0;
   str20 = 0;
   flag30 = false;
   intfe78 = 0;
   intfe74 = 0;
   intfe7c = 1;
   strfe88 = 0;
   strfe8c = 0;
   str24 = 0;
   str28 = 0;
   str2c = 0;
   flagfe80 = false;
   for (int i = 0; i < 10; i++)
   {
      inventory[i].clear();
      inventory[i].name = SimTagDictionary::getString(campaignInventoryTags[i]);
   }
   intfe84 = 0;
   extraInventory1.clear();
   extraInventory2.clear();
}

// 0x554cd8
Campaign &Campaign::operator=(const Campaign &o)
{
   str0c = o.str0c;
   str10 = o.str10;
   flag14 = o.flag14;
   str18 = o.str18;
   str1c = o.str1c;
   str20 = o.str20;
   str24 = o.str24;
   str28 = o.str28;
   str2c = o.str2c;
   flag30 = o.flag30;
   int8 = o.int8;
   for (int i = 0; i < 10; i++)
      inventory[i] = o.inventory[i];
   intfe74 = o.intfe74;
   intfe78 = o.intfe78;
   intfe7c = o.intfe7c;
   flagfe80 = o.flagfe80;
   intfe84 = o.intfe84;
   strfe88 = o.strfe88;
   strfe8c = o.strfe8c;
   return *this;
}

// 0x554d9c
void Campaign::setInventoryA(const char *invName, int i, int v)
{
   StringTableEntry entry = stringTable.insert(invName);
   for (int k = 0; k < 10; k++)
      if (inventory[k].name == entry)
      {
         inventory[k].setA(i, v);
         return;
      }
}

// 0x554df0
void Campaign::setInventoryB(const char *invName, int i, int v)
{
   StringTableEntry entry = stringTable.insert(invName);
   for (int k = 0; k < 10; k++)
      if (inventory[k].name == entry)
      {
         inventory[k].setB(i, v);
         return;
      }
}

// 0x554e44: strings as an int length (strlen + 1, 0 for none) and the bytes
bool Campaign::write(StreamIO *os)
{
   int len;
   len = (str0c && *str0c) ? strlen(str0c) + 1 : 0;
   os->write(len);
   os->write(len, str0c);
   len = (str10 && *str10) ? strlen(str10) + 1 : 0;
   os->write(len);
   os->write(len, str10);
   len = (str18 && *str18) ? strlen(str18) + 1 : 0;
   os->write(len);
   os->write(len, str18);
   len = (str1c && *str1c) ? strlen(str1c) + 1 : 0;
   os->write(len);
   os->write(len, str1c);
   len = (str20 && *str20) ? strlen(str20) + 1 : 0;
   os->write(len);
   os->write(len, str20);
   os->write(flag30);
   len = (str24 && *str24) ? strlen(str24) + 1 : 0;
   os->write(len);
   os->write(len, str24);
   len = (str28 && *str28) ? strlen(str28) + 1 : 0;
   os->write(len);
   os->write(len, str28);
   len = (str2c && *str2c) ? strlen(str2c) + 1 : 0;
   os->write(len);
   os->write(len, str2c);
   os->write(flag14);
   os->write(10);
   for (int i = 0; i < 10; i++)
      if (!inventory[i].write(os))
         return false;
   os->write(intfe78);
   os->write(intfe74);
   os->write(intfe7c);
   len = (strfe88 && *strfe88) ? strlen(strfe88) + 1 : 0;
   os->write(len);
   os->write(len, strfe88);
   len = (strfe8c && *strfe8c) ? strlen(strfe8c) + 1 : 0;
   os->write(len);
   os->write(len, strfe8c);
   return os->getStatus() == STRM_OK;
}

// 0x55519c: every string length is checked against the 1024-byte buffer
bool Campaign::read(StreamIO *is)
{
   char buf[1024];
   int len;
   clear();
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str0c = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str10 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str18 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str1c = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str20 = stringTable.insert(buf);
   }
   is->read(&flag30);
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str24 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str28 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      str2c = stringTable.insert(buf);
   }
   is->read(&flag14);
   is->read(&len);
   if (len != 10)
      return false;
   for (int i = 0; i < 10; i++)
      if (!inventory[i].read(is))
         return false;
   is->read(&intfe78);
   is->read(&intfe74);
   is->read(&intfe7c);
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      strfe88 = stringTable.insert(buf);
   }
   is->read(&len);
   if (len > 1024)
      return false;
   if (len)
   {
      is->read(len, buf);
      strfe8c = stringTable.insert(buf);
   }
   return is->getStatus() == STRM_OK;
}
