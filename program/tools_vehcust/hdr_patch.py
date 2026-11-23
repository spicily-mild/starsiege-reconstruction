"""vehcust helper: apply pending header edits (the guard hook refuses writes to recon/include while a check_state runs: rerun until it passes)."""
p='recon/include/vehCustController_p.h'
s=open(p).read()
if 'setMarker' not in s:
    s=s.replace('''   void showFile(const char *name);                    // 0x4ede44 (GUESS 0.2)''','''   void showFile(const char *name);                    // 0x4ede44 (GUESS 0.2)
   void setMarker(Point3F *pos);                       // 0x4ebc54 (GUESS 0.2: marks the position of the selected weapon mount; 0 = none)''')
if 'sub_494ee0' not in s:
    s=s.replace('''struct LabPlayerRep''','''TMat3F *sub_494ee0(WeaponMount *m);           // 0x494ee0 (WeaponMount::getTransform in Weapon.h; vehicle_p.h's WeaponMount has no members)
struct LabPlayerRep''',1)
open(p,'w').write(s)
