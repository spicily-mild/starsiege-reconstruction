// order 110 PlayerDropNavMarker, retail 0x4b883f, 236 B; the object type 0x41b388 is unknown: stand-in NavHolder (member +0x68 = the navigation object), the cast is a plain static type, GUESS 0.2
if (argc == 3 && clientManager)
{
   NavHolder *h = dynamic_cast<NavHolder *>(clientManager->findObject(0x27c));
   if (h->nav)
   {
      dropNavMarker(h->nav, atof(argv[1]), atof(argv[2]));
      return "true";
   }
}
else
   globalConsole->printf("playerDropNavMarker(x,y)");
return "false";
