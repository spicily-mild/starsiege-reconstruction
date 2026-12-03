// order 027 loadExplosionTables (id 27), retail 0x4b134d, 162 B: loads the three data tables into the plugin's manager when missing
// (static loaded(mgr)/load(file, mgr) of the Tribes table classes: Tribes simdebris.h; the explosion and fire tables are assumed the same)
if (!SimDebrisTable::loaded(manager))
   SimDebrisTable::load("debris_data.dat", manager);
if (!SimExplosionTable::loaded(manager))
   SimExplosionTable::load("explosion_data.dat", manager);
if (!SimFireTable::loaded(manager))
   SimFireTable::load("fire_data.dat", manager);
break;
