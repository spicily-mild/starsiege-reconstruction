// Reconstruction (private header; not a 1999 header). CDInfo cdInfo (0x71d394): the CD check of the main program (findCD 0x401218, isDrive 0x401378,
// both exact in recon/program/code/esMain.cpp). Used by esMain.cpp, netStats.cpp (each held a copy of the object), mainMenuDelegate (the launch
// check 0x53b1a8, selectTab) and guiCanvas (onDeviceChange). sources.py CDInfo cdInfo (2026-11-28): only recon (four identical copies: netStats_p.h,
// guiCanvas_p.h, esMain.cpp, netStats.cpp); nothing in Tribes, the forks or the June 1999 debug build. Names: GUESS 0.3 (W-045 resolved by this header).
#ifndef _CDINFO_P_H_
#define _CDINFO_P_H_
class SimManager;

struct CDInfo
{
   int  f0;           // 0x71d394: the disc wanted (0 none, 1, 2, 3 either; tags 0x200e4-0x200e6 by this value)
   int  type;         // 0x71d398: 0 none, 1 first disc tag, 2 second disc tag
   const char *path;  // 0x71d39c
   const char *tag1;  // 0x71d3a0 (SimTagDictionary 0x200e8)
   const char *tag2;  // 0x71d3a4 (0x200e9)
   bool flag;         // 0x71d3a8 (set while onDeviceChange asks for the disc)
   CDInfo() : f0(0), type(0), path(0) { type = 0; flag = false; f0 = 0; tag1 = 0; tag2 = 0; }
   bool findCD(SimManager *mgr);
   bool isDrive(unsigned mask);
};
typedef char CDInfo_size_check[sizeof(CDInfo) == 0x18 ? 1 : -1];
extern CDInfo cdInfo;
#endif
