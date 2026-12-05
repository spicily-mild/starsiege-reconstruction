// order 152 checkDirectXVersion (id 159), retail 0x4bac6e, 1108 B. Reconstruction from the retail disassembly (cc_s3 2026-12-03); locals and the guessed purpose are GUESSES 0.3.
// GetVersionEx (OSVERSIONINFO, size 0x94). NT 4 (platform 2, major 4): "true" when the CSD string holds "Service Pack N" with N >= 3 (the literal appears twice in retail:
// strstr and strlen get separate copies), else a MessageBox (strings 0x2014a/0x2014b, MB_YESNO|MB_ICONHAND = 0x14) and exit(1) on IDYES (6; 0x6b1880 is a library thunk
// calling __exit(code, 0, 0)); NT below 4: the same box with 0x2014c/0x2014d. Win9x (platform 1) major 4, minor 0 (Windows 95): DirectDraw probe (DDRAW.DLL,
// DirectDrawCreate, SetCooperativeLevel(0, 8), CreateSurface with DDSD_CAPS / DDSCAPS 0x200, QueryInterface(0x6c96b8 = IID_IDirectDrawSurface3 da044e00-69b2-11d0-a1d5-00aa00b8dfbb));
// all steps ok -> release everything, "true"; a failure releases what exists and shows the box 0x2014e/0x2014f; Win9x below 4: box 0x20150/0x20151. Win98 and later (minor != 0): "".
{
   // fearcc7: retail reuses ONE slot pair for all four message boxes (text -0xa50, caption -0xa54), then csd -0xa58, sp -0xa5c, (-0xa60 is the compiler's temp of the atoi argument),
   // ok -0xa61, hr -0xa68, dd -0xa6c, surf -0xa70, surf3 -0xa74, lib -0xa78, create -0xa7c: declared once at the top (osv -0x1e54 and ddsd -0x1ec0 sit in region B)
   const char *text;
   const char *caption;
   char *csd;
   char *sp;
   bool ok;
   HRESULT hr;
   IDirectDraw *dd;
   IDirectDrawSurface *surf;
   IDirectDrawSurface3 *surf3;
   HINSTANCE lib;
   typedef HRESULT (WINAPI *DDCreateFn)(GUID *, IDirectDraw **, IUnknown *);
   DDCreateFn create;
   OSVERSIONINFO osv;
   osv.dwOSVersionInfoSize = sizeof(OSVERSIONINFO);
   GetVersionEx(&osv);
   if (osv.dwPlatformId == VER_PLATFORM_WIN32_NT)
   {
      if (osv.dwMajorVersion == 4)
      {
         csd = osv.szCSDVersion;
         if (*csd)
         {
            sp = strstr(csd, "Service Pack ");
            if (sp)
               if (atoi(sp + strlen("Service Pack ")) >= 3)
                  return "true";
         }
         text = SimTagDictionary::getString(manager, 0x2014a);
         caption = SimTagDictionary::getString(manager, 0x2014b);
         if (MessageBox(0, caption, text, 0x14) == IDYES)
            exit(1);
      }
      else if (osv.dwMajorVersion < 4)
      {
         text = SimTagDictionary::getString(manager, 0x2014c);
         caption = SimTagDictionary::getString(manager, 0x2014d);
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
         ok = false;
         dd = 0;
         surf = 0;
         surf3 = 0;
         lib = LoadLibrary("DDRAW.DLL");
         if (lib)
         {
            create = (DDCreateFn)GetProcAddress(lib, "DirectDrawCreate");
            if (create)
            {
               hr = create(0, &dd, 0);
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
         text = SimTagDictionary::getString(manager, 0x2014e);
         caption = SimTagDictionary::getString(manager, 0x2014f);
         ok = MessageBox(0, caption, text, 0x14) == IDYES;
         if (ok)
            exit(1);
      }
      else if (osv.dwMajorVersion < 4)
      {
         text = SimTagDictionary::getString(manager, 0x20150);
         caption = SimTagDictionary::getString(manager, 0x20151);
         if (MessageBox(0, caption, text, 0x14) == IDYES)
            exit(1);
      }
   }
}
break;
