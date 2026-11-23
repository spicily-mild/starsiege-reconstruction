"""vehcust helper: cut the whole-file draft recon/program/code/vehCustController.cpp into parts vehCustController_pN.cpp.
usage: mkparts.py            (spec in PARTS below: part name -> (first retail address, [function addresses in order], includes comment))
Each function block of the draft starts at a line '// 0xADDR' and runs to the next such line; stray namespace lines are dropped; the
member functions and the SimGui helpers go into namespace SimGui, the vehicleLab_* functions are global."""
import re, sys
SRC = 'recon/program/code/vehCustController.cpp'
txt = open(SRC).read().split('\n')
blocks = {}; cur = None; buf = []
for l in txt:
    m = re.match(r'// 0x([0-9a-f]{6})\b', l)
    if m:
        if cur: blocks[cur] = buf
        cur = m.group(1); buf = [l]
    elif cur:
        buf.append(l)
if cur: blocks[cur] = buf
def clean(b):
    b = list(b)
    while b and b[-1].strip() in ('', '};', '{', 'namespace SimGui'): b.pop()
    return b
GLOBAL = {'4eebc4', '4eec60', '4ef150', '4ef76c', '4f0a6c'}
PARTS = {
  'p1': ('4eea24', ['4eea24', '4eea54', '4eea8c', '4eeae8'], 'onAdd, onRemove, onWake and isCampaignGame'),
  'p2': ('4eebb8', ['4eebb8', '4eebc4', '4eec60'], 'countVehicle, vehicleLab_unload and vehicleLab_check'),
  'p3': ('4ef06c', ['4ef06c', '4ef088'], 'swapComponent and swapWeapon'),
  'p4': ('4ef150', ['4ef150', '4ef274'], 'vehicleLab_prepare and onDeleteNotify'),
  'p5': ('4ef5f8', ['4ef5f8'], 'setVehicleFromMemory'),
  'p6': ('4ef844', ['4ef844'], 'setTeamMode'),
  'p7': ('4f0900', ['4f0900', '4f09d8'], 'setPanelVisible and hasChildren'),
  'p8': ('4f0a6c', ['4f0a6c'], 'vehicleLab_getVehicleFileNames'),
  'p9': ('4f10c0', ['4f10c0'], 'rebuildAndSelect'),
  'p10': ('4f20fc', ['4f20fc', '4f211c', '4f21f0', '4f22fc', '4f240c', '4f24d4', '4f25dc'], 'saveVehicle, inspectRead, inspectWrite, limitMessage, refreshPanel, write and read'),
}
only = sys.argv[1:] 
for name, (first, addrs, what) in PARTS.items():
    if only and name not in only: continue
    out = ['// Reconstruction (retail 1.000), Starsiege-only: part %s of vehCustController.cpp (the whole-file draft holds the bounds, the evidence and the functions that do not' % name[1:],
           '// match yet): retail 0x%s from %s. Names are GUESSES (vehCustController_p.h). A part has no constructor, so it emits no vtable.' % (first, what),
           '#include "vehCustController_p.h"', ''] + (['#define IDITG_VEHCUST 0x10c8f2   // the description tag every inspect value of this control carries (GUESS name)', ''] if name == 'p10' else [])
    inns = False
    for a in addrs:
        b = clean(blocks[a])
        g = a in GLOBAL
        if not g and not inns: out.append('namespace SimGui\n{\n'); inns = True
        if g and inns: out.append('};\n'); inns = False
        out += b + ['']
    if inns: out.append('};')
    open('recon/program/code/vehCustController_%s.cpp' % name, 'w').write('\n'.join(out) + '\n')
    print(name, 'written', addrs)
