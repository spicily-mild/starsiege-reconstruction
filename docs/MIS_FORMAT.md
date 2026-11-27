# The `.mis` mission file: container layout (retail 1.000)

Written 2026-11-22 for the lab's request L-007 (part 1, the container). Tool: `scripts/mis_tool.py` (`dump`, `build`, `check`;
standard library). Evidence: byte-exact retail code (Persistent::Base store/load, SimSet::read 0x5800a0, SimGroup::read 0x58064c,
the string reader beside it) and `check` over the 75 `.mis` files of the retail 1.000 install: 75 of 75 given back byte for byte,
7,852 objects, 24 classes (the same objects `scripts/parse_mission.py` finds).

- A `.mis` is one persistent object (in every retail file a SimGroup) and nothing after it.
- **Object:** header u32 (a FOURCC tag such as `SIMG`, `HERC`, `DPNT`, or for a class registered without a tag its numeric id,
  e.g. 256 StaticShape, 268 StaticInterior), u32 size of what follows, u32 version, the class's own data. An odd size is followed by
  one pad byte; **37 of the 75 retail files end without the last pad byte** (the tool keeps that as `"pad": null`).
- **Groups** (SimGroup, SimShapeGroup, SimCameraPathGroup, ESDropPointGroup): u32 child count, the children, then one name per
  child: u8 length and the bytes, 0 for no name. A child's name lives in its parent group, not in the child.
  A set (SimSet) would be the same without the names; none occurs in the retail missions.
