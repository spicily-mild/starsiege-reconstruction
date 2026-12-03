// order 153 checkDisk, retail 0x4bb0c2, 72 B (0x6b30fa(0) = GetDriveType(0) == 3 (DRIVE_FIXED); else MessageBox with the tags 0x20152/0x20153 and exit(1): call shapes, GUESS)
if (GetDriveType(0) != DRIVE_FIXED)
{
   MessageBox(0, SimTagDictionary::getString(manager, 0x20152), SimTagDictionary::getString(manager, 0x20153), MB_ICONHAND);
   exit(1);
}
break;
