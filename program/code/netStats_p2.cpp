// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 0x401968-0x4019c4 (unhandled filter, initApplication, initInstance). All names GUESSES (evidence in esMain.cpp's first comment).
#include "netStats_p.h"
// 0x401968: unhandled-exception filter installed by initApplication (unloads Glide and the two CS delegates)
static long __stdcall unhandledFilter(struct _EXCEPTION_POINTERS *)
{
   deviceManager.unloadGlide();
   if (serverDelegate)
      serverDelegate->~ESCSDelegate();
   if (clientDelegate)
      clientDelegate->~ESCSDelegate();
   return 1;
}

bool ESMain::initApplication()
{
   SetUnhandledExceptionFilter(unhandledFilter);
   return true;
}

bool ESMain::initInstance()
{
   return start();
}

