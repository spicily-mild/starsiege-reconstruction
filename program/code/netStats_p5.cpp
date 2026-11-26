// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 0x401f48-0x402004 (messageLoop; NOT a swap part: its literal 0x6b4936 shares a dword with setupPrefs' first literal in p4). All names GUESSES (evidence in esMain.cpp's first comment).
#include "netStats_p.h"
int ESMain::messageLoop()
{
   while (processMessage())
   {
      if (Console->getBoolVariable("$CmdLineServer", false))
         MsgWaitForMultipleObjects(0, 0, 0, nonfocusTimeout, QS_ALLINPUT);
      else
      {
         HWND hWnd = GetForegroundWindow();
         if (hWnd)
         {
            DWORD pid;
            GetWindowThreadProcessId(hWnd, &pid);
            foreground = (pid == processId);
            if (foreground != lastForeground)
            {
               lastForeground = foreground;
               FocusObj *f = getFocusObj();
               if (f)
                  f->focusChanged();
            }
            if (!foreground)
               MsgWaitForMultipleObjects(0, 0, 0, nonfocusTimeout, QS_ALLINPUT);
         }
      }
      onIdle();
   }
   onExit();
   return exitCode;
}
