// order 155 getNavMarkerStatus (id 162), retail 0x4bb135, 189 B: ESNavMarker::enabled (+0x224), the marker found BY NAME (findObject(const char *), vtable slot 0x6c) in this->manager
if (argc == 2)
{
   ESNavMarker *marker = dynamic_cast<ESNavMarker *>(manager->findObject(argv[1]));
   if (marker)
   {
      if (marker->enabled)
         return "true";
      return "false";
   }
   globalConsole->printf("getNavMarkerStatus: not a nav marker");
}
else
   globalConsole->printf("getNavMarkerStatus(<Nav Marker ID>);");
return "false";
