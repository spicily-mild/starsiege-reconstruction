import re,os,sys
R=os.getcwd()
h=open(R+'/recon/include/aiManeuver_p.h').read()
src=open(R+'/recon/program/code/aiManeuver_p17.cpp').read()
m=re.search(r'      VehicleDefinition \*d = veh->def;.*\n      float f = .*\n',src)
ABS='(veh->speed504 > 0.0f ? veh->speed504 : -veh->speed504)'
V={}  # n: (label, header_prefix_before_class_Vehicle, extra_member_text_in_VehicleDefinition, body)
def body(s): return s
V[1]=('union def/data, f7c via data',
 '',  '', '      float f = (%s / ((VehicleDefinition*)veh->data)->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[2]=('two locals d1,d2 declared before f, same init','','',
 '      VehicleDefinition *d1 = veh->def; VehicleDefinition *d2 = veh->def;\n      float f = (%s / d1->maxForPosVel * d2->maxRVDelta + d2->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[3]=('d assigned in expression (comma) after test','','',
 '      VehicleDefinition *d;\n      float f = (%s / (d = veh->def)->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[4]=('d declared after abs temp','','',
 '      float sp = %s;\n      VehicleDefinition *d = veh->def;\n      float f = (sp / veh->def->maxForPosVel * d->maxRVDelta + d->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[5]=('d assigned inside ternary-free: abs temp then def d first use','','',
 '      float sp = %s;\n      float f = (sp / veh->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[6]=('d1 for f7c only, rest direct, local set after abs','','',
 '      float sp = %s;\n      VehicleDefinition *d = veh->def;\n      float f = (sp / d->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[7]=('free inline abs with by-value arg then d locals','','',
 '      float f = (fabsf(veh->speed504) / veh->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n')
V[8]=('d2 local set in the middle via inline fraction','','',
 '      float f = (%s / veh->def->maxForPosVel * (veh->def)->maxRVDelta + (*veh).def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[9]=('reference local def&','','',
 '      VehicleDefinition &r1 = *veh->def; VehicleDefinition &r2 = *veh->def;\n      float f = (%s / r1.maxForPosVel * r2.maxRVDelta + r2.maxRVSlow) * veh->part374.f14;\n'%ABS)
