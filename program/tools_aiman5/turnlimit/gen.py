#!/usr/bin/env python3
"""Round of spellings for Vehicle's turn-rate inline (retail 1.000: 21 sites with two back-to-back loads of Vehicle::def, +0x204:
0x426d80, 0x426f6c, 0x4272d8 in the AI maneuver file, five in Tank file C, thirteen in the Herc float file).
usage (repo root): python3 -I work/lead_tl/gen.py ; then run.sh. Writes code/aiManeuver_p.h (a copy with #if TL == n blocks)
and code/tNN.cpp (p17 with `float f = veh->turnLimit();`). Scratch only: nothing in recon/include changes."""
import re, os, sys
R = os.getcwd()   # run from the repo root (kept copy of work/lead_tl/gen.py)
h = open(R + '/recon/include/aiManeuver_p.h').read()
ABS = '(speed504 > 0.0f ? speed504 : -speed504)'
DEFS = {  # n: (extra members of VehicleDefinition, text before class Vehicle, turnLimit body, label)
 1: ('', '', 'return (%s / def->f7c * def->f8c + def->f88) * part374.f14;' % ABS, 'control: plain members'),
 2: ('float rotVel(float frac) { return frac * f8c + f88; }', '', 'return def->rotVel(%s / def->f7c) * part374.f14;' % ABS, 'def->rotVel(frac)'),
 3: ('', 'inline float rotVelF(float frac, VehicleDefinition *d) { return frac * d->f8c + d->f88; }', 'return rotVelF(%s / def->f7c, def) * part374.f14;' % ABS, 'free (frac, d)'),
 4: ('', 'inline float rotVelF(VehicleDefinition *d, float frac) { return frac * d->f8c + d->f88; }', 'return rotVelF(def, %s / def->f7c) * part374.f14;' % ABS, 'free (d, frac)'),
 5: ('', 'inline float rotVelF(float frac, const VehicleDefinition &d) { return frac * d.f8c + d.f88; }', 'return rotVelF(%s / def->f7c, *def) * part374.f14;' % ABS, 'free (frac, const Def &)'),
 6: ('', 'struct DefPosView { char pad[0x7c]; float maxFor; };', 'return (%s / ((DefPosView *)def)->maxFor * def->f8c + def->f88) * part374.f14;' % ABS, 'f7c through another pointer type'),
 7: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; };', 'return (%s / ((DefArr *)def)->pos[1] * ((DefArr *)def)->rot[2] + ((DefArr *)def)->rot[1]) * part374.f14;' % ABS, 'arrays pos[3], rot[3]'),
 8: ('', 'struct DefNest { char pad[0x78]; struct { float mn, fwd, rev; } pos; struct { float mn, slow, fast; float at(float frac) { return frac * fast + slow; } } rot; };', 'return (%s / ((DefNest *)def)->pos.fwd * ((DefNest *)def)->rot.fast + ((DefNest *)def)->rot.slow) * part374.f14;' % ABS, 'nested structs pos, rot'),
 9: ('', 'struct DefNest { char pad[0x78]; struct { float mn, fwd, rev; } pos; struct { float mn, slow, fast; float at(float frac) { return frac * fast + slow; } } rot; };', 'return ((DefNest *)def)->rot.at(%s / ((DefNest *)def)->pos.fwd) * part374.f14;' % ABS, 'nested rot.at(frac)'),
 10: ('', '', 'float frac = %s / def->f7c; return (frac * def->f8c + def->f88) * part374.f14;' % ABS, 'two statements'),
 11: ('', '', 'return part374.rotVel(speed504, def->f7c, def->f8c, def->f88);', 'part374.rotVel(speed, three floats)'),
 12: ('', '', 'return part374.rotVelD(speed504, def);', 'part374.rotVelD(speed, def)'),
 13: ('', '', 'return part374.rotVelR(speed504, def->f7c, def->f8c, def->f88);', 'part374.rotVelR(speed, three const float &)'),
 14: ('float maxFor() { return f7c; } float rotVel(float frac) { return frac * f8c + f88; }', '', 'return def->rotVel(%s / def->maxFor()) * part374.f14;' % ABS, 'def->rotVel(ABS / def->maxFor())'),
 15: ('', '', 'return part374.rotVelD2(speed504 / def->f7c, def);', 'part374.rotVelD2(speed / maxFor, def): abs inside'),
 16: ('', 'inline float absF(float x) { return x > 0.0f ? x : -x; }\ninline float rotVelF(float frac, VehicleDefinition *d) { return frac * d->f8c + d->f88; }', 'return rotVelF(absF(speed504) / def->f7c, def) * part374.f14;', 'absF inline + free (frac, d)'),
 # round 2: which form keeps a pointer TEMP on the maxForPosVel side, set after the |speed| test
 17: ('', '', 'return (%s / getDef()->f7c * def->f8c + def->f88) * part374.f14;' % ABS, 'getDef()->f7c, others direct', 'VehicleDefinition *getDef() { return def; }'),
 18: ('', 'struct DefBaseV { virtual ~DefBaseV(); };', 'return (%s / getDef()->f7c * def->f8c + def->f88) * part374.f14;' % ABS, 'nested cast accessor for f7c', 'DefBaseV *getBase() { return (DefBaseV *)def; } VehicleDefinition *getDef() { return (VehicleDefinition *)getBase(); }'),
 19: ('', '', 'return (%s / getDef()->f7c * getDef()->f8c + getDef()->f88) * part374.f14;' % ABS, 'all three through getDef()', 'VehicleDefinition *getDef() { return def; }'),
 20: ('', '', 'return (%s / def->f7c * getDef()->f8c + getDef()->f88) * part374.f14;' % ABS, 'f8c, f88 through getDef()', 'VehicleDefinition *getDef() { return def; }'),
 21: ('float vel(bool fwd) { return fwd ? f7c : f80; }', '', 'return (%s / def->vel(true) * def->f8c + def->f88) * part374.f14;' % ABS, 'def->vel(true): this used twice, folds'),
 22: ('', 'inline float velF(VehicleDefinition *d, bool fwd) { return fwd ? d->f7c : d->f80; }', 'return (%s / velF(def, true) * def->f8c + def->f88) * part374.f14;' % ABS, 'free velF(def, true)'),
 23: ('', 'struct DefA { virtual ~DefA(); char pad04[0x78 - 4]; float f78, f7c, f80; }; struct DefB : DefA { float f84, f88, f8c; };', 'return (%s / ((DefB *)def)->f7c * ((DefB *)def)->f8c + ((DefB *)def)->f88) * part374.f14;' % ABS, 'f7c in a base class of the definition'),
 24: ('', 'struct DefA { virtual ~DefA(); char pad04[0x78 - 4]; float f78, f7c, f80; float maxFor() { return f7c; } }; struct DefB : DefA { float f84, f88, f8c; };', 'return (%s / ((DefB *)def)->maxFor() * ((DefB *)def)->f8c + ((DefB *)def)->f88) * part374.f14;' % ABS, 'base-class inline maxFor()'),
 25: ('float rotVel(float frac) { return frac * f8c + f88; } float vel(bool fwd) { return fwd ? f7c : f80; }', '', 'return def->rotVel(%s / def->vel(true)) * part374.f14;' % ABS, 'def->rotVel(ABS / def->vel(true))'),
 26: ('float fracOf(float s) { return s / f7c; }', '', 'return (def->fracOf(%s) * def->f8c + def->f88) * part374.f14;' % ABS, 'def->fracOf(ABS) by value'),
 27: ('', '', 'return (speedFrac() * def->f8c + def->f88) * part374.f14;', 'Vehicle::speedFrac() inline', 'float speedFrac() { return %s / def->f7c; }' % ABS),
 28: ('', 'inline float fracF(float s, VehicleDefinition *d) { return s / d->f7c; }', 'return (fracF(%s, def) * def->f8c + def->f88) * part374.f14;' % ABS, 'free fracF(ABS, def)'),
 # round 3: retail's matched double loads (0x42624d plain `zone98->spot[i].y - zone98->spot[a].y`; 0x4d5d09 Tribes' two reference locals from menuItems[i]) are bases of INDEXED accesses
 29: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; float pv(int i) { return pos[i]; } };', 'return (%s / ((DefArr *)def)->pv(1) * def->f8c + def->f88) * part374.f14;' % ABS, 'def->pv(1): array through an inline with an index parameter'),
 30: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; float pv(int i) { return pos[i]; } };' + ' inline float pvF(DefArr *d, int i) { return d->pos[i]; }', 'return (%s / pvF((DefArr *)def, 1) * def->f8c + def->f88) * part374.f14;' % ABS, 'free pvF(def, 1)'),
 31: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; float pv(int i) { return pos[i]; } };', 'return (%s / maxVel(1) * def->f8c + def->f88) * part374.f14;' % ABS, 'Vehicle::maxVel(1) -> def->pos[i]', 'float maxVel(int i) { return ((DefArr *)def)->pos[i]; }'),
 33: ('', '', 'return (%s / (&def->f78)[1] * def->f8c + def->f88) * part374.f14;' % ABS, '(&def->f78)[1]'),
 34: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; float pv(int i) { return pos[i]; } };' + ' static const int PV_FWD = 1;', 'return (%s / ((DefArr *)def)->pos[PV_FWD] * def->f8c + def->f88) * part374.f14;' % ABS, 'pos[static const int]'),
 35: ('', 'struct DefArr { char pad[0x78]; float pos[3]; float rot[3]; float pv(int i) { return pos[i]; } };' + ' enum { PV_MIN, PV_FWD, PV_REV };', 'return (%s / ((DefArr *)def)->pos[PV_FWD] * def->f8c + def->f88) * part374.f14;' % ABS, 'pos[enum]'),
 # round 4b: accessors that return a REFERENCE (Tribes' matched double load 0x4d5d09 comes from two `T &x = vec[i]->m;` lines)
 45: ('float &maxFor() { return f7c; }', '', 'return (%s / def->maxFor() * def->f8c + def->f88) * part374.f14;' % ABS, 'def->maxFor() returns float &'),
 46: ('', '', 'return (%s / getDef().f7c * def->f8c + def->f88) * part374.f14;' % ABS, 'getDef() returns Def &, f7c only', 'VehicleDefinition &getDef() { return *def; }'),
 47: ('', '', 'return (%s / def->f7c * getDef().f8c + getDef().f88) * part374.f14;' % ABS, 'getDef() &, f8c and f88', 'VehicleDefinition &getDef() { return *def; }'),
 48: ('', '', 'return (%s / getDef().f7c * getDef().f8c + getDef().f88) * part374.f14;' % ABS, 'getDef() &, all three', 'VehicleDefinition &getDef() { return *def; }'),
 49: ('', '', 'return (%s / maxFor() * def->f8c + def->f88) * part374.f14;' % ABS, 'Vehicle::maxFor() returns float &', 'float &maxFor() { return def->f7c; }'),
}
P374 = '''      float rotVel(float speed, float mx, float fast, float slow) { return ((speed > 0.0f ? speed : -speed) / mx * fast + slow) * f14; }
      float rotVelD(float speed, VehicleDefinition *d) { return ((speed > 0.0f ? speed : -speed) / d->f7c * d->f8c + d->f88) * f14; }
      float rotVelD2(float frac, VehicleDefinition *d) { return ((frac > 0.0f ? frac : -frac) * d->f8c + d->f88) * f14; }
      float rotVelR(float speed, const float &mx, const float &fast, const float &slow) { return ((speed > 0.0f ? speed : -speed) / mx * fast + slow) * f14; }
'''
old_tl = re.search(r'^   float turnLimit\(\) \{.*\}\n', h, re.M).group(0)
tl = ''.join('#%s TL == %d\n   %s\n   float turnLimit() { %s }\n' % ('if' if i == 0 else 'elif', n, DEFS[n][4] if len(DEFS[n]) > 4 else '', DEFS[n][2]) for i, n in enumerate(sorted(DEFS))) + '#endif\n'
h2 = h.replace(old_tl, tl)
cd = 'class VehicleDefinition { public: virtual ~VehicleDefinition();'
assert h2.count(cd) == 1
ex = ''.join('#if TL == %d\n   %s\n#endif\n' % (n, DEFS[n][0]) for n in sorted(DEFS) if DEFS[n][0])
h2 = h2.replace(cd, cd + '\n' + ex)
pre = ''.join('#if TL == %d\n%s\n#endif\n' % (n, DEFS[n][1]) for n in sorted(DEFS) if DEFS[n][1])
cv = 'class Vehicle : public SimMovement'
assert h2.count(cv) == 1
h2 = h2.replace(cv, pre + cv)
a = '      float accel()\n'
assert h2.count(a) == 1
h2 = h2.replace(a, P374 + a)
src = open(R + '/recon/program/code/aiManeuver_p17.cpp').read()
m = re.search(r'      VehicleDefinition \*d = veh->def;.*\n      float f = .*\n', src)
base = src.replace(m.group(0), '      float f = veh->turnLimit();\n')
for n in sorted(DEFS):
    assert base.count('#include "aiManeuver_p.h"') == 1
    open(R + '/work/lead_tl/code/t%02d.cpp' % n, 'w').write('#define TL %d\n' % n + base.replace('#include "aiManeuver_p.h"', h2))   # the header pasted in: bcc32 takes "aiManeuver_p.h" from the include path, not from the source's folder (measured: 16 variants came out equal)
open(R + '/work/lead_tl/labels.txt', 'w').write(''.join('%02d %s\n' % (n, DEFS[n][3]) for n in sorted(DEFS)))
print(len(DEFS), 'variants written')
