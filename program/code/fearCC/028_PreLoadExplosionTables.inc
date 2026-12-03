// order 028 PreLoadExplosionTables (id 137), retail 0x4b13ef, 247 B: the server manager's preload manager (object 0x30, typeid 0x41afd0) asks the
// client manager's three tables (vtable slot 0x4c = onPreLoad) and SmokePuff::preLoad to register what they need
{
   SimPreLoadManager *pre = dynamic_cast<SimPreLoadManager *>(serverManager->findObject(0x30));
   if (pre)
   {
      if (clientManager)
      {
         SimDebrisTable *dt = SimDebrisTable::find(clientManager);
         if (dt)
            dt->onPreLoad(pre);
         SimExplosionTable *et = SimExplosionTable::find(clientManager);
         if (et)
            et->onPreLoad(pre);
         SimFireTable *ft = SimFireTable::find(clientManager);
         if (ft)
            ft->onPreLoad(pre);
      }
      // SmokePuff::preLoad(pre);   // 0x44f910, smokePuff_p.h not included here (header clash risk): to do
   }
}
break;
