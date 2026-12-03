// order 046 CheckForDups, retail 0x4b3071, 235 B (cc_int; GUESS 0.4): the objects in both the server and the client manager (same pointer) are printed as
// " Duplicate entry: %i, %s, %s" (id, name, class name by typeid(*obj).name(), quirk C8). Loops over the managers' object lists (SimSet +0x4c, array +0x58).
if (serverManager && clientManager)
{
   con->printf("Checking managers for duplicate entries");
   for (SimSet::iterator a = serverManager->begin(); a != serverManager->end(); a++)
      for (SimSet::iterator b = clientManager->begin(); b != clientManager->end(); b++)
         if (*b == *a)
            con->printf(avar(" Duplicate entry: %i, %s, %s", (*a)->getId(), (*a)->getName(), typeid(**a).name()));
   con->printf("Manager check complete");
}
break;
