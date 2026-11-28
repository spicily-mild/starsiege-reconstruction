// Reconstruction (retail 1.000), Starsiege-only: SimGui::GuiCanvas (RTTI name), the game's main window canvas: it re-checks the CD
// when a disc arrives or leaves. Layout and names: guiCanvas_p.h. File name GUESS (0.3).
// BOUNDS (evidence 2026-11-27): code 0x4be95c-0x4bee64, data 0x6cd0ec-0x6cd474.
//  * Before 0x4be95c: eight 8-byte Responder thunks 0x4be820-0x4be860 and a 252-byte block 0x4be860 (the GUI file-end marker of the
//    file before). 0x4be95c is the constructor (stores vtable 0x6cd160).
//  * After onActivateApp: the type descriptor of IntroDelegate 0x4bed24, its compiler-generated destructor 0x4bed84, the type descriptor
//    of GuiCanvas 0x4bedac and the nine thunks 0x4bee08-0x4bee62. 0x4bee64 starts a drawing-helper file (callers in the HUD files).
//  * Data: ".sae" ".dtb" ".dtf" (header literals) at 0x6cd0ec, "$IsDedicatedServer", "$consoleWorld::appendedSearchPath" twice, the
//    vtable 0x6cd154-0x6cd474; 0x6cd474 is the next file's ".sae".
//  * What it does: on DBT_DEVICEARRIVAL, when no disc is needed or the needed one was found, it finds the CD again, re-opens CD audio
//    and re-reads the search path. On DBT_DEVICEREMOVECOMPLETE of a volume with media (not on the intro screen), when the needed disc
//    is gone it closes CD audio, leaves full screen and asks for the disc (tags 0x200e4/0x200e5/0x200e6, caption 0x200e7) until it is
//    back or the player cancels (exit(1)). On losing the application focus it sends IDACTION_STOP (0x7a133) to the controlled vehicle.
#include "guiCanvas_p.h"

namespace SimGui
{

// 0x4be95c
GuiCanvas::GuiCanvas()
{
}

// 0x4be984 (slot 0)
GuiCanvas::~GuiCanvas()
{
}

// 0x4be9c4 (slot 140)
void GuiCanvas::render()
{
   Parent::render();
}

// 0x4be9cc (slot 130)
void GuiCanvas::onDeviceChange(WPARAM event, LPARAM data)
{
   if (!Console->getBoolVariable("$IsDedicatedServer", false))
   {
      if (event == DBT_DEVICEARRIVAL)
      {
         if (!cdInfo.f0 || (cdInfo.f0 & cdInfo.type))
         {
            cdInfo.findCD(manager);
            Redbook *rb = getRedbookObj();
            if (rb)
               rb->open(this);
            flushSearchPath(Console->getVariable("$consoleWorld::appendedSearchPath"));
         }
      }
      else if (event == DBT_DEVICEREMOVECOMPLETE)
      {
         if (getDelegate())
            if (dynamic_cast<IntroDelegate *>(getDelegate()))
            {
               if (isFullScreen())
                  setFullScreen(false);
               Parent::onDeviceChange(event, data);
               return;
            }
         DEV_BROADCAST_HDR *hdr = (DEV_BROADCAST_HDR *)data;
         DEV_BROADCAST_VOLUME *vol = (DEV_BROADCAST_VOLUME *)data;
         if (hdr->dbch_devicetype == DBT_DEVTYP_VOLUME)
            if ((vol->dbcv_flags & DBTF_MEDIA) && !cdInfo.flag)
            {
               cdInfo.findCD(manager);
               if (!cdInfo.f0 || (cdInfo.f0 & cdInfo.type))
                  return;
               cdInfo.flag = true;
               g_canvasMousePassThrough = true;
               Redbook *rb = getRedbookObj();
               if (rb)
                  rb->close();
               bool wasFullScreen = false;
               if (isFullScreen())
               {
                  wasFullScreen = true;
                  setFullScreen(false);
               }
               while (!(cdInfo.f0 & cdInfo.type))
               {
                  const char *msg;
                  switch (cdInfo.f0)
                  {
                  case 1:
                     msg = SimTagDictionary::getString(manager, 0x200e4);
                     break;
                  case 2:
                     msg = SimTagDictionary::getString(manager, 0x200e5);
                     break;
                  case 3:
                  default:
                     msg = SimTagDictionary::getString(manager, 0x200e6);
                     break;
                  }
                  if (MessageBox(hWnd, msg, SimTagDictionary::getString(manager, 0x200e7), MB_OKCANCEL | MB_ICONHAND) != IDOK)
                     exit(1);
                  cdInfo.findCD(manager);
               }
               if (rb)
                  rb->open(this);
               flushSearchPath(Console->getVariable("$consoleWorld::appendedSearchPath"));
               cdInfo.flag = false;
               g_canvasMousePassThrough = false;
               if (wasFullScreen)
                  setFullScreen(true);
            }
      }
   }
   Parent::onDeviceChange(event, data);
}

// 0x4bec80 (slot 50)
void GuiCanvas::onActivate(UINT state, HWND hwndActDeact, BOOL fMinimized)
{
   Parent::onActivate(state, hwndActDeact, fMinimized);
}

// 0x4bec94 (slot 51)
void GuiCanvas::onActivateApp(BOOL fActivate, DWORD dwThreadId)
{
   if (!fActivate)
   {
      PlayerPacketStreamClient *client = dynamic_cast<PlayerPacketStreamClient *>(manager->findObject(0x27c));
      if (client)
      {
         SimObject *obj = client->controlObject;
         if (obj)
         {
            SimActionEvent ev;
            ev.fValue = 1.0f;
            ev.action = 0x7a133;     // IDACTION_STOP (tables/tag_refs.csv)
            obj->processEvent(&ev);
         }
      }
   }
   Parent::onActivateApp(fActivate, dwThreadId);
}

};
