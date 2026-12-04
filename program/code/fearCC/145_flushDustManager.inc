// order 145 flushDustManager, retail 0x4ba8b5, 104 B (the two helper calls 0x45bbb8 / 0x45c3d0 are GUESS-named stand-ins)
if (clientManager)
{
   void *dust = findDustManager(clientManager);
   if (dust)
   {
      ((DustManager *) dust)->clearPools();   // was flushDust (stand-in), 2026-12-04
      return "true";
   }
   globalConsole->printf("flushDustManager: could not locate dust manager");
}
else
   globalConsole->printf("flushDustManager: no client manager");
return "false";