- Header-to-class mapping: `tables/persist_classes_retail.csv` (tag or id, class, the retail read function of each class).
- **Place of an object (part 2, started 2026-11-22):** `dump` adds `"place"` for five classes, 4,226 of the 7,852 objects;
  `build` writes it back, so editing `position` moves the object (offsets into `data`, after the class version word):
  - **StaticShape, Turret** (read by SimShape::read, byte-exact): the version words of SimTSShape, SimMovingShape, SimShape (2, 2, 2),
    shape flags, damage distribution and destruction event, sustainable and current damage, explosion tag, damage attenuation,
    destruction damage, then **position** (3 floats) at 0x2c and **rotation** (Euler, radians) at 0x38.
  - **Animation slots of a StaticShape (2026-11-25, the lab's FxStatic, R-046):** later in the same data, SimTSShape::read's part
    (Tribes `simTSShape.cpp`; the retail layout fits every record: StaticShape's own version word follows the slots): u32 length
    and the shape name (NUL counted), u32 length and the hulk name, a u8 animation count, then 8 slots of 16 bytes: isSet (u8,
    3 pad), sequence index (int), autoStart (u8, 3 pad), **duration** (float, seconds). Retail StaticShape::animationParamsChanged
    (0x451244, fdiv at 0x4512ef) sets each used slot's thread time scale to the sequence's own length / duration: **a slot in use
    with duration 0.0 ends retail 1.000 while the `.mis` loads (0xC000008E, FPU divide by zero)**. A new shape gets its
    sequence's length; 0.0 is the value of an unused slot, so a 0.0 in a used slot came from the editor's "duration" field (or
    damage). Scan: `scripts/probes/shape_anim_scan.py` (retail install 0 of 2,085 shapes; the archive's Downtown.mis 1, the
    lab's crash node).
  - **SimMarker, SimDropPoint, ESNavMarker** (SimMarker::read, byte-exact): a TMat3F at 0x14: flags (not used; often junk),
    the 3x3 **matrix** (rows) at 0x18, **position** at 0x3c. To turn a marker, write a rotation matrix (rows orthonormal).
  - Checked on every object of the 75 files: matrices orthonormal, angles and positions in range; a moved file differs only in
    the moved floats and reads back.
- **Vehicles (Herc 440, Tank 233, Flyer 82 in the retail files):** the data is an LZH stream (`lzh_decode.py`) holding the
  Vehicle record (Vehicle::read 0x481388, byte-exact, version 6 in every retail file): a 0x14-byte base part, version, vehicle id
  (u8), mount count and the mount ids (u16 each), three flag bytes, an int, a u8-length string (empty), the weapon selection (u8
  count, a byte each), **position** (3 floats) and **heading** (radians), the fire groups (u8 count, 3 bytes each), the **skin**
  (a flag byte; when set an int length and the name, e.g. `Myrm_tr.BMP`), the **pilot id** (int), a string (empty in 753 of 755;
  `Caan Basilisk.veh` and `DiMarco.veh` in two: the vehicle file it was made from, a guess 0.6), then the Herc/Tank/Flyer byte.
  `dump` shows these as `"vehicle"`; `build` re-encodes an edited vehicle (`lzh_encode.py`, without the final zero byte the
  encoder adds: the retail streams have none; with that rule 755 of 755 re-encode byte for byte).
- **The pilot** (the lab's EditorPilot test): the pilot id is read by `Vehicle::loadAIData` 0x47b0bc (byte-exact): -1 = no AI
  pilot; 1-15 = the stock pilots of `DatPilot_hu.cs` / `DatPilot_cy.cs` (a fixed table); any other id is looked up among the
  `Pilot` objects the scripts define (WAR_Martian_Standoff: its vehicles carry 28 and 29, the ids of the two `Pilot` blocks in
  its `.cs`). **0 is the most common value (462 of 755)**: no `Pilot` has id 0, so such a vehicle gets no pilot record, which is
  most likely what the mission editor leaves (a guess; a lab run settles it). Retail counts: -1 x11, 0 x462, 16-30 x273, 50-52 x9.
- **File names:** `"file"` for SimVolume (data 0x14: u8 length and the name, e.g. `Mars.Sim.vol`, `DM_City_on_the_Edge.ted.vol`;
  SimVolume::read, byte-exact) and SimTerrain (version 3, data 0x44: the terrain file, e.g. `DM_City_on_the_Edge.ted.dtf`; SimTerrain::read,
  byte-exact): 154 volumes and 75 terrains; `build` writes an edited name back (any length up to 255; the sizes around it follow).
  A built mission still has to name files the game has (the lab's rule: no `.ted.vol` is changed or copied).
- **Not decoded yet:** the rest of these classes' data, StaticInterior and SimTrigger (since decoded, below), and the other classes. Herc, Tank and Flyer data is an LZH
  stream holding the Vehicle record (`lzh_decode.py`; the start of it: `decode_vehicle_config.py`); the stock mission vehicles
  carry one string in it, the skin bitmap name. **Which field is the pilot is not known yet**: the Vehicle record has an optional
  name and two other strings, all empty except the skin in the stock files.
- What can be done now: take objects out of a group (the name goes with the node), add a copy of an object from any retail
  mission, make N copies, and move or turn the five classes above. Herc, Tank and Flyer can be moved, turned and given another pilot id or skin.

## SimTrigger (2026-11-26, for the lab's L-016; `mis_tool.py` key `"trigger"`)
Read from byte-exact code (both files are in the relink): `SimTrigger::write` 0x673194 / `read` 0x673264 (`simTrigger.cpp`, the Tribes
form unchanged) after `SimNetObject::write` 0x58bdc0. The data after the object's version word (0):
- SimNetObject: u32 **id** (0 when the id is dynamic), u32 **netFlags** (0x200 = Locked; the stock files hold 0x300), 12 bytes of a
  blank SimAddress (`00000000 ffffffff 00000000`; written as constructed, the reader ignores it);
- the **script class** (`className`, u8 length + bytes, at most 255; 0 = none), u8 **enabled**, u8 **sphere**, f32 **rate** (seconds
  between `onContact` calls while an object stays inside; default 0.25; only the editor's inspector clamps it, to 1/30 s), u32
  **collision mask** (which object types trigger it; 0x280 in the stock heal pads);
- TMat3F: i32 **matrix flags** (copy it unchanged), 9 floats **matrix** (rows), Point3F **position**;
- Box3F: **box_min**, **box_max** (object space, around the position; Z is up).
The volume: with `sphere` 0 the box itself; with `sphere` 1 a sphere whose **radius** is the smallest of the box's three lengths
(`syncBoxes`: so a stock pad of -20..20 is a sphere of radius 40, not 20). Script callbacks (`fnResolve`, the first that exists):
`<object name>::trigger::onEnter`, then `<script class>::trigger::onEnter`, then `trigger::onEnter`; likewise `onContact`, `onLeave`,
`onAdd`, `onEnabled`, `onDisabled`.
Editable through `"trigger"`: every field above; build writes the record again (a class of any length up to 255). Gate: 170 of 170 distinct SimTrigger records of the 51 retail install missions decode and re-encode byte for byte (152 spheres; classes PurpleAmmo 17, PurpleHeal 16, BlueAmmo 16 ... Door1 2), and `check` still gives 51 of 51 files SAME.

## StaticInterior (2026-11-22, from its class run; `mis_tool.py` key `"interior"`)
Read from byte-exact `StaticInterior::read` (0x457e78) and the swapped `SimInteriorShape::read`; all 333 StaticInterior nodes of the
75 retail files decode, and the 75 files still rebuild byte for byte through the writer. The data (after the object's version word):
- u32 version (3; 2 in seven nodes), u8 **team** (the team bits 1, 2, 4, 8; 0 = none: 173 nodes), **class name** (u8 length + bytes;
  empty in 331 nodes, `BlueTriggerDown` and `cin` once each), from version 3 a u8 the editor's inspector labels **sensorable**;
- SimInteriorShape: u32 version 4, then the SimMovingShape/SimShape data as for StaticShape (versions 2, 2; **position** at +0x2c,
  **rotation** in radians at +0x38 from the start of that block);
- at +117 of that block the **interior file** (`.dis`) as a String: u32 length that counts a closing NUL, the bytes, the NUL;
- u8 container flag, u32 initial / destroyed / light state (0, -1, 0 in the stock files), u32 light updates per second (15), u8
  collisions disabled, u32 n and n x 16 bytes of light animation parameters (kept as they are).
Editable through `"interior"`: team, class name, sensorable, position, rotation, file (any length), container, the three states, the
light rate and the collision flag. Tested: one interior moved by 100, given a longer file name and team 4, rebuilt, read back as edited.
