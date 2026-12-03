// order 152 checkDirectXVersion (id 159), retail 0x4bac6e, 1108 B. Reconstruction from the retail disassembly (cc_s3 2026-12-03); locals and the guessed purpose are GUESSES 0.3.
// GetVersionEx (OSVERSIONINFO, size 0x94). NT 4 (platform 2, major 4): "true" when the CSD string holds "Service Pack N" with N >= 3 (the literal appears twice in retail:
// strstr and strlen get separate copies), else a MessageBox (strings 0x2014a/0x2014b, MB_YESNO|MB_ICONHAND = 0x14) and exit(1) on IDYES (6; 0x6b1880 is a library thunk
// calling __exit(code, 0, 0)); NT below 4: the same box with 0x2014c/0x2014d. Win9x (platform 1) major 4, minor 0 (Windows 95): DirectDraw probe (DDRAW.DLL,
// DirectDrawCreate, SetCooperativeLevel(0, 8), CreateSurface with DDSD_CAPS / DDSCAPS 0x200, QueryInterface(0x6c96b8 = IID_IDirectDrawSurface3 da044e00-69b2-11d0-a1d5-00aa00b8dfbb));
// all steps ok -> release everything, "true"; a failure releases what exists and shows the box 0x2014e/0x2014f; Win9x below 4: box 0x20150/0x20151. Win98 and later (minor != 0): "".
{
   OSVERSIONINFO osv;
   osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
   GetVersionEx(&osv);
   if (osv.dwPlatformId == VER_PLATFORM_WIN32_NT)
   {
      if (osv.dwMajorVersion == 4)
      {
         char *csd = osv.szCSDVersion;
         if (*csd)
         {
            char *sp = strstr(csd, "Service Pack ");
            if (sp)
               if (atoi(sp + strlen("Service Pack ")) >= 3)
                  return "true";
         }
         const char *text = SimTagDictionary::getString(manager, 0x2014a);
         const char *caption = SimTagDictionary::getString(manager, 0x2014b);
         if (MessageBox(0, caption, text, 0x14) == IDYES)
            exit(1);
      }
      else if (osv.dwMajorVersion < 4)
      {
         const char *text = SimTagDictionary::getString(manager, 0x2014c);
         const char *caption = SimTagDictionary::getString(manager, 0x2014d);
         if (MessageBox(0, caption, text, 0x14) == IDYES)
            exit(1);
      }
   }
   else if (osv.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
   {
      if (osv.dwMajorVersion == 4)
      {
         if (osv.dwMinorVersion != 0)
            break;
         bool ok = false;
         IDirectDraw *dd = 0;
         IDirectDrawSurface *surf = 0;
         IDirectDrawSurface3 *surf3 = 0;
         HINSTANCE lib = LoadLibrary("DDRAW.DLL");
         if (lib)
         {
            typedef HRESULT (WINAPI *DDCreateFn)(GUID *, IDirectDraw **, IUnknown *);
            DDCreateFn create = (DDCreateFn)GetProcAddress(lib, "DirectDrawCreate");
            if (create)
            {
               HRESULT hr = create(0, &dd, 0);
               if (hr >= 0)
               {
                  DDSURFACEDESC ddsd;
                  memset(&ddsd, 0, sizeof(ddsd));
                  ddsd.dwSize = sizeof(ddsd);
                  ddsd.dwFlags = DDSD_CAPS;
                  ddsd.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
                  hr = dd->SetCooperativeLevel(0, DDSCL_NORMAL);
                  if (hr >= 0)
                  {
                     hr = dd->CreateSurface(&ddsd, &surf, 0);
                     if (hr >= 0)
                     {
                        hr = surf->QueryInterface(IID_IDirectDrawSurface3, (void **)&surf3);
                        if (hr >= 0)
                        {
                           if (surf3)
                              surf3->Release();
                           if (surf)
                              surf->Release();
                           if (dd)
                              dd->Release();
                           if (lib)
                              FreeLibrary(lib);
                           return "true";
                        }
                     }
                  }
               }
            }
         }
         if (surf3)
            surf3->Release();
         if (surf)
            surf->Release();
         if (dd)
            dd->Release();
         if (lib)
            FreeLibrary(lib);
         const char *text = SimTagDictionary::getString(manager, 0x2014e);
         const char *caption = SimTagDictionary::getString(manager, 0x2014f);
         ok = MessageBox(0, caption, text, 0x14) == IDYES;
         if (ok)
            exit(1);
      }
      else if (osv.dwMajorVersion < 4)
      {
         const char *text = SimTagDictionary::getString(manager, 0x20150);
         const char *caption = SimTagDictionary::getString(manager, 0x20151);
         if (MessageBox(0, caption, text, 0x14) == IDYES)
            exit(1);
      }
   }
}
break;
