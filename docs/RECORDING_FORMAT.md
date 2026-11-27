# Starsiege recording (`.rec`) format

Status: **all four shipped recordings, and the demo's `war_1.rec`, parse byte-for-byte to the end** (`scripts/parse_recording2.py`). Decoded on 2026-11-16 from the Ghidra decompilation of the 1.004 exe. This describes behaviour reconstructed from the binary; it is not original source.

| file | size | frames | packets | player records |
|---|---|---|---|---|
| urban onslaught.rec | 245,717 | 9,002 | 2,525 | 9,182 |
| war!.rec | 433,846 | 7,495 | 2,187 | 4,626 |
| cybrid_vs_human_450mhz_required.rec | 703,939 | 10,244 | 2,699 | 9,402 |
| cybrid_vs_human_450mhz_required0.rec | 676,610 | 9,281 | 2,447 | 7,804 |
| demo `war_1.rec` (protocol 1.000, from `Starsiege - Demo.exe`) | 453,070 | | 1,760 | |

## Two modes
`Net::PacketStream` (the recorder state is at +0x9E8: 2 = recording, 3 = playback) writes one of two layouts, chosen by the global flag at 0x73C8D8:
- **Timed** (flag 0): each record is preceded by a u32 time in ms since the start (rounded down to 32 ms). The reader (0x690DB8) waits until that time. The end marker is u32 0xFFFFFFFF.
- **Frame-stepped** (flag set): there are no times. A single **0xFE** byte ends each simulation frame, and the reader (0x690FE4) plays one frame per tick. The end marker is `FF FF FF`. **All four shipped recordings use this mode.** This is the "0xFE byte" that the earlier partial parser (README §12) could not explain.

## Layout (frame-stepped)
```
u32 managerId, u32 ownId           written by 0x69117C when recording starts
repeat:
  u8 type
    0xFF  u16 len, len bytes        a network packet (BitStream), replayed through PacketStream::handlePacket 0x690640
                                    len 0xFFFF = end of recording
    0xFE                            end of frame
    t     client t reads its own record (client table at PacketStream+0x58, vfunc +0x6C)
```
In the shipped files only client **1** writes records. It is `PlayerPacketStreamClient`; its reader is `processRecorderStream` at 0x41C7B0. Each record is a u8 subtype followed by a payload:

| sub | reader | payload |
|---|---|---|
| 1 | 0x41C7B0 | u8 len + version string (`V 000.305r` in all files) + 2 floats (time offsets). The version is checked against the exe's own version; a mismatch is allowed only if `$playOldRecording` is set |
| 2 | 0x41C7B0 | none: end of player stream |
| 3 | 0x41C7B0 | u8 + u32 object id |
| 4 | 0x4793E4 Vehicle::readRecord | u8 kind, then the payload below |
| 5 | 0x406CE4 (camera) | u8 flags; bit 0: u32 object id; bits 1–4: 12 bytes each (Point3F) |
| 6 | 0x40A494 | u8 a; if a: u8 b; b = 0: 20 + 24 bytes; otherwise u8 c, 52 bytes if c, then 24 bytes |
| 7 | 0x493C28 | 76 bytes of view/orbit state |
| 9 | 0x55D070 (chat message) | u32, u32, u8, u32; u32 n + n bytes (name); u32 n + n bytes (text); u8 f; if f, 4 + 12 bytes |

Vehicle record kinds (sub 4):

| kind | payload |
|---|---|
| 0 | 8 bytes, replayed as a SimActionEvent (action id + value) |
| 1 | **control state**, read by Vehicle vfunc 76: Herc 5 floats (+0xB3C, +0xB40, +0xB60…+0xB68), Tank 5 floats, Flyer 8 floats. All four files use the 20-byte (Herc/Tank) size |
| 2 | u32 target object id (0 = none) |
| 3 | u8, stored at pilot+0xE4 (the AI maneuver id) |
| 4 | weapon-group table: u8 n, then n × (u8 m, m × u8 mount index) |
| 5 | u8 selected weapon group |
| 6 | none |

The packet bodies (ghost updates, net events) are BitStreams and are not decoded yet.

