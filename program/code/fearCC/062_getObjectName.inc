// order 062 getObjectName, retail 0x4b4867, 105 B (retail falls through after the usage printf; SERVER manager = [ebp-0x14])
if (argc != 2)
{
   con->printf("getObjectName: objectId");
   break;   // retail: usage printf then jmp to the common exit (fearcc3)
}
{
   SimObject *obj = serverManager->findObject(atoi(argv[1]));
   if (obj)
      return obj->getName();     // +4 of SimObject (retail: mov eax,[edx+4])
}
return "";
