// order 061 getMarkerName, retail 0x4b47a0, 199 B (returns the label +0x1f0 of an ESNavMarker; both failure returns are the empty string)
if (argc != 2)
{
   con->printf("getMarkerName( id )");
   return "";
}
{
   int markerId = atoi(argv[1]);   // frame round (2026-12-04): retail keeps the atoi result in a slot ([ebp-0x458]) before the lookup
   ESNavMarker *marker = dynamic_cast<ESNavMarker *>(manager->findObject(markerId));
   if (!marker)
   {
      con->printf("not a valid nav marker");
      return "";
   }
   return marker->name;
}
