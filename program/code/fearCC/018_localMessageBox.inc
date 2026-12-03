// order 018 localMessageBox, retail 0x4b0dd1, 61 B
if (argc != 2 || !clientPM)
{
   con->printf("localMessageBox( mesg );");
   return "false";
}
clientPM->showPriorityMessage(argv[1]);
break;
