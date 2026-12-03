// order 041 newNavigation, retail 0x4b26a7, 107 B
{
   SimObject *oldNav = manager->findObject(0x267);
   if (oldNav)
      manager->deleteObject(oldNav);
   manager->addObject(new Navigation);
}
break;
