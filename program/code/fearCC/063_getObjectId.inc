// order 063 getObjectId, retail 0x4b48d0, 111 B (formats into this+0xe)
if (argc != 2)
{
   con->printf("getObjectId: objectName");
   break;   // retail: usage printf then jmp to the common exit (fearcc3)
}
{
   SimObject *obj = serverManager->findObject(argv[1]);
   if (obj)
   {
      sprintf((char *)this + 0xe, "%d", obj->getId());
      return (char *)this + 0xe;
   }
}
return "0";
