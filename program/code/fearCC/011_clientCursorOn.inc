// order 011 clientCursorOn / clientCursorOff (ids 115, 116 share one body; 0x73 = 115 = on), retail 0x4b06fb, 153 B.
// The canvas is a dynamic_cast of the client manager's "simCanvas" (typeid 0x47a19c = SimGui::Canvas), no null test (retail calls setCursorON on it).
if (argc != 1)
{
   con->printf("%s();", argv[0]);
   return "False";
}
if (clientManager)
{
   SimGui::Canvas *canvas = dynamic_cast<SimGui::Canvas *>(clientManager->findObject("simCanvas"));
   canvas->setCursorON(id == 115);
}
break;
