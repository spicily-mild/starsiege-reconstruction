# Script changes in the loose (patched) files vs `scripts.vol`

Compared 2026-11-15: six loose `.cs` files the user supplied against the same names in
`scripts.vol`. Comparison is by parsed command calls, comments ignored. The files are game
data, so this page records only what changed, not their contents.

| file | calls (vol → loose) | change |
|---|---|---|
| `datWeapon.cs` | 364 → 448 | +10 weapon definitions, no removals |
| `datProjectile.cs` | 40 → 49 | +9 projectiles, 2 retuned |
| `datHerc_rb_eman.cs` | 48 → 52 | Emancipator: MaxMass 40 → 300, all hard and mount points enlarged to size X |
| `datFlyer_kn_bans.cs` | 41 → 42 | Knight's Banshee made pilotable (`vehiclePilotable`), MaxMass 65 → 50, rotation rates tripled, mounts enlarged to XL, `hardPointSpecial` lines removed |
| `datFlyer_cy_advo.cs` | 35 → 35 | Advocate: `flyerNav` taxiRange 150 → 0, shortRange 400 → 500 |
| `defaultVehicles.cs` | (not in `scripts.vol`) | new file: `allowVehicle` list enabling or disabling vehicles by id |

**New weapon ids** (`newWeapon`): 5 (Seismic Probe), 151 Cure Laser, 152 Damocles,
153 Gatling Gun, 154 Thundershock, 155 Self Destruct Charge, 156 Machete,
157 Finger of God (edited), 158 Hornet missile pack, 159 Liliputian Mines, plus Mayfly missiles.
The weapon entries are marked `{ edited }` in the file.

**Id 157 is used twice** (Finger of God and Mayfly). Whichever loads last probably
overwrites the other. This looks like a bug in the patched data.

**New or changed projectiles:** bullet GATL (53); missiles HRNT (57) and MFLY (59);
beams MACH (56), THUN (54), CURE (51, negative damage, i.e. healing), DAMO (52);
mine LILP (58); bomb SLFD (55). FOG (46) now tracks its target, with damage 750 → 550.
SGUN (50) damage 200 → 100 and effect vs shield 1.00 → 0.25.

Meaning for the code work: these are data changes only. The weapon and projectile
handlers in `DatPlugin` (see `definition_layouts.md`) parse them unchanged. Patch
changes to the *exe* still need an unpatched exe or the patch notes to separate.
