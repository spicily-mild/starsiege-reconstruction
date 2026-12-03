// order 061 getMarkerName, retail 0x4b47a0, 199 B (returns the label +0x1f0 of an ESNavMarker; both failure returns are the empty string)
if (argc != 2)
{
   con->printf("getMarkerName( id )");
   return "";
}
{
   ESNavMarker *marker = dynamic_cast<ESNavMarker *>(manager->findObject(atoi(argv[1])));
   if (!marker)
   {
      con->printf("not a valid nav marker");
      return "";
   }
   return marker->name;
}
