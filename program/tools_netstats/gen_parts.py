# Generates recon/program/code/netStats_pN.cpp from esMain.cpp (reconstruction by an earlier run) by line ranges.
import re,sys
src=open('recon/program/code/esMain.cpp').read().split('\n')
L=lambda a,b:'\n'.join(src[a-1:b])   # 1-based inclusive
# prelude: lines 1..~62 comment+includes (to line 69), decls 70..187
def find(pat,start=0):
    for i,l in enumerate(src):
        if i>=start and l.startswith(pat): return i+1
    raise SystemExit(pat)
iFind=find('bool CDInfo::findCD'); iIs=find('bool CDInfo::isDrive'); iAuto=find('float autoDetail')
iInit=find('void EarthSiegeGame::init'); iEnd=find('void EarthSiegeGame::endFrame')
iCtor=find('ESMain::ESMain'); iUnh=find('// 0x401968'); iStart=find('bool ESMain::start')
iIdle=find('void ESMain::onIdle'); iSSM=find('// 0x4022d4') if False else None
print(iFind,iIs,iAuto,iInit,iEnd,iCtor,iUnh,iStart,iIdle)
# ---- build header from lines 29..187
hdr=src[28:187]
txt='\n'.join(hdr)
txt=txt.replace('GUID gameGuid =','extern GUID gameGuid; // defined in netStats_p1.cpp\n#if 0\nGUID gameGuid =',1)
txt=txt.replace('0x00, 0x00 } };','0x00, 0x00 } };\n#endif',1)
txt=txt.replace('CDInfo cdInfo;','extern CDInfo cdInfo;',1)
txt=txt.replace('ESMain Main;','extern ESMain Main;',1)
txt=txt.replace('   CDInfo() : f0(0), type(0), path(0) { type = 0; flag = false; f0 = 0; tag1 = 0; tag2 = 0; }','   CDInfo() : f0(0), type(0), path(0) { type = 0; flag = false; f0 = 0; tag1 = 0; tag2 = 0; }')
txt=txt.replace('#include "tedPlugin.h"','#ifdef NS_REAL_TED\n#include "tedPlugin.h"\n#else\n// WORKAROUND (recorded in the report): only the part holding the static constructor may include tedPlugin.h (simTed.h defines the static NULLRECT whose 4 stores retail has once, at 0x4023ec). Stand-in: size 0x2c from the push before the out-of-line ctor call at 0x401646.\nclass TedPlugin : public SimConsolePlugin { char _pad[0x2c - 0xc]; public: TedPlugin(); };\n#endif',1)
txt=txt.replace('extern bool softwareTranslucency;   // 0x715ea8','// 0x715ea8 is SimExplosion::SoftwareTranslucency (static member, simExplosion.cpp; Tribes simExplosion.h:113)').replace('extern bool neverDrawShadows;       // 0x716e52','extern bool gNeverDrawShadows;      // 0x716e52 (simPlanet.cpp, guessed name)')
txt=txt.replace('extern ESMain Main;','extern ESMain Main;\nextern float autoDetail;\nextern float avgFrameTime;\nextern double stepLimit;\nextern bool lastForeground;')
open('recon/include/netStats_p.h','w').write('// Reconstruction (private header of recon/program/code/netStats_p*.cpp = the parts of the main-program file, retail 1.000 0x401218-0x40246c; built from esMain.cpp of matcher esmain, 2026-11-23, by recon/program/tools_netstats/gen_parts.py). Nothing else includes it.\n#ifndef _NETSTATS_P_H_\n#define _NETSTATS_P_H_\n'+txt+'\n#endif\n')
pre='#include <grdBlock.h>\n#include <grdFile.h>\n'
def part(n,desc,body,extra=''):
    pass
    open('recon/program/code/netStats_p%d.cpp'%n,'w').write('// Reconstruction (partial file of the main-program file esMain.cpp / netStats_p.h; netstats run 2026-11-26). Retail 1.000 %s. All names GUESSES (evidence in esMain.cpp\'s first comment).\n#include "netStats_p.h"\n%s%s\n'%(desc,extra,body))
part(1,'0x401218-0x40191c (findCD .. endFrame, with the file\'s initialised data)',
 'GUID gameGuid = { 0x8a20bbe1, 0xe610, 0x11cf, { 0xb2, 0xa9, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };\nCDInfo cdInfo_unused_marker;\n'.replace('CDInfo cdInfo_unused_marker;\n','')+L(189,297))
part(2,'0x401968-0x4019c4 (unhandled filter, initApplication, initInstance)',L(308,329))
part(3,'0x401e4c-0x401f48 (onIdle, onExit)',L(386,413))
part(5,'0x401f48-0x402004 (messageLoop; NOT a swap part: its literal 0x6b4936 shares a dword with setupPrefs\' first literal in p4)',L(415,444))
part(4,'0x4022d4-0x4023c0 (clearObject3, setupPrefs)',L(477,500).replace('&softwareTranslucency','&SimExplosion::SoftwareTranslucency').replace('&neverDrawShadows','&gNeverDrawShadows'),'#include "SimExplosion.h"\n')
part(6,'0x4023c0-0x4023ec (NetStats::~NetStats, with the class vtable 0x6b4ad4; the static constructor/destructor 0x4023ec-0x40246c stay unwritten: NULLRECT data 0x6b47e4 precedes p1 data)',L(502,504))