## Names added
| addr | name |
|---|---|
| 0x69117C | PacketStream::startRecordOrPlayback |
| 0x690CF8 | PacketStream::stopRecording |
| 0x690DB8 | PacketStream::processRecorder (timed) |
| 0x690FE4 | PacketStream::processRecorderFrame (frame-stepped; also writes the 0xFE marker) |
| 0x4793E4 | Vehicle::readRecord |
| Vehicle/Herc/Tank/Flyer slot 76 (1.004: 0x47B0E8 / 0x4A85C0 / 0x439608 / 0x445038; retail Flyer 0x4427e8) | Vehicle::readRecordedControls |
| 0x4797A8 | Vehicle::readWeaponGroups |
| 0x406CE4 | camera readRecord |
| 0x55D070 | chat message readRecord |

## Packet contents (2026-11-16: framework and events decoded)
Tools: `scripts/ssbits.py` (bit reader) and `scripts/ssnet.py`. `python3 -I scripts/ssnet.py Starsiege_1004.exe file.rec` prints the event timeline.

**Bits.** Bits are read LSB-first from each byte. The reader functions:
- readInt(n) at 0x56D4A0;
- readSignedInt at 0x56D610;
- byte reads through BitStream vfunc +0x1C, which are not byte-aligned;
- readString at 0x56D8B8. It is a Huffman decoder (0x56DC90) whose tree is built at 0x56D8D8. Leaf weight = freq[c] + 1, plus 1 more if the character-type table marks c alphanumeric; the frequency table is at 0x710748 and the character-type table at 0x744ACA. `ssnet.Huff` rebuilds the tree from the exe, with the same tie-breaking.

**Packet layout** (PacketStream::handlePacket 0x690640):
1. flag → 2 × int(10);
2. flag → 2 × int(10);
3. then one section per client, each a flag followed by that client's data, in table order:
   - **client 0: EventManager** (0x691C28);
   - **client 1: PlayerPacketStreamClient** (0x41C298);
   - **client 2: GhostManager** (0x69296C).

**Client 0, the events.** While flag:
- a sequence part: flag → (flag → previous + 1, or flag → int(7));
- the event type, int(7) + 0x400;
- then the event's own unpack (vtable slot 7).

All 69 event types have an unpacker in `ssnet.py`. 32 of them only carry the shared SimEvent address (0x590D44: flag → ghost index int(10), flag → object int(10), otherwise int(32)). `Net::RemoteCreateEvent` (0x421) embeds a full object `unpackUpdate`, so it is not decodable yet; it does not occur in the four files.

**Result: the event section of every packet in all four recordings decodes, 9,858 packets with no failure.** That gives a complete timeline of:
- players joining and leaving, with names and squad tags;
- vehicle selections: `PlayerSelectVehicleEvent` carries a `HERC`/`TANK` configuration blob, probably the same LZH vehicle record as `.fvh` files, not yet checked;
- chat and kill messages, game info text, score tables, sounds and mission messages.

**Protocol versions, and a correction (2026-11-16).** The four shipped recordings say `V 000.305r`; every exe from retail onward writes `V 001.000r`. The player-client reader (0x41C7B0) accepts a mismatched version only when `$playOldRecording` is set. No 0.305 exe exists in the owner's archive (the latest test build is 0.263, Jan 8 1999; `RELEASE_BUILDS.md`). But the **demo** (build Mar 26 1999) ships `recordings\war_1.rec` in protocol **1.000**, which matches the retail exe exactly.

Decoding that file showed that an earlier conclusion here was wrong. The "field that counts up by about 4 per packet", which I had blamed on the old protocol, appears in the 1.000 recording too. It came from my parser reading the ghost section as player-client data:
- In recordings the player-client section's flag is set but **the section is empty**. `PlayerPacketStreamClient::readPacket` (0x41C298) reads only when its +0x58 flag is set, and in these sessions it is not. Vehicle slot 74 is laid out the same in retail 1.000 (0x4766CC) and 1.004, so the slot-74 reader in `ssnet.py` is not the problem; it just isn't used here.
- The **ghost section** follows directly. Its header is flag `ghostAlways` + int(3) idSize, and the index width is idSize + 3. In all 1,760 packets of `war_1.rec` the index width is 7 (8 once). The first ghost index rises by one per packet, because ghost updates rotate through the objects in index order. The "counter" was this index and the start of the object's update.
- The four 0.305 files show the same bit pattern after the event section (`1 1 0 001 1…` in most packets). So **the container, event, player-client and ghost-header layout is the same in 0.305 and 1.000**, and the old files are decodable as far as the per-class updates agree.

