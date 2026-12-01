// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCompList, the cell list of the vehicle lab that offers the components, the
// weapons or the skins of one slot (retail 0x4e80bc-0x4eab34; the brief's 0x4e80bc-0x4ead94 also holds the next file's GuiShapeView, 0x4eac30).
// Bounds (evidence): the file starts at the GuiCompList constructor 0x4e80bc (132 B; it calls the GuiCellList constructor 0x4e7134 of
// guiCellList.cpp, stores vtable 0x6d8900 and Responder vtable 0x6d8a1c; the only user of that vtable). 0x4e7fc8-0x4e80bb before it is the
// helperSet_4e7fc8 header helper set (swapped, not this file's). It ends with the Vector<Component *> instances 0x4ea9f8 (dtor, 48 B),
// 0x4eaa28 (ctor, 28 B), 0x4eaa44 (resize, 152 B), two inline virtuals 0x4eaadc / 0x4eaae4 (slots 47 / 48: the cell size) and the ten
// 8-byte Responder thunks 0x4eaaec-0x4eab34 (the GUI file-end marker). 0x4eab3c.. is helperSet_4eab3c (swapped); GuiShapeView's
// constructor 0x4eac30 follows (the next file, guiShapeView). Data: literals 0x6d87c3-0x6d88e7 (the no_*_s/l.bmp names and the skin patterns), the vtable
// 0x6d8900 and the Responder vtable 0x6d8a1c; 0x6d8a60 is simGuiShapeView_p1's.
// Layout and names: guiCompList_p.h (names GUESSES 0.3; sources.py found no Tribes, fork or June 1999 relative).
#include "guiCompList_p.h"

namespace SimGui
{

// 0x4e80bc
GuiCompList::GuiCompList() : components(5)
{
   onSelectedCursorTag = 0x224d6;
   kind = 8;
   cellSize.set(30, 30);
   vehicle = 0;
   skinMode = false;
   inventory = 0;
   lockedStock = false;
   mountedId = 0;
}

// 0x4e8140 (slot 13)
bool GuiCompList::onAdd()
{
   fontNameTagDisabled = 0x24e04;
   if (!SimpleText::onAdd())
      return false;
   loadFrame(0x29827);
   return true;
}

// 0x4e816c (GUESS 0.2)
void GuiCompList::setVehicle(Vehicle *v)
{
   if (vehicle)
      clearNotify(vehicle);
   vehicle = v;
   if (vehicle)
      deleteNotify(vehicle);
}

// 0x4e81a0
void GuiCompList::onRemove()
{
   clearList();
   if (vehicle)
      clearNotify(vehicle);
   vehicle = 0;
   Control::onRemove();
}

// 0x4e81d0
void GuiCompList::onDeleteNotify(SimObject *obj)
{
   SimSet::onDeleteNotify(obj);
   if (obj == vehicle)
      vehicle = 0;
}

// 0x4e81f4 (GUESS 0.3): the three frame bitmaps (normal, selected, disabled) of a cell
void GuiCompList::loadFrame(int tag)
{
   if (manager)
   {
      ResourceManager *rm = getResourceManager(manager);
      if (rm)
      {
         frame = rm->load(SimTagDictionary::getString(manager, tag), true);
         for (int i = 0; i < 3; i++)
            frame->getBitmap(i)->attribute |= 1;
      }
   }
}

// 0x4e82b4: drops every cell record
void GuiCompList::clearList()
{
   for (int i = 0; i < components.size(); i++)
      delete components[i];
   numCells = 0;
   components.clear();
}

// 0x4e85b8: selects the cell of an id (-1: none)
void GuiCompList::selectId(int id)
{
   int i;
   for (i = 0; i < components.size(); i++)
      if (id == components[i]->id)
      {
         setSelected(i);
         return;
      }
   setSelected(-1);
}

// 0x4e85f0 (GUESS 0.3): the type mask of a slot, minus what the other mounted components of the vehicle already take
unsigned GuiCompList::allowedTypes(int slot)
{
   unsigned mask = mountAt(slot)->slot->mask;
   for (int i = 0; i < 8; i++)
   {
      if (slot != i)
      {
         PairB *p = mountAt(i);
         if (p->b != 0)
         {
            CompRec *c = findComponent(p->b);
            mask &= ~c->type;
            if (c->type & 0x10000)
               mask &= 0xfffbffff;
            if (c->type & 0x40000)
               mask &= 0xfffeffff;
         }
      }
   }
   return mask;
}

// 0x4e8698 (script name getComponentStock): the stock of a component; the mounted one counts one more
int GuiCompList::getComponentStock(CompRec *c)
{
   if (inventory)
   {
      int n = inventory->b[c->id];
      if (!lockedStock && c->id == mountedId)
         n++;
      return n;
   }
   else
   {
      if (techLevel != 0 && techLevel < c->techLevel)
         return 0;
      return -1;
   }
}

// 0x4e86e4 (script name getVehicleStock: the weapons by id)
int GuiCompList::getVehicleStock(WeaponRecView *w)
{
   if (inventory)
   {
      int n = inventory->a[w->id];
      if (!lockedStock && w->id == mountedId)
         n++;
      return n;
   }
   else
   {
      if (techLevel != 0 && techLevel < w->techLevel)
         return 0;
      return -1;
   }
}

// 0x4e872c (script name swapComponentStock)
bool GuiCompList::swapComponentStock(int oldId, int newId)
{
   if (oldId == newId)
      return false;
   bool r = false;
   if (oldId != 0)
   {
      inventory->b[oldId]--;
      if (inventory->b[oldId] == 0)
         r = true;
   }
   if (newId != 0)
   {
      if (inventory->b[newId] == 0)
         r = true;
      inventory->b[newId]++;
   }
   return r;
}

// 0x4e8780 (GUESS 0.3): the same for the weapon counts
bool GuiCompList::swapWeaponStock(int oldId, int newId)
{
   if (oldId == newId)
      return false;
   bool r = false;
   if (oldId != 0)
   {
      inventory->a[oldId]--;
      if (inventory->a[oldId] == 0)
         r = true;
   }
   if (newId != 0)
   {
      if (inventory->a[newId] == 0)
         r = true;
      inventory->a[newId]++;
   }
   return r;
}

// 0x4e9350 (GUESS 0.3)
int GuiCompList::getSelectedId()
{
   if (selected < 0 || selected >= components.size())
      return 0;
   return components[selected]->id;
}

// 0x4e9a48 (slot 12)
void GuiCompList::inspectWrite(Inspect *insp)
{
   Parent::inspectWrite(insp);
   insp->write(0x10c8fd, cellSize);
   insp->write(0x10ca3c, lockedStock);
}

// 0x4e9aac (slot 11)
void GuiCompList::inspectRead(Inspect *insp)
{
   Parent::inspectRead(insp);
   insp->read(0x10c8fd, cellSize);
   insp->read(0x10ca3c, lockedStock);
}

};
