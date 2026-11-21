# Vehicle configuration format (.fvh / .veh, mission vehicles, network loadouts)

Reconstructed 2026-11-15 from the binary plus sample data: `Recluse.fvh`,
`Platinum_Guard_Executioner.fvh`, and the six `HERC` objects in `war_martian_standoff.mis`.
Field names are interpretations, not original names.

## Container
A persistent object: `tag[4]` (`HERC`, `TANK`, …), u32 size, u32 version (0 in all samples),
then an **LZH-compressed** payload. `Herc::read` (0x4A81EC) constructs an `LZHRStream`
(0x570B08) over the input, calls `Vehicle::read` (0x484B58) through it, then destroys it
(0x570B68). The compression is Darkstar's LZH: classic LZHUF with a 4 KB window,
60-byte lookahead, threshold 2, adaptive Huffman, the window pre-filled with spaces,
and no length header. `scripts/lzh_decode.py` is an independent decoder for it.
It decodes all 8 samples into well-formed records.

## Decoded record (start)
| offset | type | meaning | evidence |
|---|---|---|---|
| 0x00–0x13 | — | object header; +0x0C = 0xFFFFFFFF in loadout files | same in all samples |
| 0x14 | u8 | always 6 | constant; purpose unknown |
| 0x15 | u8 | **vehicle id** | Recluse = 26, Platinum Executioner 2 = 56, matching `defaultVehicles.cs` |
| 0x16 | u8 | number of mount points (8 in all samples) | |
| 0x17 | u16[n] | **mountable id per mount point** | every id falls in a component range from `dat*.cs`, in mount-point order (e.g. engine, reactor, computer, shield, armor, sensor, …) |
| next | 4 bytes | `01 01 01 01` or `01 01 01 04` | unknown flags |
| next | 4 bytes | zero | |
| next | u8 + u8[n] | **hardpoint count, weapon id per hardpoint** (0 = empty) | ids match `newWeapon` ids and the vehicle's faction; save-game Hercs show empty slots as 0 |

Component id ranges (from `newEngine`, `newReactor`, … in the scripts): 100–143 engine,
200–230 reactor, 300–333 shield, 400–434 sensor, 800–807 computer, 810–813 ECM,
820 thermal diffuser, 830–831 cloak, 840 modulator, 845–870 capacitor, 850 amplifier,
860–914 misc mountables, 865 battery, 880–885 booster, 890 repair, 926–931 armor.