**Ghost section (GhostManager::readPacket 0x69296C).** The layout matches Darkstar's:
- flag ghostAlways; int(3) idSize;
- while flag: index int(idSize + 3); flag deleted;
- if not deleted and the index is new: [ghostAlways: int(32) object number] + class id int(10), then the class's `unpackUpdate` (vtable slot 26);
- an existing ghost goes straight to `unpackUpdate`.

There are no length fields, so walking a packet needs every ghosted class's `unpackUpdate`. It also needs the index → class map carried across packets.

The 10-bit class id is the **second registration id** (registration object +0x94). `Persistent::create` (0x576594) looks ids below 0x800 up in a table at 0x77CED4, which the registration routine 0x5764E0 fills from +0x90 or +0x94. Ids recovered from the static initialisers (`ssnet.NET_CLASS_IDS`):

| id | class | id | class |
|---|---|---|---|
| 1 | SimVolume | 129 | SimMarker |
| 2 | SimTerrain | 130 | SimDropPoint |
| 3 | SimPalette | 131 | SimSoundSource |
| 4 | SimInterior | 132 | SimTrigger |
| 5 | SimSky | 133 | SimMagnet |
| 6 | SimLight | 134 | SimVolumetric |
| 7 | SimPlanet | 256 | StaticShape |
| 8 | SimStarField | 257 | Herc |
| 10–13 | SimExplosionCloud, SimFire, SimDebris, SimDebrisCloud | 258 | Snowfall |
| 14 | SimInteriorGrouping | 262 | ESNavMarker |
| 15 | SimMovingInterior | 264 | ShapeGroupRep |
| 16 | SimInteriorShape | 265 | Turret |
| 17 | SimShapeGroupRep | 267 / 274 | Tank / Flyer |
| | | 269–272 | SimCameraPathRep, SimCameraPathGroup, SimCameraWaypoint, ESPalette |

Ids 259–261, 263, 266, 268 and 273 belong to classes whose registration isn't caught by the static-initialiser pattern; projectiles are likely among them. The first new ghosts in `war_1.rec` have class ids 1 (SimVolume) and 5 (SimSky).

`ssnet.packet_sections()` decodes the header, the events, the player-client flag and the ghost header, and reads the first ghost record's index.

**Still undecoded, and the next steps:**
- **Use `demo_war_1.rec` with the retail 1.000 (or demo) exe** as the test pair. A new recording from the owner is no longer needed for this step.
- **Per-class `unpackUpdate`.** Start with SimVolume, SimSky, SimTerrain, SimPalette and the other ghost-always mission objects, then StaticShape, Turret, Herc (0x4A7608), Tank (0x4386A0) and Flyer (0x443580). Track index → class across packets.
- **Client 1, PlayerPacketStreamClient** (only when its +0x58 flag is set; **empty in all five recordings**): a flag → the controlled vehicle's state, read by Vehicle vtable slot 74 (0x483B98, a large function; Herc override 0x4A811C, Tank 0x439158, Flyer 0x444554); then a flag → camera position as 3 × readSignedInt(16) × 4. Whether +0x58 is set depends on game state, so this needs the player/vehicle state tracked across packets.
- **Client 2, GhostManager:**
  - flag g, then int(3) idSize;
  - while flag: ghost index int(idSize + 3), then flag → delete;
  - otherwise, for a new ghost: [g: int(32)], class id int(10), then the class's `unpackUpdate` (vtable slot 26: Herc 0x4A7608, Tank 0x4386A0, Flyer 0x443580, Vehicle 0x481C78, …);
  - an existing ghost goes straight to `unpackUpdate`.
  - Every ghosted class's `unpackUpdate` must be implemented before a packet's ghost section can be walked, because there are no length fields.

