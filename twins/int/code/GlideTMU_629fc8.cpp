// Reconstruction (partial file, twin integration). Retail 1.000 0x629fc8-0x62a007 (1 function, 62 B, no _DATA).
// Code from recon/twins/job02.cpp (twin job02, GlideTMU::source, verified SAME-SHAPE by scripts/twin_verify.py; 0x629fc8 twin).
// Class, member and file names are GUESSES (confidence 0.3). The call goes through Glide's `grTexDownloadMipMap` pointer: retail 0x701bc8 is
// glidein.cpp's _DATA + 0x144 (found 2026-11-23 when glidein.cpp was swapped in; the relink refused the earlier guess, the pointer at +0x178).
// So this is a download, not a "source" call: the Tribes relative is Glide's TMU::downloadData in Dgfx/code/glidetx.cpp (the member name
// `source` below is the old guess, kept until glidetx.cpp is back-ported).
// No static data is defined here; the pointer is the retail global it reads.

struct GrTexInfo_g { int smallLod; int largeLod; int aspectRatio; int format; void *data; };
typedef void (__stdcall *GrTexSourceFn_g)(int tmu, unsigned long startAddress, unsigned long evenOdd, GrTexInfo_g *info);
extern GrTexSourceFn_g grTexDownloadMipMap;
struct GlideTex_g { char _pad[8]; unsigned long startAddress; char _pad2[8];
                    unsigned short smallLod; unsigned short largeLod; int aspectRatio; int format; };
struct GlideTMU_g { int _0; GlideTex_g *tex; int tmu; void source(void *data); };

// 0x629fc8
void GlideTMU_g::source(void *data)
{
   GrTexInfo_g info;
   info.smallLod    = tex->smallLod;
   info.largeLod    = tex->largeLod;
   info.aspectRatio = tex->aspectRatio;
   info.format      = tex->format;
   info.data        = data;
   grTexDownloadMipMap(tmu, tex->startAddress, 3, &info);
}