**Validation on 22 loadout files** (20 more `.fvh` supplied later: Terran, Knight, Cybrid,
Metagen, Rebel and special vehicles, both Hercs and tanks). All 22 decode. In 22/22 the
vehicle id matches the vehicle the file is named after (e.g. Dreadlock = 32 "Dreadnought
Tank", Harabec's Predator = 41). Every record has 8 mount points and the constant byte 6.
Structural patterns:
- Hercs always have a shield in mount 4 (engine, reactor, computer, **shield**, armor, sensor, …).
- Tanks never carry a shield (engine, reactor, computer, **armor**, sensor, …).
- The Disruptor tanks list a single weapon, id 3 (the Disrupter): a fixed main gun.

**`.veh` files** (`Outrider_Emancipator_dsdv.veh` = vehicle 52 Pirate's Emancipator,
`Olympian_jj.veh` = 33 Rebel Olympian) use the same container and record. A mount id of 0
means an empty mount point. After the weapon list they carry a tail:
- a block of zero bytes;
- a count byte followed by that many `01` bytes (likely per-weapon fire-group/link flags);
- a u32-length-prefixed skin path (`skins\eman_cow.bmp`);
- a u32-length-prefixed custom vehicle name.

Mission vehicles carry more data after the weapon list (likely AI and path state). That
part is not decoded yet. `Vehicle::read` (0x484B58) is the place to name each field properly.

`scripts/decode_vehicle_config.py <file…>` prints these fields for `.fvh`/`.veh` files and
for vehicle objects inside `.mis` files.

## Full record layout and a builder (2026-11-21)
The record is exactly what `Vehicle::write` (0x48194c, byte-exact in the reconstruction since 2026-11-21) writes, followed by one
byte `01` from `Herc::write` / `Tank::write`. This replaces the guessed reading of the bytes after the mounts above (the "4 bytes,
4 zero bytes" are three bools, then a u32, then an empty one-byte-length string):

| field | type | notes |
|---|---|---|
| header | 20 B | `SimMovement::write`; stock files: 12 zero bytes, `ff ff ff ff`, 4 zero bytes |
| marker | u8 | **6** = the retail record version (pre-release files carry 2 or 4 and another layout) |
| vehicle id | u8 | |
| mounts | u8 n + u16[n] | n = the vehicle datablock's mount points (8 in every sample) |
| flags | 3 x u8 | bools (Vehicle +0x5d8 bits 0x10, 0x20, 0x40); 1 1 1 in samples |
| unk428 | u32 | 1 in samples |
| name338 | u8 len + chars | empty in samples |
| weapons | u8 n + u8[n] | `WeaponArray::writeSelection`; weapon id per hardpoint, 0 = empty |
| position, heading | 3 x f32, f32 | 0 in loadout files |
| fire groups | u8 n + 3 x u8 each | per weapon mount: member of group 1/2/3 (stock .fvh: n = 0) |
| skin | bool, then u32 len + chars | the custom skin path, e.g. `skins\eman_cow.bmp` |
| unk9bc | u32 | |
| name | u32 len + chars | the custom vehicle name (e.g. `Rock's Judge.veh`) |
| end | u8 | 1 (Herc/Tank write) |

**Compression detail:** the writer pads the last byte with zero bits and then writes one more zero byte, always. A decoder that
runs to the end of the input (as `lzh_decode.py` does) can turn that padding into one extra symbol: the `01 74` ending of 100 of the
117 records is the real `01` plus a decoded `t` that the game never reads.

**Tools:** `scripts/lzh_encode.py` (the encoder) and `scripts/build_vehicle_config.py` (`dump FILE` to an editable JSON spec,
`build spec.json OUT.veh`, `check FILE...`). Gate: of the 117 distinct vehicle files held here (217 with duplicates), all 84 of
record version 6 are byte-identical after dump + build; the encoder alone reproduces all 117 payloads. 33 files of the older versions
(2: 4 files from the 1998 pre-releases; 4: 29 files of `pick_oct28`) are refused, not misread. A built vehicle for multiplayer must
stay at 255 B or less after the 8-byte container header (the loadout length is sent in 8 bits); `build` warns.

## The same format in other places
- **Saved games:** the four squad vehicles are stored as length-prefixed blobs in this
  format (`SAVEGAME_FORMAT.md`).
- **Multiplayer loadouts: `PlayerSelectVehicleEvent` (event 0x457).** See below.

## Multiplayer vehicle selection (`PlayerSelectVehicleEvent`, 0x457)
Decoded 2026-11-16 from the Ghidra export, and checked against the four shipped recordings.

**Wire format** (pack 0x423C94, unpack 0x423BF0, after the common SimEvent address 0x590D44):
```
u32  playerId            event+0x28   (2048 + n; matches the ids in PlayerInfoEvent)
flag hasVehicle
  int(8) length          event+0x20
  u8[length]             event+0x24   a persisted vehicle object in the format above
```
The length is sent in 8 bits, so a loadout must compress to **255 bytes or fewer**. The
samples are 56–134 bytes.

**Check.** The recordings carry 107 of these events with 64 distinct blobs: 54 `HERC` and
10 `TANK`. All 64 decode with `decode_vehicle_config.py` (write each blob to a file first).
26 of them carry the `.veh` tail with a custom skin path (e.g. `skins\…bmp`), so player skins
travel inside the loadout. `scripts/ssnet.py` now prints `player` and `blob` for this event.

**Flow (reconstructed names):**
1. **Client sends.** In the wait room, when the vehicle control (GUI tag 0x2259C) has
   changed, `WaitRoomDelegate` (0x541338) gets the blob from it (0x4F66E8) and calls
   `PlayerManager::sendSelectVehicle` (0x422AE8). That builds the event (constructor
   0x423B00, which copies the blob) addressed to the PlayerManager (object id 627 = 0x273).
2. **Server receives.** `PlayerManager::processEvent` (0x42077C), case 0x457, calls
   `PlayerManager::setPlayerVehicle` (0x422FB0):
   - it loads the blob into a temporary vehicle object (0x46AD58: memory stream, then read
     the persisted object) and keeps the vehicle id in the player record (+0xC0);
   - if this is the server and **`$server::FactoryVehOnly`** is set, it throws away the
     player's loadout: it builds a new stock `Herc` (0x49E7D0) or `Tank` (0x43160C) of the
     same vehicle id and serialises that instead (0x47B1E0, into a 0x200-byte memory
     stream). Otherwise it stores the player's blob unchanged;
   - the stored blob is kept in the player record at +0xDC (length) and +0xE0 (data).
3. **Server rebroadcasts.** It sends a new `PlayerSelectVehicleEvent` with the stored blob
   to every connected player (the list at PlayerManager+0x474). A player who joins later
   receives every existing player's blob from 0x41F4F8 (the `player::onAdd` path) via
   0x423BA8.
4. **Other clients** store the blob in the same player record and refresh the player list
   (0x422E78).

So the server is the only place a loadout can be checked, and the only check here is the
`FactoryVehOnly` swap. Nothing in this path validates components or weapons against the
vehicle. Any further checks would have to happen when the vehicle is spawned (not traced yet).