## Corpus check and fixes (2026-11-23, retail 1.000)
- **Kind 8** of recorder client 1 is a camera kind with no state: the timer writes only the kind byte (retail
  `PlayerPacketStreamClient::onSimTimerEvent`, case 8 empty) and `processRecorderStream` (0x41a0c8) has no case for it. 73,072 such
  records in the corpus; the campaign cinematics (`cin*.rec`) stopped there before.
- **Timed mode is unreachable in retail 1.000:** the flag that chooses it (retail 0x714338; 1.004 0x73C8D8) is 1 in the exe's data and
  no code writes it (six reads: handlePacket 0x66e270, endRecording, getRecorderStream, onAdd). Every 1.000 recording is frame-stepped.
- **The version check** (`processRecorderStream` kind 1): a version text other than `V 001.000r` prints `obsolete recording (%s,
  current is %s)` and ends playback unless `$playOldRecording` is true (strings at retail file offsets 0x2b619d / 0x2b61ae).
- **Control blocks** are 5 floats for Herc/Tank and 8 for a Flyer; `parse_recording2.py` now sizes each by what follows it. All 49,508
  in the corpus are 5 floats. Flyers are in the shipped game (datVehicle.cs ids 9, 18, 19, 91-93, 110, 111, 130-132) but are AI vehicles: no shipped
  script allows one to a player, and a recording stores only the recording player's own vehicle.
  **Flyer form tested (2026-11-26, lab R-033 (a)):** a player can fly one on 1.000 (map script `allowVehicle(9, true)`, as MIB Flyer
  Expansion Pack 2.0 does; a Banshee `.veh` with computer 801). Four lab recordings (`from_lab/r033/`; 1.000 server, 1.003r client): the
  control blocks are 32 bytes, as retail `Flyer::readRecordedControls` 0x4427e8 reads (8 x 4 bytes: +0xb40..+0xb54, +0xb70, +0xb74).
  The reader now keeps the previous block's size (one player vehicle per file); trying 20 first had lost three of the four files where
  byte 20 of a Flyer block was 0xFE. All four walk to the end (235 to 283 control blocks each; one file is a Herc control run).
- **Gate:** of 75 distinct `.rec` files held (2026-11-26, with the lab's four R-033 files: 60 Starsiege ones, 59 to the end), earlier
  of 71, 15 are Tribes recordings (`trorbs.zip`); of the 56 Starsiege ones 55 walk to the end
  byte for byte (16 `V 001.000r`, 39 `V 000.147r`-`0.305r`); `Daves_Example.rec` (Oct 1998 pick) has a pre-release layout (its kind 1
  carries 3 floats and no version text). Events: 99 of 67,230 packets fail, for event types without an unpacker yet (0x41d, 0x429,
  0x436, 0x476, 0x47e, 0x41e; Darkstar numbering: 0x400 + the SimEvent type, so 0x421 is RemoteCreateEvent) and RemoteCreateEvent.

## Versions (owner, 2026-11-23)
- "Files recorded under different versions of starsiege are known to work differently, and the final dev release of the game (1.004)
  is known to have broken .rec tools included in the game." The tools here follow retail 1.000: `ssnet.py` reads its text tables from
  the 1.000 exe (frequency table 0x6e928c, char-type table 0x71c592; the 1.004 tables are the same bytes), and recordings for tests
  are asked on 1.000 (lab R-033). Protocol versions in the held Starsiege corpus: `V 001.000r` 16, `V 000.304r` 12, `V 000.215r` 7,
  `V 000.249r` 7, `V 000.305r` 4, `V 000.230r` 4, `V 000.147r` 3, `V 000.263r` 2 (walker results per file: the walk is the same for
  all; which events differ by version is not measured yet). 1.000 plays only its own version unless `$playOldRecording` is set.
- Tools are Starsiege-only; Tribes recordings (timed layout) are refused, Tribes source is reference.
