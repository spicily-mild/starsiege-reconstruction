"""vehcust helper: pending header edit 2 (extern labInventory)."""
p='recon/include/vehCustController_p.h'
s=open(p).read()
if 'extern Inventory labInventory' not in s:
    s=s.replace('// ---- helper functions of other files','extern Inventory labInventory;                // retail 0x720d64 (file-level, constructed by the static constructor 0x4f26b4; GUESS name)\n\n// ---- helper functions of other files',1)
open(p,'w').write(s)
