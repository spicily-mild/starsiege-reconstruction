// Reconstruction (retail 1.000), Starsiege-only, PART 2 of joinDelegate.cpp (retail 0x535574-0x535b58: AddressBook::add, remove, clearAll, clearList,
// find; 1,508 B, no literal data). Bounds, layout and names: joinDelegate.cpp, joinDelegate_p.h.
#include <string.h>
#include <stdio.h>
#include "joinDelegate_p.h"

// 0x535574: adds an address (or, when it is known, renames it and optionally sets its favorite flag) (name GUESS 0.4)
bool SimGui::AddressBook::add(const char *name, const char *address, bool favorite, bool setFavorite)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return false;
   Entry *found = find(address);
   if (found)
   {
      delete [] found->name;
      found->name = name ? strnew(name) : 0;
      if (setFavorite)
         found->favorite = favorite;
      return true;
   }
   else
   {
      Entry e;
      e.name = name ? strnew(name) : 0;
      e.address = strnew(address);
      e.favorite = favorite;
      switch (kind)
      {
         case IP: ip.push_back(e); break;
         case Modem: modem.push_back(e); break;
         case IPX: ipx.push_back(e); break;
      }
   }
   return true;
}

// 0x53576c: removes the entry with this address (name GUESS 0.4)
void SimGui::AddressBook::remove(const char *address)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return;
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
            if (strcmp(address, ip[i].address) == 0)
            {
               delete [] ip[i].address;
               delete [] ip[i].name;
               ip.erase(i);
               return;
            }
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
            if (strcmp(address, modem[i].address) == 0)
            {
               delete [] modem[i].address;
               delete [] modem[i].name;
               modem.erase(i);
               return;
            }
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
            if (strcmp(address, ipx[i].address) == 0)
            {
               delete [] ipx[i].address;
               delete [] ipx[i].name;
               ipx.erase(i);
               return;
            }
         break;
   }
}

// 0x535970 (name GUESS 0.4)
void SimGui::AddressBook::clearAll()
{
   clearList(IP);
   clearList(IPX);
   clearList(Modem);
}

// 0x535998 (name GUESS 0.4)
void SimGui::AddressBook::clearList(int kind)
{
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
         {
            delete [] ip[i].address;
            delete [] ip[i].name;
         }
         ip.clear();
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
         {
            delete [] modem[i].address;
            delete [] modem[i].name;
         }
         modem.clear();
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
         {
            delete [] ipx[i].address;
            delete [] ipx[i].name;
         }
         ipx.clear();
         break;
   }
}

// 0x535a44: the entry with this address, or NULL (name GUESS 0.4)
SimGui::AddressBook::Entry *SimGui::AddressBook::find(const char *address)
{
   int kind = getKind(address);
   if (kind == Unknown || kind == 2)
      return 0;
   int i;
   switch (kind)
   {
      case IP:
         for (i = 0; i < ip.size(); i++)
            if (strcmp(address, ip[i].address) == 0)
               return &ip[i];
         break;
      case Modem:
         for (i = 0; i < modem.size(); i++)
            if (strcmp(address, modem[i].address) == 0)
               return &modem[i];
         break;
      case IPX:
         for (i = 0; i < ipx.size(); i++)
            if (strcmp(address, ipx[i].address) == 0)
               return &ipx[i];
         break;
   }
   return 0;
}