V[10]=('def local after r decl as abs arg: float a=abs; d=def; (a/ d->f7c ...)','','',
 '      float f = (%s / veh->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)

V[11]=('d assigned in 2nd factor, used for slow','','',
 '      VehicleDefinition *d;\n      float f = (%s / veh->def->maxForPosVel * (d = veh->def)->maxRVDelta + d->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[12]=('d assigned at slow, f7c/fast direct','','',
 '      VehicleDefinition *d;\n      float f = (%s / veh->def->maxForPosVel * veh->def->maxRVDelta + (d = veh->def)->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[13]=('d assigned in f7c; fast/slow use d','','',
 '      VehicleDefinition *d;\n      float f = (%s / (d = veh->def)->maxForPosVel * d->maxRVDelta + d->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[14]=('abs part separate float a, then d assigned in f7c','','',
 '      VehicleDefinition *d;\n      float a = %s;\n      float f = (a / (d = veh->def)->maxForPosVel * d->maxRVDelta + d->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[15]=('slow via comma d','','',
 '      VehicleDefinition *d;\n      float f = (%s / veh->def->maxForPosVel * veh->def->maxRVDelta + (d = veh->def, d->maxRVSlow)) * veh->part374.f14;\n'%ABS)
V[16]=('fast via comma d, slow d','','',
 '      VehicleDefinition *d;\n      float f = (%s / veh->def->maxForPosVel * ((d = veh->def), d->maxRVDelta) + d->maxRVSlow) * veh->part374.f14;\n'%ABS)

VH='   float speedFrac() { return (speed504 > 0.0f ? speed504 : -speed504) / def->maxForPosVel; }\n'
def ins(body): return body
V[17]=('Vehicle::speedFrac + Vehicle::rotAt(frac)','   float speedFrac() { return (speed504 > 0.0f ? speed504 : -speed504) / def->maxForPosVel; }\n   float rotAt(float frac) { return (frac * def->maxRVDelta + def->maxRVSlow) * part374.f14; }\n','',
 '      float f = veh->rotAt(veh->speedFrac());\n')
V[18]=('speedFrac + rotAt, rotAt without f14','   float speedFrac() { return (speed504 > 0.0f ? speed504 : -speed504) / def->maxForPosVel; }\n   float rotAt(float frac) { return frac * def->maxRVDelta + def->maxRVSlow; }\n','',
 '      float f = veh->rotAt(veh->speedFrac()) * veh->part374.f14;\n')
V[19]=('rotAt(abs) / f7c inside','   float rotAt(float s) { return (s / def->maxForPosVel * def->maxRVDelta + def->maxRVSlow) * part374.f14; }\n','',
 '      float f = veh->rotAt(%s);\n'%ABS)
V[20]=('speedFrac + free rate(frac, veh)','   float speedFrac() { return (speed504 > 0.0f ? speed504 : -speed504) / def->maxForPosVel; }\n','',
 '      float f = (veh->speedFrac() * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n')
V[21]=('abs inline Vehicle::absSpeed, frac in caller','   float absSpeed() { return speed504 > 0.0f ? speed504 : -speed504; }\n   float rotAt(float s) { return (s * def->maxRVDelta + def->maxRVSlow) * part374.f14; }\n','',
 '      float f = veh->rotAt(veh->absSpeed() / veh->def->maxForPosVel);\n')

ALT='struct VehAlt { char pad[0x204]; VehicleDefinition *def; };\n'
V[22]=('veh cast to unrelated VehAlt for f7c',ALT,'',
 '      float f = (%s / ((VehAlt*)veh)->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[23]=('veh cast VehAlt for fast/slow',ALT,'',
 '      float f = (%s / veh->def->maxForPosVel * ((VehAlt*)veh)->def->maxRVDelta + ((VehAlt*)veh)->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[24]=('VehAlt* a = (VehAlt*)veh local',ALT,'',
 '      VehAlt *a = (VehAlt*)veh;\n      float f = (%s / a->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[25]=('VehAlt with typed-different def (DefAlt*) cast',ALT.replace('VehicleDefinition *def','struct DefAlt *def')+'struct DefAlt { char pad[0x7c]; float f7c; };\n','',
 '      float f = (%s / ((VehAlt*)veh)->def->f7c * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[26]=('f7c via (char*)veh+0x204 deref? no: via VehAlt2 int offset members',ALT,'',
 '      float f = (%s / ((VehAlt*)veh)->def->maxForPosVel * ((VehAlt*)veh)->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)

SV="(self.vehicle->speed504 > 0.0f ? self.vehicle->speed504 : -self.vehicle->speed504)"
V[27]=('all via self.vehicle','','',
 '      float f = (%s / self.vehicle->def->maxForPosVel * self.vehicle->def->maxRVDelta + self.vehicle->def->maxRVSlow) * self.vehicle->part374.f14;\n'%SV)
V[28]=('f7c via self.vehicle, rest veh','','',
 '      float f = (%s / self.vehicle->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[29]=('f7c via veh, rest via self.vehicle','','',
 '      float f = (%s / veh->def->maxForPosVel * self.vehicle->def->maxRVDelta + self.vehicle->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[30]=('abs via self.vehicle, def via veh','','',
 '      float f = (%s / veh->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%SV)
V[31]=('self.vehicle f7c+fast, veh slow','','',
 '      float f = (%s / self.vehicle->def->maxForPosVel * self.vehicle->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)

SP='struct DefPtr { VehicleDefinition *p; VehicleDefinition *operator->() { return p; } operator VehicleDefinition *() { return p; } };\n'
V[32]=('def as smart pointer DefPtr operator->',SP,'',
 '      float f = (%s / veh->def->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
V[33]=('smart pointer, f7c via implicit conversion',SP,'',
 '      float f = (%s / ((VehicleDefinition *)veh->def)->maxForPosVel * veh->def->maxRVDelta + veh->def->maxRVSlow) * veh->part374.f14;\n'%ABS)
if len(sys.argv)>1: V={k:v for k,v in V.items() if str(k) in sys.argv[1:]}
# header variants
def hv(n):
    hh=h
    if n==1:
        hh=hh.replace('   VehicleDefinition *def;          // +0x204','   union { VehicleDefinition *def; void *data; };          // +0x204')
        assert 'void *data' in hh
    if n in (32,33):
        hh=hh.replace('   VehicleDefinition *def;          // +0x204','   DefPtr def;          // +0x204')
    if n==7:
        hh=hh.replace('class Vehicle : public SimMovement','inline float fabsf(float x) { return x > 0.0f ? x : -x; }\nclass Vehicle : public SimMovement')
    if V[n][1].startswith('struct'):
        hh=hh.replace('class Vehicle : public SimMovement',V[n][1]+'class Vehicle : public SimMovement')
    elif V[n][1]:
        k='   float turnLimit()'
        assert k in hh
        hh=hh.replace(k,V[n][1]+k)
    return hh
lab=open(R+'/work/vehdef1/labels.txt','a') if False else None
out=[]
for n,(l,_,_,b) in sorted(V.items()):
    s=src.replace(m.group(0),b)
    s=s.replace('#include "aiManeuver_p.h"',hv(n))
    open(R+'/work/vehdef1/code/t%02d.cpp'%n,'w').write(s)
    out.append('%02d %s\n'%(n,l))
open(R+'/work/vehdef1/labels.txt','a').write(''.join(out))
print(len(V))
