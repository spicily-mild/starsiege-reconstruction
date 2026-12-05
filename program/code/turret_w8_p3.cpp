// w7 copy of turret_z1.cpp (variants)
// Reconstruction (partial file of Turret, Starsiege-only; retail 1.000 0x443cc8-0x444100: read, write). Names are GUESSES (turret_wc.h = turret_wb.h + persisted fields).
#include "turret_w7_p.h"

extern int  turretDefCount;      // 0x71e4c4 (see turret_x3.cpp)
extern int turretDefArray;      // 0x71e4d0

// 0x443cc8 (slot 0, retail name Turret::read)
Persistent::Base::Error Turret::read(StreamIO &sio, int version, int user)
{
   Persistent::Base::Error err = StaticShape::read(sio, version, user);
   if (err)
      return err;
   if (version > 5)
      sio.read(&defId);
   else
   {
      int key;
      sio.read(4, &key);
      defId = 1;
      for (int i = 0; i < turretDefCount; i++)
      {
         int off = i * 4;
         int *e = *(int **)(off + turretDefArray);
         if (((TurretDef *)e)->key4 == key)
         {
            defId = **(int **)(off + turretDefArray);
            break;
         }
      }
   }
   sio.read(&fld_ff8);
   sio.read(&fld_1028);
   sio.read(&fld_ffc);
   sio.read(&fld_f84);
   int n;
   sio.read(&n);
   for (int i = 0; i < n; i++)
      sio.read(&slots[i].id);
   int len;
   sio.read(&len);
   defString = new char[len];
   sio.read(len, defString);
   if (version < 4)
      return sio.getStatus() == 0 ? Persistent::Base::Ok : Persistent::Base::ReadError;
   sio.read(&fld_1024);
   sio.read(&fld_f88);
   sio.read(&shotWindow);
   sio.read(&fld_f90);
   sio.read(&fld_f94);
   sio.read(&fld_1000);
   return sio.getStatus() == 0 ? Persistent::Base::Ok : Persistent::Base::ReadError;
}

// 0x443ee0 (slot 1, retail name Turret::write): each persisted field goes through a stack copy (inline StreamIO::write(int))
Persistent::Base::Error Turret::write(StreamIO &sio, int version, int user)
{
   Persistent::Base::Error err = StaticShape::write(sio, version, user);
   if (err)
      return err;
   sio.write(defId);
   sio.write(fld_ff8);
   sio.write(fld_1028);
   sio.write(fld_ffc);
   sio.write(fld_f84);
   sio.write(def->mountCount);
   for (int i = 0; i < def->mountCount; i++)
   {
      Weapon *w = weapons->getWeapon(i);
      if (w != 0)
         sio.write(w->data->shortNameTag);
      else
         sio.write(0);
   }
   sio.write((int)strlen(defString) + 1);
   sio.write((int)strlen(defString) + 1, defString);
   sio.write(fld_1024);
   sio.write(fld_f88);
   sio.write(shotWindow);
   sio.write(fld_f90);
   sio.write(fld_f94);
   sio.write(fld_1000);
   return sio.getStatus() == 0 ? Persistent::Base::Ok : Persistent::Base::WriteError;
}
