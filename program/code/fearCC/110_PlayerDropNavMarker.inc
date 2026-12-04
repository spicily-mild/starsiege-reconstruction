// order 110 PlayerDropNavMarker, retail 0x4b883f, 236 B; the object type 0x41b388 is unknown: stand-in NavHolder (member +0x68 = the navigation object), the cast is a plain static type, GUESS 0.2
// fc_int2: nested ifs and named temporaries as in retail (nav local at [ebp-0x884], x/y floats at [ebp-0x888/-0x88c], the cast result at [ebp-0x87c])
if (argc == 3)
{
   if (clientManager)
   {
      NavHolder *h = dynamic_cast<NavHolder *>(clientManager->findObject(0x27c));
      void *nav = h->nav;
      if (nav)
      {
         dropNavMarker(nav, Point2F(atof(argv[1]), atof(argv[2])));
         return "true";
      }
   }
}
else
   globalConsole->printf("playerDropNavMarker(x,y)");
return "false";
