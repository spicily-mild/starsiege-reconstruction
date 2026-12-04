import re,sys
# usage: ax.py FILE...  (2026-12-04, veh: stand-in free functions -> real members/names)
inc='#include "taggedClassESDestroyEvent_p.h"   // CamAxis (the real Axis class; was the stand-in struct Axis free functions axisReset/axisClear/..., 2026-12-04)\n'
for f in sys.argv[1:]:
    t=open(f,encoding='latin1').read().split('\n'); out=[]
    uses_ax=False
    for l in t:
        m=re.match(r'extern void (?:__cdecl )?(axisReset|axisSetClamped|axisClear|axisFade|vehicleEvent)\(',l)
        if m:
            out.append('// was '+l.strip()+'   // (stand-in, 2026-12-04; now a CamAxis member / executeVehicleScript)'); continue
        l=re.sub(r'\baxisReset\((\w+), (.*)\);',r'((CamAxis *)\1)->sub_4843b0(\2);',l)
        l=re.sub(r'\baxisSetClamped\((\w+), (.*)\);',r'((CamAxis *)\1)->sub_483fa4(\2);',l)
        l=re.sub(r'\baxisClear\((\w+)\);',r'((CamAxis *)\1)->sub_484428();',l)
        l=re.sub(r'\baxisFade\((\w+), (.*)\);',r'((CamAxis *)\1)->sub_4843e0(\2);',l)
        l=re.sub(r'\bvehicleEvent\((this|v), ',r'executeVehicleScript(\1, ',l)
        l=re.sub(r'(executeVehicleScript\((?:this|v), \d+, )(.*), (idString|b)\);',r'\1(char **)(\2), \3);',l) if 'executeVehicleScript(' in l and '(char **)' not in l else l
        if 'CamAxis' in l: uses_ax=True
        out.append(l)
    if uses_ax:
        i=max(i for i,l in enumerate(out) if l.startswith('#include'))
        out.insert(i+1,inc.rstrip('\n'))
    open(f,'w',encoding='latin1').write('\n'.join(out))
