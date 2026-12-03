// order 019 getConnectedClient, retail 0x4b0e0e, 88 B. Retail formats into this+0xe (the plugin return buffer, pad0e in fearPlugin_p.h; hercPlugin_p.h calls it retBuf): local cast.
if (argc != 1)
{
   con->printf("getConnectedClient();");
   return "0";
}
if (clientManager)
{
   sprintf((char *)this + 0xe, "%d", clientManager->getId());
   return (char *)this + 0xe;
}
return "0";
