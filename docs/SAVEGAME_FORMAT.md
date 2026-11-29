# Saved game format (campaign saves)

Status 2026-11-16: **fully decoded from the save writer and loader.** Two saves parse to the
last byte with `scripts/parse_save.py`:
- `human15`: 121,517 bytes decoded, from an earlier chat upload;
- `savedGames\c`: 120,854 bytes decoded, from the owner's install.

Neither file is stored here. Field names are interpretations of the code, not original
identifiers. Game text (pilot bios, mission names) is not copied here.

## Code path (1.004 addresses)
| addr | name (reconstructed) | role |
|---|---|---|
| 0x546E2C | `SaveLoadDelegate::onSave` | builds `savedGames\%s`; asks to confirm if the file exists |
| 0x546BD4 | `SaveLoadDelegate::doSave` | checks the name (0x4C384C), then saves the global save object 0x774738 |
| 0x4C384C | `validateSaveName` | name must contain a character that isn't a space (char-type table 0x744ACA bit 8), and no reserved characters (string 0x6F10C0) |
| 0x55B348 | `SaveGame::saveToFile` | creates `savedGames\` if missing, then FileWStream → LZHWStream → `SaveGame::write` |
| 0x55B4B4 | `SaveGame::loadFromFile` | FileRStream → LZHRStream → `SaveGame::read`; sets the loaded flag at +0x16F0 |
| 0x55B838 / 0x55BC00 | `SaveGame::write` / `read` | top-level layout below |
| 0x5592E8 / 0x5598B8 | `SaveGame::Pilot::write` / `read` | one pilot record |
| 0x55A254 | `SaveGame::Campaign` constructor | object kept at save+0x190 |
| 0x55A4D4 / 0x55A82C | `SaveGame::Campaign::write` / `read` | campaign record |
| 0x55A050 / 0x55A0B0 | `SaveGame::Inventory::write` / `read` | one inventory |
| 0x55A110 | `SaveGame::Campaign::getInventory` | used by mission start code to check the pilot availability bytes |

The loader **rejects any version other than the build's own** (global 0x70D0A4 = 0x16), so
saves don't carry over between builds that bump that number.

## Container
The whole file is a single Darkstar LZH stream with no header: classic LZHUF
(`scripts/lzh_decode.py`), the same compressor as vehicle configs.

## Primitive types
- `u32`, `u8`, `f32`: little-endian.
- `str`: u32 length (including the terminating NUL), then that many bytes. Length 0 means an
  empty or null string.

## Layout
```
u32  version                      = 0x16
Pilot player                      save+0x04
u32  n; Pilot roster[n]           save+0x140 count, +0x14C array   (14 in both samples)
u32  n; Pilot others[n]           save+0x150 count, +0x15C array   (26 in both samples)
Campaign campaign                 *(save+0x190)
Inventory inventory               save+0x1B8 (the player's stock)
str  logo                         save+0x16E8   e.g. a logos\*.bmp
str  squadName                    save+0x16EC
4 × { u32 len; u8 data[len] }     save+0x170.. (ptr,len) pairs: squad vehicle configs
3 × i32 squadSlot                 save+0x164..+0x16C: index into roster[], -1 = empty
u32  n; n × (str, str)            save+0x1A4: the `$mission::` script variables (name, value); see below
u32  n; n × str                   save+0x1B4: mission names (16 in human15, 2 in c)
```
The text-pair list (lab LN-024, LN-025, 2026-11-29; 1.003r test client, not checked on retail 1.000): a save made on the
campaign screen after `$claude_gc = 5; $playerNum.claude_gc = 6; $mission::claude_gc = 7;` held one pair,
`$mission::claude_gc` = `7`; the plain and `$playerNum.` variables are not saved. `gameSave(name)` called from a mission
script works (returns True, file in `savedGames\`), but that save holds the campaign as the mission began (0 pairs, the
running mission as current) and loading it restarts that mission. `parse_save.py` read both files to the last byte.

Each squad vehicle blob is a vehicle object in the standard config format
(`VEHICLE_CONFIG_FORMAT.md`: `HERC` tag etc.). An empty slot has length 0.

### Pilot (0x5592E8)
```
u32  id                          +0x0C
str  name                        +0x20
str  ?                           +0x24  (e.g. a faction or call-sign string)
str  ?                           +0x28
str  ?                           +0x1C  (face bitmap; empty for the player)
str  ?                           +0x2C
u32  ?                           +0x14
u32  ?                           +0x18
u8   ?                           +0x10  (1 for roster pilots)
f32  ai[10]                      +0xF0..+0x114  the 10 AI pilot fields, table below
u8   ?, ?                        +0x30, +0x31
str  strings[8]                  +0x118..+0x134
u8   hasExtra
  if hasExtra: str first (+0x34), then str × 45 (+0x3C..)
```

**The 10 floats are the scripted `Pilot` fields** (identified 2026-11-16). The `Pilot` data-block
registration (0x554998, through 0x555FA8) binds each script field name to these offsets, in
this order. The meanings come from the owner's M.I.B. scripting tutorial (community
documentation, not stored here), summarised; the `ai` code findings are from `AI_BAYES_NETS.md`.

| offset | field | tutorial's description | sample roster value |
|---|---|---|---|
| +0xF0 | skill | how good the pilot is; 0.1 easiest to 2.0 hardest | 0.8 |
| +0xF4 | accuracy | how accurately it fires; 0.1–2.0 | 0.5 |
| +0xF8 | aggressiveness | 0.1 least to 2.0 most aggressive | 0.7 |
| +0xFC | activateDist | metres at which it senses an enemy and engages ("radar range") | 500 |
| +0x100 | deactivateBuff | metres beyond activateDist at which it stops attacking | 200 |
| +0x104 | targetFreq | seconds between checks for a nearby enemy | 1 |
| +0x108 | trackFreq | seconds between aim re-checks; the tutorial recommends 0, saying higher values make the AI inaccurate | 0.2 |
| +0x10C | fireFreq | seconds between firing decisions; lower fires more often | 0.2 |
| +0x110 | LOSFreq | seconds between line-of-sight checks | 0.33 |
| +0x114 | orderFreq | seconds between checks for new orders | 8 |

Code cross-checks:
- skill and aggressiveness are fed straight into the maneuver and retreat nets as probabilities, so the tutorial's 2.0 maximum pushes them outside 0–1 (`AI_BAYES_NETS.md`, "Bugs").
- The four `*Freq` fields presumably drive the `aiThink` schedules; how is not yet traced.
- The tutorial's ranges (0.1–2.0) are its authors' advice; the registration does not clamp them.

### Campaign (0x55A4D4)
```
str × 5          +0x0C +0x10 +0x18 +0x1C +0x20: campaign folder, faction, scan/encyclopedia databases, current mission id
u8               +0x30
str × 3          +0x24 +0x28 +0x2C: intro recording, intro and finale videos
u8               +0x14
u32  10          (constant: the count is written as 10)
Inventory × 10   +0x34 + i*0x1530
u32 ×3           +0xFE78, +0xFE74, +0xFE7C
str × 2          +0xFE88, +0xFE8C (team colour, faction display name)
```

### Inventory (0x55A050), class `SaveGame::Inventory`
RTTI size 5,424 = 0x1530 = a 16-byte `DataBlockBase` header plus the 5,408 bytes written:
| offset | bytes | meaning | evidence |
|---|---|---|---|
| +0x10 | u32[256] | vehicle stock, indexed by vehicle id | read as `inv+0x10 + id*4` by the vehicle-lab count helper 0x4ECCD0 |
| +0x410 | u32[1024] | component and weapon stock, indexed by item id | 0x4ECC80 reads it; 0x4ECD18 decrements the old part and increments the new one when a part is swapped |
| +0x1410 | u8[256] | not identified | |
| +0x1510 | u8[32] | pilot available, indexed by pilot id | mission start (0x536xxx area) clears a pilot's flag when this byte is 0 |

The "~59 KB mostly-zero block" from the first pass was these ten campaign inventories:
mostly empty, with a few filled in (in `human15`, inventories 3, 6, 8 and 9).

## Checks
- Both samples parse with no bytes left over, and every count and length lines up.
- `human15`: the squad slots are roster indices `[8, 1, 2]`, and the four squad vehicles are `HERC` blobs.
- `c`: a fresh save, with empty squad slots `[-1, -1, -1]` and one squad vehicle.
- The weapon list in a vehicle config is per hardpoint, with 0 for an empty hardpoint
  (e.g. `[102, 0, 108, 108, 0, 0]`).

## Open
- The 8 trailing pilot strings, the 46 "extra" strings, the pilot u32s/bytes (+0x10..+0x18,
  +0x30/+0x31), inventory +0x1410, and campaign +0xFE74..+0xFE7C (the two large values
  look like timestamps or play-time counters).
- Map the vehicle and component stock ids to the `dat*.cs` / `defaultVehicles.cs` tables.
