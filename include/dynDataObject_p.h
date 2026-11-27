// Reconstruction (retail 1.000), Starsiege-only: the 0xc-byte header every FearDynamicDataPlugin block object starts with (moved out of
// recon/include/datRegistry_p.h on 2026-11-27, unchanged, so that a header can use the block structs without the registry's stand-ins
// Pilot / Campaign / DatEntry / DatRegistry, which clash with SaveGame.h). Names guesses (0.3).
#ifndef _DYNDATAOBJECT_P_H_
#define _DYNDATAOBJECT_P_H_

struct DynDataObject
{
   bool owned;                           // +0
   int type;                             // +4 (-1 until created)
   void *pluginClass;                    // +8
};

#endif
