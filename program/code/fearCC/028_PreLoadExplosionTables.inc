// order 028 PreLoadExplosionTables (id 137), retail 0x4b13ef, 247 B: the server manager's preload manager (object 0x30, typeid 0x41afd0) asks the
// client manager's three tables (vtable slot 0x4c = onPreLoad) and SmokePuff::preLoad to register what they need
{
   extern void smokePuffPreLoad(SimPreLoadManager *pm);   // STAND-IN for SmokePuff::preLoad (header request: include smokePuff_p.h here)
   SimManager *sm = serverManager;   // GUESS: retail copies serverManager to a slot ([ebp-0x148]) before findObject
   SimPreLoadManager *pre = dynamic_cast<SimPreLoadManager *>(sm->findObject(0x30));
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
      smokePuffPreLoad(pre);   // SmokePuff::preLoad 0x44f910 (static, eax = pm; smokePuff_p.h:44); STAND-IN free function (mangled name wrong), fc_dump
   }
}
break;
