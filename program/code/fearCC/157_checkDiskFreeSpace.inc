// order 157 checkDiskFreeSpace (id 165), retail 0x4bb2f5, 420 B. Win32: GetDiskFreeSpaceExA looked up in KERNEL32.DLL (0x6b31a2 LoadLibrary, 0x6b313c GetProcAddress, 0x6b30c4 FreeLibrary),
// else GetDiskFreeSpaceA (0x6b30f4, the product of the three counts as the free bytes). Text tag 0x1ff4b (one-argument getString) in a MessageBox when there is less than sizeInMB free.
// The names of the locals are GUESSES (0.3); the order of declaration follows the frame slots of retail (-0xa9c .. -0xad0).
if (argc != 2)
{
   globalConsole->printf("checkDiskFreeSpace(<sizeInMB>);");
   break;
}
{
   int sizeInMB = atoi(argv[1]);
   if (sizeInMB <= 0)
   {
      globalConsole->printf("checkDiskFreeSpace(<sizeInMB>); requires sizeInMB > 0");
      break;
   }
   BOOL (WINAPI *getDiskFreeSpaceEx)(LPCSTR, PULARGE_INTEGER, PULARGE_INTEGER, PULARGE_INTEGER) = 0;
   HMODULE kernel = LoadLibrary("KERNEL32.DLL");
   if (kernel)
      getDiskFreeSpaceEx = (BOOL (WINAPI *)(LPCSTR, PULARGE_INTEGER, PULARGE_INTEGER, PULARGE_INTEGER)) GetProcAddress(kernel, "GetDiskFreeSpaceExA");
   ULARGE_INTEGER freeBytes;
   DWORD sectorsPerCluster, bytesPerSector, freeClusters, totalClusters;
   if (getDiskFreeSpaceEx)
   {
      // 171st (fearcc8): totalBytes/totalFree are declared in this block: retail keeps the dead `jmp 0x4bb436` (0x4bb3d4) after the
      // then-part, which Borland emits when the block has its own declarations (with them at the outer level the jump is threaded away, 418 B)
      ULARGE_INTEGER totalBytes, totalFree;
      if (!getDiskFreeSpaceEx(0, &freeBytes, &totalBytes, &totalFree))
      {
         globalConsole->printf("call to GetDiskFreeSpaceEx() failed");
         break;
      }
   }
   else
   {
      if (!GetDiskFreeSpace(0, &sectorsPerCluster, &bytesPerSector, &freeClusters, &totalClusters))
      {
         globalConsole->printf("call to GetDiskFreeSpaceEx() failed");
         break;
      }
      freeBytes.QuadPart = sectorsPerCluster * bytesPerSector * freeClusters;
   }
   if (kernel)
      FreeLibrary(kernel);
   if ((unsigned __int64)sizeInMB < freeBytes.QuadPart / 0x100000)
      break;
   MessageBox(0, SimTagDictionary::getString(0x1ff4b), 0, MB_ICONERROR);
}
break;
