// order 137 purgeDebris, retail 0x4ba062, 354 B (reconstruction; GUESS of the exact shape, evidence: retail 0x4ba062 loop over the SERVER and CLIENT managers)
// Objects that are neither SimDebrisCloud (tpid 0x4bb9c8) nor SimExplosionCloud (0x458f44) but carry type bit 0x40000000 (getType(); GUESS 0.3: the debris type mask) are
// unregistered and deleted (virtual deleting dtor, slot 7 with 3); the index is stepped back after a removal.
{
// local type stand-ins (REQUEST: real headers or a declaration in the Stand-ins block of fearPlugin_cc.cpp; layouts unknown, RTTI sizes 316 / 292 B)
class SimDebrisCloud : public SimContainer {};
class SimExplosionCloud : public SimContainer {};
for (int w = 1; w <= 2; w++)
{
   SimManager *mgr = SimGame::get()->getManager(w);
   if (mgr)
      for (int i = 0; i < mgr->size(); i++)
      {
         SimObject *obj = (*mgr)[i];
         if (!dynamic_cast<SimDebrisCloud *>(obj) && !dynamic_cast<SimExplosionCloud *>(obj) && obj->getType().test(0x40000000))
         {
            mgr->unregisterObject(obj);
            delete obj;
            i--;
         }
      }
}
}
break;
